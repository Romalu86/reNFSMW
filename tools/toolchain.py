"""Find VC7.1 or stage a pinned, private x86 toolchain. No system installation."""
from pathlib import Path
import hashlib
import json
import os
import shutil
import struct
import tempfile
from urllib.request import urlopen
import zipfile

ROOT = Path(__file__).resolve().parents[1]
KIT = 'NFS_MW_VC71_X86_3077.zip'
PINS = '53b08a160e8020d6ff5648f02c2ed68ec3b1018fe1461de2e3588c73c07b32ef'
CRT = ('msvcr71.dll', 'msvcp71.dll')


def digest(data):
    return hashlib.sha256(data).hexdigest()


def manifest():
    raw = (ROOT/'vc71/toolchain.json').read_bytes().replace(b'\r\n', b'\n')
    if digest(raw) != PINS:
        raise ValueError('Invalid vc71/toolchain.json. Restore it together with vc71_toolchain.py.')
    return json.loads(raw)


def fetch(url, path, limit):
    print('Downloading', url, flush=True)
    with urlopen(url, timeout=100) as response, path.open('wb') as dst:
        if not response.geturl().startswith('https://'):
            raise ValueError('Refusing non-HTTPS download')
        while True:
            chunk = response.read(1024 * 1024)
            if not chunk:
                break
            limit -= len(chunk)
            if limit < 0:
                raise ValueError('Unexpected download size for ' + url)
            dst.write(chunk)


def verify_file(path, sha):
    if not path.is_file() or digest(path.read_bytes()) != sha:
        raise ValueError('Missing file or SHA-256 mismatch: ' + str(path))


def verify_tree(root, meta):
    for rel, sha in meta['files'].items():
        verify_file(root / rel, sha)
    expected = {x.lower() for x in meta['files']}
    for f in root.rglob('*'):
        if f.is_symlink() or (f.is_file() and f.relative_to(root).as_posix().lower() not in expected):
            raise ValueError('Unexpected file in private VC7.1 directory: ' + str(f))


def install(destination, meta, kit=None):
    """Read only manifest entries. Never run downloaded installers or extract paths from ZIP."""
    destination.parent.mkdir(exist_ok=True, parents=True)
    with tempfile.TemporaryDirectory(dir=destination.parent, prefix='stage-') as folder:
        work = Path(folder)
        staged = work / 'toolchain'
        if kit is None:
            kit_path = work / 'vc.zip'
            fetch(meta['vc_zip'], kit_path, 300 << 20)
        else:
            kit_path = kit
            print('Using local archive', kit, flush=True)
        with zipfile.ZipFile(kit_path) as z:
            paths = {}
            for item in z.infolist():
                if item.is_dir():
                    continue
                name = item.filename
                if kit is None:
                    name = name.partition('/')[2]
                if name in meta['files']:
                    if name in paths:
                        raise ValueError('Ambiguous toolchain member ' + name)
                    paths[name] = item
            for rel, sha in meta['files'].items():
                path = staged / rel
                path.parent.mkdir(parents=True, exist_ok=True)
                if kit is None and rel.startswith('DX9/'):
                    fetch(meta['dx_base'] + rel[4:], path, 4 << 20)
                elif kit is None and path.name in CRT:
                    fetch(meta['crt_base'] + path.name, path, 2 << 20)
                else:
                    item = paths.get(rel)
                    if not item or item.file_size > 32 << 20:
                        raise ValueError('Missing or oversized archive entry ' + rel)
                    path.write_bytes(z.read(item))
                verify_file(path, sha)
        verify_tree(staged, meta)
        staged.rename(destination)


def find_local(root, env, cache, vc=None, dx=None):
    if vc:
        vc = vc.resolve()
        if (vc/'Vc7/bin/cl.exe').is_file():
            vc = vc/'Vc7'
    else:
        options = [root/'toolchain/Vc7', root/'Vc7', root.parent/'toolchain/Vc7',
                   root/'toolchain/Vc7']
        for name in ('VC71_ROOT', 'VCINSTALLDIR'):
            if env.get(name):
                base = Path(env[name])
                options.extend([base, base/'Vc7'])
        if env.get('VS71COMNTOOLS'):
            options.append(Path(env['VS71COMNTOOLS']).parent.parent/'Vc7')
        for name in ('ProgramFiles(x86)', 'ProgramFiles'):
            if env.get(name):
                options.append(Path(env[name])/'Microsoft Visual Studio .NET 2003/Vc7')
        if env.get('PATH'):
            exe = shutil.which('cl.exe', path=env['PATH'])
            if exe:
                options.append(Path(exe).parent.parent)
        options.append(cache/'Vc7')
        vc = next((p.resolve() for p in options if (p/'bin/cl.exe').is_file()
                   and (p/'bin/c1xx.dll').is_file() and (p/'PlatformSDK/Include/Windows.h').is_file()
                   and digest((p/'bin/cl.exe').read_bytes()) == manifest()['files']['Vc7/bin/cl.exe']), None)
    if dx:
        dx = dx.resolve()
    else:
        options = [root/'toolchain/DX9', root/'DX9',
                   root/'toolchain/DX9']
        if vc:
            options.extend([vc.parent/'DX9', vc.parent/'DX'])
        for name in ('MW_DX9', 'DXSDK_DIR'):
            if env.get(name):
                options.append(Path(env[name]))
        for name in env.get('INCLUDE','').split(os.pathsep):
            if name and Path(name).name.lower() == 'include':
                options.append(Path(name).parent)
        options.append(cache/'DX9')
        dx = next((p.resolve() for p in options if (p/'Include/d3d9.h').is_file()
                   and ((p/'Lib/d3d9.lib').is_file() or (p/'Lib/x86/d3d9.lib').is_file())), None)
    return vc, dx


def configure(args, env, root=ROOT):
    meta = manifest()
    cache = root/'build'/'tools'/('VC71-' + PINS[:12])
    vc, dx = find_local(root, env, cache, args.vc7, args.dx9)
    # A regular VS2003 installation may have the compiler DLLs in Common7/IDE.
    def side_dirs(loc):
        return [loc/'bin', loc.parent/'Common7/IDE', loc/'PlatformSDK/Bin']
    missing_runtime = vc and any(not any((p/name).is_file() for p in side_dirs(vc)) for name in CRT)
    need_cache = vc is None or dx is None or (missing_runtime and not args.vc7)
    if need_cache and not cache.exists():
        kit = next((p/KIT for p in (root, root.parent) if (p/KIT).is_file()), None)
        if not kit and args.offline:
            raise ValueError('Offline mode. Place ' + KIT + ' next to build-vc71.bat or supply --vc7 and --dx9.')
        try:
            install(cache, meta, kit)
        except (OSError, ValueError, zipfile.BadZipFile, EOFError) as exc:
            raise ValueError('VC7.1 setup failed. Place the verified ' + KIT +
                             ' next to build-vc71.bat and retry. ' + str(exc)) from exc
    if vc is None or (missing_runtime and not args.vc7):
        vc = cache/'Vc7'
    if dx is None:
        dx = cache/'DX9'
    if cache in vc.parents or cache in dx.parents:
        verify_tree(cache, meta)
    sdk = vc/'PlatformSDK'
    lib = dx/'Lib'
    if (lib/'x86/d3d9.lib').is_file():
        lib = lib/'x86'
    for path in (vc/'include/stddef.h', vc/'lib/libcmt.lib', vc/'lib/libcpmt.lib',
                 sdk/'Include/Windows.h', sdk/'Lib/Kernel32.Lib', dx/'Include/d3d9.h',
                 dx/'Include/d3d9types.h', dx/'Include/d3d9caps.h', lib/'d3d9.lib'):
        if not path.is_file():
            raise ValueError('Missing SDK input: ' + str(path) + '. Check --vc7 and --dx9.')
    tools = {}
    folders = side_dirs(vc)
    components = ['cl.exe', 'link.exe', 'rc.exe', 'rcdll.dll', 'cvtres.exe', 'c1.dll',
                  'c1xx.dll', 'c2.dll', 'mspdb71.dll', 'msobj71.dll']
    for name in components + list(CRT):
        path = next((p/name for p in folders if (p/name).is_file()), None)
        if path is None:
            raise ValueError('Missing x86 ' + name + ' under ' + str(vc) +
                             '. Use the standalone kit or put the DLL in Vc7/bin.')
        if name in CRT:
            raw = path.read_bytes()
            if (len(raw) < 64 or raw[:2] != b'MZ' or
                    raw[struct.unpack_from('<I',raw,60)[0]:][:6] != b'PE\0\0L\x01'):
                raise ValueError('Expected an x86 runtime: ' + str(path))
        else:
            verify_file(path, meta['files']['Vc7/bin/' + name])
        if name in ('cl.exe', 'link.exe', 'rc.exe'):
            tools[path.stem.lower()] = str(path)
    for key in ('CL', '_CL_', 'LINK', '_LINK_', 'LIBPATH'):
        env.pop(key, None)
    env['PATH'] = os.pathsep.join([str(p) for p in folders] + [env.get('PATH', '')])
    env['INCLUDE'] = os.pathsep.join(map(str, [vc/'include', dx/'Include', sdk/'Include']))
    env['LIB'] = os.pathsep.join(map(str, [vc/'lib', lib, sdk/'Lib']))
    print('VC7.1 x86:', vc, '\nDirectX 9:', dx, flush=True)
    return tools
