"""Build the Win32 release from source with Visual C++ 7.1."""
from pathlib import Path
import concurrent.futures as futures
import argparse, gzip, hashlib, json, os, re, struct, subprocess, sys
import msvcrt
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from toolchain import configure, verify_file, manifest
from libraries import archive_entries, rebuild_archive, guid_order

OUT = ROOT / 'build'
CONFIG = ROOT / 'vc71'
TAG = re.compile(rb'\?A0x[0-9a-f]{8}(?=@)')

def packed(name):
    return json.loads(gzip.decompress((CONFIG / name).read_bytes()))

def put(path, raw):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(raw)

def stage(raw, recipe, owner):
    # Section names, alignment and symbol visibility are linker inputs.
    # Do not change any function bytes, data payloads or relocations.
    if not recipe:
        return raw
    n, changes, exports, aliases = recipe
    machine, count, _, table, symbols, opt, _ = struct.unpack_from('<HHIIIHH', raw)
    st = table + 18 * symbols
    if machine != 0x14c or opt or count != n or st + struct.unpack_from('<I', raw, st)[0] != len(raw):
        raise ValueError('Unexpected VC7.1 object layout in ' + owner)
    data = bytearray(raw)
    # VC7.1 can exchange two groups of destructor thunks between build paths.
    # Match the external names before assigning the remote vehicle sections.
    remote = {}
    if owner == 'indep_src_Physics_behaviors_RBCop_cpp.obj':
        pos = table
        while pos < st:
            if raw[pos+16] == 2 and raw[pos:pos+4] == b'\0'*4:
                start = st + struct.unpack_from('<I', raw, pos+4)[0]
                symbol = raw[start:raw.index(b'\0',start)]
                if symbol.startswith(b'??_ERBRemote@@W'):
                    remote[symbol] = struct.unpack_from('<h',raw,pos+12)[0]-1
            pos += 18 * (1 + raw[pos+17])
        slots = (456,458,460,464,476,478)
        names = [b'??_ERBRemote@@W'+suffix+b'AEPAXI@Z' for suffix in
                 (b'7',b'EI@',b'FA@',b'FI@',b'GI@',b'BDA@')]
        remote = dict(zip(slots,(remote[key] for key in names)))
    for index, old, new, flags, target in changes:
        index = remote.get(index, index)
        # VC7.1 orders some named BSS segments by the private namespace tag.
        if old.startswith('.bss$'):
            matches = [i for i in range(n) if raw[20+40*i:28+40*i].rstrip(b'\0') == old.encode('ascii')]
            if owner == 'pc_src_Network_NetworkRuntime_cpp.obj' and old in ('.bss$422','.bss$N01','.bss$N02') and index in (174,175,176):
                size = {'.bss$422':228,'.bss$N01':372,'.bss$N02':4}[old]
                matches = [i for i in matches if i in (174,175,176) and struct.unpack_from('<I',raw,20+40*i+16)[0]==size]
                if len(matches) != 1:
                    raise ValueError('Unexpected network storage in ' + owner)
            if len(matches) == 1:
                index = matches[0]
        at = 20 + 40 * index
        name = raw[at:at+8].rstrip(b'\0')
        if name.startswith(b'/'):
            start = st + int(name[1:])
            name = raw[start:raw.index(b'\0',start)]
        if not (0 <= index < n and name == old.encode('ascii') and
                flags == struct.unpack_from('<I',raw,at+36)[0] and not ((target ^ flags) & ~0x00f00860)
                and (not ((target ^ flags) & 0x800) or ('standalone' in owner.lower() and not flags & 0x20))):
            raise ValueError('Section layout changed in %s, section %d' % (owner,index+1))
        if old != new:
            label = new.encode('ascii')
            if len(label) > 8:
                offset = len(data) - st
                data.extend(label + b'\0')
                label = ('/' + str(offset)).encode('ascii')
            if len(label) > 8:
                raise ValueError('Long section name offset overflow')
            data[at:at+8] = label.ljust(8,b'\0')
        if flags != target:
            struct.pack_into('<I',data,at+36,target)
    if exports or aliases:
        remaining = set(exports) | set(aliases)
        pos = table
        while pos < st and remaining:
            name = raw[pos:pos+8]
            if name[:4] == b'\0'*4:
                start = st + struct.unpack_from('<I',name,4)[0]
                name = raw[start:raw.index(b'\0',start)]
            name = name.rstrip(b'\0').decode('latin1')
            if name in remaining:
                if name in aliases:
                    if not name.startswith('__real@') or raw[pos+16] != 2:
                        raise ValueError('Expected pooled constant in ' + owner)
                    struct.pack_into('<II',data,pos,0,len(data)-st)
                    data.extend(aliases[name].encode('ascii') + b'\0')
                else:
                    if raw[pos+16] != 3:
                        raise ValueError('Expected static symbol in ' + owner)
                    data[pos+16] = 2
                remaining.remove(name)
            pos += 18 * (1 + raw[pos+17])
        if remaining:
            raise ValueError('Missing symbol in %s: %s' % (owner, sorted(remaining)[0]))
    struct.pack_into('<I',data,st,len(data)-st)
    if data[20+40*n:table] != raw[20+40*n:table]:
        raise ValueError('Unexpected payload change in ' + owner)
    return bytes(data)

def sdk_libraries(env):
    libs, prefix = packed('libraries.gz')
    paths = [Path(p) for p in env['LIB'].split(';')]
    def find(name, fingerprint):
        for folder in paths:
            p = folder / name
            if p.is_file():
                verify_file(p, fingerprint)
                return p.read_bytes()
        raise ValueError('Library missing: '+name)
    for lib,(fingerprint, changes) in libs.items():
        raw = find(lib+'.lib', fingerprint)
        members = {}
        for record in archive_entries(raw):
            name = record['name'].lower()
            if name in changes:
                members[name] = stage(record['body'], changes[name], name)
            if name in prefix and prefix[name][0] == lib:
                put(OUT/'crt'/name, stage(record['body'],prefix.pop(name)[1],name))
        put(OUT/'lib'/(lib+'.lib'), rebuild_archive(raw, members))
    if prefix:
        raise ValueError('Missing runtime library members')
    guid = find('dxguid.lib',manifest()['files']['Vc7/PlatformSDK/Lib/dxguid.lib'])
    put(OUT/'lib/dxguid.lib',guid_order(guid))

def execute(args):
    env = os.environ.copy()
    tools = configure(args, env)
    print('Preparing VC7.1 libraries...',flush=True)
    sdk_libraries(env)
    env['LIB'] = str(OUT/'lib')+';'+env['LIB']
    project = json.loads((CONFIG/'project.json').read_bytes())
    layout = packed('objects.gz')
    owners = packed('names.gz')
    names = {name for files in owners.values() for name in files}
    tags = {}
    def run(command,cwd,logname):
        p = subprocess.run(command, cwd=cwd, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        put(OUT/'logs'/(logname+'.log'),p.stdout)
        if p.returncode:
            print(p.stdout.decode('mbcs','replace')[-2200:],flush=True)
            raise RuntimeError('See build/logs/'+logname+'.log')
    run([tools['rc'],'/fo',r'build\speed.res','/i','resources',r'resources\speed.rc'],ROOT,'resources')
    def compile_source(unit):
        source,obj,flags = unit
        target = OUT / 'obj' / obj
        target.parent.mkdir(parents=True, exist_ok=True)
        options = project['flags'][:]
        if flags and flags[0] == '/O1':
            options[options.index('/O2')] = '/O1'
            flags = flags[1:]
        cmd = [tools['cl']] + options + flags + ['/Fo'+os.path.relpath(target, ROOT/'src'),source]
        run(cmd, ROOT/'src', obj)
        raw = target.read_bytes()
        if obj in names:
            tags[obj] = set(TAG.findall(raw))
        put(OUT/'link'/obj,stage(raw,layout.get(obj),obj))
    total = len(project['units'])
    print('Compiling %d C and C++ files on %d workers.' % (total,args.jobs),flush=True)
    with futures.ThreadPoolExecutor(args.jobs) as pool:
        for i,_ in enumerate(pool.map(compile_source,project['units']),1):
            if i%50 == 0 or i == total:
                print('%d / %d' % (i,total),flush=True)
    order = gzip.decompress((CONFIG/'functions.ord.gz').read_bytes())
    renames = {}
    for original, files in owners.items():
        candidates = set.intersection(*(tags[f] for f in files))
        if len(candidates) != 1:
            raise ValueError('Ambiguous private namespace in '+files[0])
        renames[original.encode()] = candidates.pop()
    put(OUT/'functions.ord',TAG.sub(lambda m:renames[m[0]], order))
    print('Linking speed.exe...',flush=True)
    run([tools['link'], r'@vc71\link.rsp'], ROOT, 'link')
    pending = OUT/'bin/speed.exe'
    data = pending.read_bytes()
    pe = struct.unpack_from('<I',data,60)[0]
    if data[:2] != b'MZ' or data[pe:pe+6] != b'PE\0\0L\x01' or struct.unpack_from('<H',data,pe+24)[0] != 0x10b:
        raise ValueError('Expected a Win32 executable')
    pending.replace(OUT/'speed.exe')
    print('SHA-256',hashlib.sha256(data).hexdigest())
    print('OK:',OUT/'speed.exe')

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--offline', action='store_true')
    parser.add_argument('--jobs',type=int,default=min(12,os.cpu_count() or 2),choices=range(1,33))
    parser.add_argument('--vc7',type=Path)
    parser.add_argument('--dx9',type=Path)
    args = parser.parse_args()
    (OUT/'bin').mkdir(parents=True,exist_ok=True)
    with (OUT/'compile.lock').open('a+b') as handle:
        handle.seek(0)
        msvcrt.locking(handle.fileno(),msvcrt.LK_NBLCK,1)
        execute(args)

if __name__ == '__main__':
    try:
        main()
    except Exception as error:
        print('Build failed:',error, file=sys.stderr)
        sys.exit(1)
