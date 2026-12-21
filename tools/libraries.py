"""Arrange complete COFF archive members for the x86 linker."""
import re, struct

def archive_entries(raw):
    if raw[:8]!=b'!<arch>\n':raise ValueError('Not an import/static library archive')
    pos=8;entries=[];names=b''
    while pos<len(raw):
        head=raw[pos:pos+60]
        if len(head)!=60 or head[58:]!=b'`\n':raise ValueError('Bad archive member header')
        length=int(head[48:58]);body=raw[pos+60:pos+60+length]
        if len(body)!=length:raise ValueError('Truncated archive member')
        token=head[:16].decode('ascii').strip();name=token
        if token=='//':names=body
        elif token.startswith('/')and token not in('/','//'):
            name=names[int(token[1:]):].split(b'\0',1)[0].decode('ascii').split('\\')[-1]
        else:name=name.rstrip('/')if token not in('/','//')else token
        entries.append(dict(pos=pos,header=head,body=body,token=token,name=name))
        pos+=60+length+length%2
    if pos!=len(raw):raise ValueError('Invalid final archive padding')
    return entries

def rebuild_archive(raw,replacements):
    """Preserve both complete linker directories; only their offsets change."""
    entries=archive_entries(raw);used=set();newpos={};p=8
    for e in entries:
        key=e['name'].lower();body=replacements.get(key,e['body'])if e['name']not in('/','//')else e['body']
        if key in replacements:
            if key in used:raise ValueError('Ambiguous archive member name '+key)
            used.add(key)
        e['new_body']=body;newpos[e['pos']]=p;p+=60+len(body)+len(body)%2
    if used!=set(replacements):raise ValueError('Requested member absent from archive')
    directory=0
    for e in entries:
        if e['token']!='/':continue
        body=bytearray(e['body']);directory+=1
        if directory==1:
            count=struct.unpack_from('>I',body)[0]
            for n in range(count):
                old=struct.unpack_from('>I',body,4+4*n)[0]
                if old not in newpos:raise ValueError('First linker member references unknown input')
                struct.pack_into('>I',body,4+4*n,newpos[old])
        elif directory==2:
            count=struct.unpack_from('<I',body)[0]
            for n in range(count):
                old=struct.unpack_from('<I',body,4+4*n)[0]
                if old not in newpos:raise ValueError('Second linker member references unknown input')
                struct.pack_into('<I',body,4+4*n,newpos[old])
        else:raise ValueError('Unexpected third linker directory')
        e['new_body']=bytes(body)
    if directory!=2:raise ValueError('Both original archive linker directories required')
    result=bytearray(b'!<arch>\n')
    for e in entries:
        if len(result)!=newpos[e['pos']]:raise ValueError('Archive replay diverged')
        body=e['new_body'];header=bytearray(e['header']);header[48:58]=str(len(body)).encode('ascii').ljust(10,b' ')
        result+=header+body
        if len(body)%2:result+=b'\n'
    result=bytes(result)
    # Check logical symbol directory identity, not just member byte counts.
    after=archive_entries(result)
    if [e['name']for e in entries]!=[e['name']for e in after]:raise ValueError('Archive member order changed')
    old_order={e['pos']:i for i,e in enumerate(entries)};new_order={e['pos']:i for i,e in enumerate(after)}
    for ordinal,(a,b)in enumerate(zip([e for e in entries if e['token']=='/'],[e for e in after if e['token']=='/'])):
        endian='>'if ordinal==0 else '<';n=struct.unpack_from(endian+'I',a['body'])[0]
        if a['body'][4+4*n:]!=b['body'][4+4*n:]:raise ValueError('Archive symbol names/member indices changed')
        aa=[old_order[struct.unpack_from(endian+'I',a['body'],4+4*k)[0]]for k in range(n)]
        bb=[new_order[struct.unpack_from(endian+'I',b['body'],4+4*k)[0]]for k in range(n)]
        if aa!=bb:raise ValueError('Archive symbol-to-member mapping changed')
    return result

def tagged(raw, labels):
    # Standard x86 COFF, no optional header. Restrict changes to complete
    # compiler-generated contribution names. Do not edit long-name tables.
    machine, count, _, symbols, symbol_count, opt, _ = struct.unpack_from('<HHIIIHH', raw)
    if machine!=0x14c or opt or symbols<20+40*count:
        raise ValueError('Expected an i386 COFF input')
    result=bytearray(raw)
    for entry in labels:
        index, previous, label=entry[:3]
        if not 1<=index<=count:
            raise ValueError('Section outside object')
        start=20+(index-1)*40
        name=raw[start:start+8].rstrip(b'\0').decode('ascii')
        if name.startswith('/') and name[1:].isdigit():
            # The compiler can put long data group names in the COFF string table.
            offset=symbols+18*symbol_count+int(name[1:])
            if not symbols+18*symbol_count+4<=offset<len(raw):
                raise ValueError('Bad long section name')
            name=raw[offset:raw.index(b'\0',offset)].decode('ascii')
        if name!=previous or not (
            (name=='.xdata$x' and re.fullmatch(r'\.xA\$\d{4}',label) and len(entry)==4)
            or (name=='.text' and (label in ('.text$+', '.text$-', '.text$.') or re.fullmatch(r'\.text\$[0-9A-Z][0-9A-Za-z]',label))
                and struct.unpack_from('<I',raw,start+36)[0] in (0x60501020,0x60101020))
            or (name in ('.text$x','.text$yc','.text$yd') and re.fullmatch(r'\.text\$[0-9A-Z][0-9A-Za-z]',label))
            or (name=='.rdata' and (label in ('.rdata$1','.rdata$2','.rdata$3','.rdata$4','.rdata$5') or re.fullmatch(r'\.xA\$\d{4}',label))
                and struct.unpack_from('<I',raw,start+36)[0]&0xE00000E0==0x40000040)
            or ((name=='.data' or name in('.data$LT','.data$ICG','.data$F1','.data$F2') or re.fullmatch(r'\.data\$(?:\d{3}|[WXY]\d{2}|D(?:0[1-9]|1[0-7])|GL[12])',name)) and
                re.fullmatch(r'\.data\$[0-9A-Z]{2}',label))
            or ((name in('.bss','.bss$PCPM') or re.fullmatch(r'\.bss\$(?:SC(?:0[1-9]|1[0-2])|RT(?:0[0-9]|1[0-3]))',name) or re.fullmatch(r'\.bss\$[0-9A-Z]{3}',name)) and
                re.fullmatch(r'\.bss\$[0-9A-Z]{3}',label))):
            raise ValueError('Unsupported section name '+name+' -> '+label)
        if name=='.xdata$x':
            alignment=entry[3]
            flags=struct.unpack_from('<I',raw,start+36)[0]
            if flags & ~0xf00000 != 0x40001040 or not 4<=alignment<=4096 or alignment & (alignment-1):
                raise ValueError('Unexpected FuncInfo contribution')
            if alignment<1<<(((flags>>20)&15)-1):raise ValueError('Weakening metadata alignment')
            struct.pack_into('<I',result,start+36,(flags&~0xf00000)|(alignment.bit_length()<<20))
        result[start:start+8]=label.encode('ascii').ljust(8,b'\0')
    if len(raw)!=len(result):
        raise ValueError('COFF file size changed')
    return bytes(result)

def guid_order(original):
    """Only reorder the immutable public DirectX identifier records in a copy."""
    data=bytearray(original)
    if original[:8]!=b'!<arch>\n':raise ValueError('Not a COFF library')
    p=8;count=0
    while p<len(data):
        if data[p+58:p+60]!=b'\x60\n':raise ValueError('Bad library header')
        n=int(data[p+48:p+58])
        member=original[p:p+16].strip()
        if member not in (b'/',b'//'):
            obj=original[p+60:p+60+n]
            machine,sections=struct.unpack_from('<HH',obj)
            if machine!=0x14c:raise ValueError('Unexpected library architecture')
            labels=[]
            for j in range(sections):
                at=20+j*40
                name=obj[at:at+8].rstrip(b'\0')
                if name in (b'.debug$S',b'.drectve'):continue
                size,offset=struct.unpack_from('<II',obj,at+16)
                flags=struct.unpack_from('<I',obj,at+36)[0]
                if name!=b'.rdata' or size!=16 or flags!=0x40301040 or not offset:
                    raise ValueError('Expected only readonly aligned DirectX identifiers')
                labels.append((j+1,'.rdata','.rdata$1'))
            data[p+60:p+60+n]=tagged(obj,labels)
            count+=len(labels)
        p+=60+n+n%2
    if count!=556 or len(data)!=len(original):raise ValueError('Unexpected GUID layout')
    return bytes(data)

