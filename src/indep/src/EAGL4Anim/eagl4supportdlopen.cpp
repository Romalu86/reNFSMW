#include "../Identifiers/AnimationFlags.hpp"
#include "../Identifiers/Resources.hpp"
#include <C99Format.h>
#include "../eagl4anim/eagl4supportdlopen.h"
#include <cstdio>
#include <cstring>
#include <cstdint>

namespace EAGL4Tool {
typedef unsigned int Elf32_Addr;
typedef unsigned short Elf32_Half;
typedef unsigned int Elf32_Off;
typedef int Elf32_Sword;
typedef unsigned int Elf32_Word;
struct ELFHeader {
    unsigned char e_ident[16];
    Elf32_Half e_type,e_machine;
    Elf32_Word e_version;
    Elf32_Addr e_entry;
    Elf32_Off e_phoff,e_shoff;
    Elf32_Word e_flags;
    Elf32_Half e_ehsize,e_phentsize,e_phnum,e_shentsize,e_shnum,e_shstrndx;
};
struct ELFSectionHeader {
    Elf32_Word sh_name,sh_type,sh_flags;
    Elf32_Addr sh_addr;
    union { Elf32_Off sh_offset; void* sh_voffset; };
    Elf32_Word sh_size;
    union { Elf32_Word sh_link; void* sh_vlink; };
    union { Elf32_Word sh_info; void* sh_vinfo; };
    Elf32_Word sh_addralign,sh_entsize;
};
struct ELF32_Sym {
    Elf32_Word st_name;
    Elf32_Addr st_value;
    Elf32_Word st_size;
    unsigned char st_info,st_other;
    Elf32_Half st_shndx;
};
struct ELF32_Rel { Elf32_Addr r_offset; Elf32_Word r_info; };
struct ELF32_Rela { Elf32_Addr r_offset; Elf32_Word r_info; Elf32_Sword r_addend; };
}
namespace EAGL4 {
struct DynamicLoader::DestructorEntry { Destructor d; void* data; };
struct DynamicLoader::RuntimeAllocDestructorEntry {
    static void* operator new(std::size_t size) { return EAGL4Internal::EAGL4Malloc(size,0); }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    RuntimeAllocDestructorEntry(RuntimeAllocDestructor d,void* data,int auxData)
        : d(d),data(data),auxData(auxData),next(0) {}
    RuntimeAllocDestructor d;
    void* data;
    int auxData;
    RuntimeAllocDestructorEntry* next;
};
struct HashPointer {
    static void* operator new(std::size_t size) { return EAGL4Internal::EAGL4Malloc(size,0); }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    explicit HashPointer(DynamicLoader* pDynamicLoader)
    {
        next=0;
        strtab=0;
        resolved=false;
        symbols_num=0;
        symtab=0;
        sections=0;
        e=0;
        chain=0;
        isOriginal=0;
        mpDynamicLoader=pDynamicLoader;
        pSearchFunction=0;
    }
    ~HashPointer()
    {
        if (chain) EAGL4Internal::EAGL4Free(chain,static_cast<unsigned int>(symbols_num)*4u);
        if (isOriginal) EAGL4Internal::EAGL4Free(isOriginal,static_cast<unsigned int>(symbols_num));
    }
    bool IsResolved();
    DynamicLoader& GetDynamicLoader();
    HashPointer* next;
    HashPointer* prev;
    char* strtab;
    bool resolved;
    int symbols_num;
    EAGL4Tool::ELF32_Sym* symtab;
    EAGL4Tool::ELFSectionHeader* sections;
    EAGL4Tool::ELFHeader* e;
    unsigned long hash[256];
    unsigned long* chain;
    bool* isOriginal;
    DynamicLoader* mpDynamicLoader;
    DynamicUserCallback pSearchFunction;
};
#pragma bss_seg(push, ".bss$675")
static HashPointer* hashhead;
#pragma bss_seg(pop)
SymbolPool DynamicLoader::gSymbolPool;
ConstructorPool DynamicLoader::gConsPool;
RuntimeAllocConstructorPool DynamicLoader::gRuntimeAllocConsPool;
static unsigned long elfhash(const char* name)
{
    unsigned long h=0;
    while (*name) {
        h=(h<<4)+static_cast<unsigned long>(static_cast<int>(static_cast<signed char>(*name)));
        ++name;
        const unsigned long g=h&0xf0000000ul;
        if (g) h^=g>>24;
        h&=~g;
    }
    return h&0xfful;
}
DynamicLoader::DynamicLoader(void* d,unsigned int len,DynamicUserCallback pSearchFunction)
    : handle(0)
{
    mpData=static_cast<char*>(d);
    mSearchCallback=pSearchFunction;
    nDestructors=0;
    destructors=0;
    RuntimeAllocDestructors=0;
    mDataLen=len;
    mpReloc=0;
    mNumPatchAddresses=0;
    mMaxPatchAddresses=0;
    mpPatchAddresses32=0;
    mIsResolved=false;
    Initialize(pSearchFunction);
    Resolve();
}

DynamicLoader::DynamicLoader(void* d,unsigned int len,void* r,bool delayResolve,DynamicUserCallback pSearchFunction)
{
    mpData=static_cast<char*>(d);
    mDataLen=len;
    handle=0;
    nDestructors=0;
    destructors=0;
    RuntimeAllocDestructors=0;
    mpReloc=static_cast<char*>(r);
    mSearchCallback=pSearchFunction;
    mNumPatchAddresses=0;
    mMaxPatchAddresses=0;
    mpPatchAddresses32=0;
    mIsResolved=false;
    Initialize(pSearchFunction);
    if (!delayResolve) Resolve();
}

bool DynamicLoader::DoVersionCheck()
{
    return true;
}

DynamicLoader::~DynamicLoader()
{
    Release();
    RunDestructors();
    if (mpPatchAddresses32) EAGL4Internal::EAGL4Free(mpPatchAddresses32,static_cast<unsigned int>(mMaxPatchAddresses));
    mpPatchAddresses32=0;
}

void DynamicLoader::Release()
{
    if (handle) {
        HashPointer* h=static_cast<HashPointer*>(handle);
        if (h->prev) h->prev->next=h->next;
        else hashhead=h->next;
        if (h->next) h->next->prev=h->prev;
        delete h;
        handle=0;
    }
    mIsResolved=false;
}

void DynamicLoader::RunDestructors()
{
    if (destructors) {
        for (int i=nDestructors-1;i>=0;--i) destructors[i].d(destructors[i].data);
        EAGL4Internal::EAGL4Free(destructors,static_cast<unsigned int>(nDestructors)*8u);
        destructors=0;
    }
    RuntimeAllocDestructorEntry* de=RuntimeAllocDestructors;
    while (de) {
        RuntimeAllocDestructorEntry* tempde=de->next;
        de->d(de->data,de->auxData);
        delete de;
        de=tempde;
    }
    RuntimeAllocDestructors=0;
}

int DynamicLoader::GetCount() const
{
    if (!handle)
        return 0;
    return static_cast<HashPointer*>(handle)->symbols_num;
}

void* DynamicLoader::GetElfData() const
{
    return mpData;
}

DynamicLoader::Symbol DynamicLoader::GetSymbol(int i) const
{
    Symbol r;
    HashPointer* h=static_cast<HashPointer*>(handle);
    if (!h) return r;
    EAGL4Tool::ELF32_Sym* s=h->symtab;
    if (i<0 || i>=h->symbols_num) return r;
    r.name=h->strtab+s[i].st_name;
    r.type=r.name+std::strlen(r.name)+1;
    if (static_cast<unsigned char>(*r.type)==RESOURCE_SYMBOL_TYPE_SEPARATOR) ++r.type;
    else --r.type;
    const unsigned char kind=s[i].st_other;
    r.isInternalRef=kind!=2 && kind!=3 && kind!=4 && kind!=5;
    const int iIndex=s[i].st_shndx;
    if (kind==1) r.data=reinterpret_cast<void*>(s[i].st_value);
    else if (iIndex>0 && iIndex<h->e->e_shnum) r.data=reinterpret_cast<void*>(h->sections[iIndex].sh_offset+s[i].st_value);
    return r;
}

int DynamicLoader::GetIndex(const char* name) const
{
    HashPointer* h=static_cast<HashPointer*>(handle);
    if (!h) return -1;
    unsigned long j=h->hash[elfhash(name)];
    while (j!=RESOURCE_SYMBOL_END_OF_CHAIN) {
        EAGL4Tool::ELF32_Sym* s=h->symtab;
        if (std::strcmp(name,h->strtab+s[j].st_name)==0) {
            const int iIndex=s[j].st_shndx;
            if (iIndex>0 && iIndex<h->e->e_shnum) return static_cast<int>(j);
        }
        j=h->chain[j];
    }
    return -1;
}

bool DynamicLoader::GetAddr(const char* type,const char* name,void*& result) const
{
    result=0;
    HashPointer* h=static_cast<HashPointer*>(handle);
    if (!h) return false;
    EAGL4Tool::ELF32_Sym* s=h->symtab;
    unsigned long j=h->hash[elfhash(name)];
    while (j!=RESOURCE_SYMBOL_END_OF_CHAIN) {
        if (j<=static_cast<unsigned int>(h->symbols_num)) {
            const char* symbolName=h->strtab+s[j].st_name;
            const char* symbolType=symbolName+std::strlen(name)+1;
            if (static_cast<unsigned char>(*symbolType)==RESOURCE_SYMBOL_TYPE_SEPARATOR) ++symbolType;
            else --symbolType;
            if (std::strcmp(name,symbolName)==0 && std::strcmp(type,symbolType)==0) {
                const int iIndex=s[j].st_shndx;
                if (s[j].st_other==1) { result=reinterpret_cast<void*>(s[j].st_value); return true; }
                if (iIndex>0 && iIndex<h->e->e_shnum) {
                    result=reinterpret_cast<void*>(h->sections[iIndex].sh_offset+s[j].st_value);
                    return true;
                }
            }
        }
        j=h->chain[j];
    }
    if (mSearchCallback) {
        bool valid=false;
        result=mSearchCallback(name,valid);
        if (valid) return true;
    }
    return false;
}

bool DynamicLoader::GetNextSymbol(const char* type,int& iIndex,Symbol& result) const
{
    while (iIndex<GetCount()) {
        const int current=iIndex;
        Symbol s=GetSymbol(current);
        if (std::strcmp(type,s.type)==0) {
            result=s;
            ++iIndex;
            return true;
        }
        iIndex=current+1;
    }
    return false;
}

bool DynamicLoader::GetNextAddr(const char* type,int& iIndex,void*& addr) const
{
    Symbol s;
    if (GetNextSymbol(type,iIndex,s)) { addr=s.data; return true; }
    return false;
}

template <typename Function> static __forceinline Function FindInConstructorPool(SymbolPool& pool,const char* type)
{
    bool valid;
    Function result=reinterpret_cast<Function>(pool.Search(type,valid));
    if (valid) return result;
    return 0;
}
void DynamicLoader::RunConstructors()
{
    const int n=GetCount();
    int N=0;
    for (int i=0;i<n;++i) {
        Symbol s=GetSymbol(i);
        if (s.isInternalRef && FindInConstructorPool<Constructor>(gConsPool.conspool,s.type)) ++N;
    }
    if (N>0) {
        destructors=static_cast<DestructorEntry*>(EAGL4Internal::EAGL4Malloc(static_cast<unsigned int>(N)*8u,"EAGL4::dynamic destructor list"));
        N=0;
        for (int i=0;i<n;++i) {
            Symbol s=GetSymbol(i);
            if (s.isInternalRef) {
                if (std::strcmp("RenderMethod",s.type)==0) continue;
                Constructor c=FindInConstructorPool<Constructor>(gConsPool.conspool,s.type);
                if (!c) continue;
                Destructor d=FindInConstructorPool<Destructor>(gConsPool.despool,s.type);
                void* data=s.data;
                c(data,this,s.name);
                destructors[N].d=d;
                destructors[N].data=data;
                ++N;
            }
        }
    }
    nDestructors=N;
}

void DynamicLoader::AddPatchAddress(void* pPatchAddress)
{
    if (!mMaxPatchAddresses) {
        mMaxPatchAddresses=64;
        mpPatchAddresses32=static_cast<unsigned int**>(EAGL4Internal::EAGL4Malloc(256,"DynamicLoader::AddPatchAddress"));
    } else if (mNumPatchAddresses>=mMaxPatchAddresses) {
        unsigned int** pNew=static_cast<unsigned int**>(EAGL4Internal::EAGL4Malloc(static_cast<unsigned int>(mMaxPatchAddresses)*8u,"DynamicLoader::AddPatchAddress"));
        std::memcpy(pNew,mpPatchAddresses32,static_cast<unsigned int>(mMaxPatchAddresses)*4u);
        EAGL4Internal::EAGL4Free(mpPatchAddresses32,static_cast<unsigned int>(mMaxPatchAddresses));
        const int newCapacity=static_cast<int>(static_cast<unsigned int>(mMaxPatchAddresses)*2u);
        mpPatchAddresses32=pNew;
        mMaxPatchAddresses=newCapacity;
    }
    mpPatchAddresses32[mNumPatchAddresses]=static_cast<unsigned int*>(pPatchAddress);
    ++mNumPatchAddresses;
}

const char* DynamicLoader::RegisterVar(const char* name,void* addr)
{
    return gSymbolPool.AddSymbol(name,addr);
}

void DynamicLoader::UnRegisterVar(const char* name)
{
    gSymbolPool.RemoveSymbol(name);
}

void* DynamicLoader::GetRegisteredVar(const char* name,bool& valid)
{
    return gSymbolPool.Search(name,valid);
}

}
namespace EAGL4 {
void* DynamicLoader::ELFAddr(unsigned int offset)
{
    if (offset<mDataLen) return mpData+offset;
    if (mpReloc) return mpReloc-mDataLen+offset;
    if (offset>mDataLen) return 0;
    return mpData+offset;
}
}

static void* dlsym(void* handle,const char* name)
{
    EAGL4::HashPointer* h=static_cast<EAGL4::HashPointer*>(handle);
    EAGL4Tool::ELF32_Sym* s=h->symtab;
    unsigned long j=h->hash[EAGL4::elfhash(name)];
    while (j!=RESOURCE_SYMBOL_END_OF_CHAIN) {
        if (h->isOriginal[j] && std::strcmp(name,h->strtab+s[j].st_name)==0) {
            const int iIndex=s[j].st_shndx;
            if (iIndex>0 && iIndex<h->e->e_shnum) return reinterpret_cast<void*>(h->sections[iIndex].sh_offset+s[j].st_value);
        }
        j=h->chain[j];
    }
    return 0;
}

namespace EAGL4 {
void DynamicLoader::Initialize(DynamicUserCallback pSearchFunction)
{
    HashPointer* h=new HashPointer(this);
    EAGL4Tool::ELFHeader* e=reinterpret_cast<EAGL4Tool::ELFHeader*>(mpData);
    h->e=e;
    EAGL4Tool::ELFSectionHeader* sheader=static_cast<EAGL4Tool::ELFSectionHeader*>(ELFAddr(e->e_shoff));
    h->sections=sheader;
    h->symtab=0;
    for (int i=0;i<e->e_shnum;++i) sheader[i].sh_voffset=ELFAddr(sheader[i].sh_offset);
    char* shstrtab=static_cast<char*>(sheader[e->e_shstrndx].sh_voffset);
    for (int i=0;i<e->e_shnum;++i) {
        EAGL4Tool::ELFSectionHeader* section=sheader+i;
        switch (section->sh_type) {
        case 2:
            section->sh_vlink=sheader[section->sh_link].sh_voffset;
            if (std::strcmp(shstrtab+section->sh_name,".symtab")==0) {
                h->symtab=static_cast<EAGL4Tool::ELF32_Sym*>(section->sh_voffset);
                h->symbols_num=static_cast<int>(section->sh_size)/16;
            }
            break;
        case 3:
            if (std::strcmp(shstrtab+section->sh_name,".strtab")==0) {
                char* s=static_cast<char*>(section->sh_voffset);
                h->strtab=s;
                int len=static_cast<int>(section->sh_size);
                while (len>0) {
                    const int slen=static_cast<int>(std::strlen(s));
                    if (s[0]=='_' && s[1]=='_') {
                        char* t=s+2;
                        const char* TYPE_SEPARATOR=":::";
                        char* type_separator=std::strstr(t,TYPE_SEPARATOR);
                        if (type_separator) {
                            char typebuf[128];
                            *type_separator=0;
                            C99Format::Print(typebuf,sizeof(typebuf),"%s",t);
                            char* tail=type_separator+std::strlen(TYPE_SEPARATOR);
                            const unsigned int nameLength=static_cast<unsigned int>(std::strlen(tail))+1u;
                            std::memmove(s,tail,nameLength);
                            s[nameLength]=RESOURCE_SYMBOL_TYPE_SEPARATOR;
                            std::memcpy(s+nameLength+1,typebuf,std::strlen(typebuf)+1);
                        }
                    }
                    len=static_cast<int>(static_cast<unsigned int>(len)-static_cast<unsigned int>(slen)-1u);
                    s+=slen+1;
                }
            }
            break;
        case 9:
            section->sh_vinfo=sheader[section->sh_info].sh_voffset;
            section->sh_vlink=sheader[section->sh_link].sh_voffset;
            break;
        }
    }
    h->pSearchFunction=pSearchFunction;
    for (unsigned int i=0;i<256;++i) h->hash[i]=RESOURCE_SYMBOL_END_OF_CHAIN;
    h->chain=static_cast<unsigned long*>(EAGL4Internal::EAGL4Malloc(static_cast<unsigned int>(h->symbols_num)*4u,"EAGL4::dynamic symbols"));
    h->isOriginal=static_cast<bool*>(EAGL4Internal::EAGL4Malloc(static_cast<unsigned int>(h->symbols_num),"EAGL4::dynamic symbols 2"));
    for (int i=0;i<h->symbols_num;++i) {
        EAGL4Tool::ELF32_Sym* sym=h->symtab+i;
        const unsigned long j=elfhash(h->strtab+sym->st_name);
        h->chain[i]=h->hash[j];
        h->hash[j]=static_cast<unsigned long>(i);
        h->isOriginal[i]=sym->st_shndx>0 && sym->st_shndx<e->e_shnum;
    }
    h->next=hashhead;
    if (hashhead) hashhead->prev=h;
    h->prev=0;
    handle=h;
    hashhead=h;
}
}

namespace EAGL4 {
void DynamicLoader::Resolve()
{
    HashPointer* h=static_cast<HashPointer*>(handle);
    if (!h || h->resolved) return;
    EAGL4Tool::ELFSectionHeader* sheader=h->sections;
    EAGL4Tool::ELFHeader* e=h->e;
    h->resolved=true;
    bool unresolved=false;
    int numUnresolved=0;
    char* unresolvedList[32];
    for (int i=0;i<e->e_shnum;++i) {
        EAGL4Tool::ELFSectionHeader* section=sheader+i;
        if (section->sh_type!=9) continue;
        int relocations=static_cast<int>(section->sh_size)/8;
        EAGL4Tool::ELF32_Rel* r=static_cast<EAGL4Tool::ELF32_Rel*>(section->sh_voffset);
        char* patchbase=static_cast<char*>(section->sh_vinfo);
        EAGL4Tool::ELF32_Sym* symtab=static_cast<EAGL4Tool::ELF32_Sym*>(section->sh_vlink);
        while (relocations!=0) {
            EAGL4Tool::ELF32_Sym* sym=symtab+(r->r_info>>8);
            unsigned int baseaddr=0;
            while ((sym->st_info&15)<=3) {
                const int iIndex=sym->st_shndx;
                if (iIndex>0 && iIndex<e->e_shnum) {
                    baseaddr=sheader[iIndex].sh_offset;
                    baseaddr+=sym->st_value;
                    break;
                }
                void* addr=0;
                HashPointer* hp=hashhead;
                while (hp) {
                    if (hp!=h) {
                        addr=dlsym(hp,h->strtab+sym->st_name);
                        if (addr) break;
                    }
                    hp=hp->next;
                }
                if (addr) {
                    sym->st_shndx=1;
                    sym->st_value=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(addr))-sheader[1].sh_offset;
                    sym->st_other=2;
                    continue;
                }
                if (h->pSearchFunction) {
                    bool valid;
                    addr=h->pSearchFunction(h->strtab+sym->st_name,valid);
                    if (valid) {
                        sym->st_shndx=1;
                        sym->st_value=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(addr))-sheader[1].sh_offset;
                        sym->st_other=3;
                        continue;
                    }
                }
                bool valid;
                addr=gSymbolPool.Search(h->strtab+sym->st_name,valid);
                if (valid) {
                    sym->st_shndx=1;
                    sym->st_value=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(addr))-sheader[1].sh_offset;
                    sym->st_other=4;
                    continue;
                }
                Symbol s;
                s.name=h->strtab+sym->st_name;
                s.type=s.name+std::strlen(s.name)+1;
                if (static_cast<unsigned char>(*s.type)==RESOURCE_SYMBOL_TYPE_SEPARATOR) ++s.type;
                else --s.type;
                if (std::strncmp("RUNTIME_ALLOC::",s.name,15)==0) {
                    const char* stripped_name=s.name+15;
                    RuntimeAllocConstructor c=gRuntimeAllocConsPool.FindConstructor(s.type);
                    if (c) {
                        RuntimeAllocDestructor d=gRuntimeAllocConsPool.FindDestructor(s.type);
                        int auxData;
                        bool bCallDestructor=false;
                        s.data=c(stripped_name,this,auxData,bCallDestructor,s.name);
                        if (bCallDestructor && s.data) {
                            RuntimeAllocDestructorEntry* de=new RuntimeAllocDestructorEntry(d,s.data,auxData);
                            de->next=RuntimeAllocDestructors;
                            RuntimeAllocDestructors=de;
                        }
                        sym->st_shndx=1;
                        sym->st_value=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(s.data))-sheader[1].sh_offset;
                        sym->st_other=5;
                        continue;
                    }
                }
                if (!unresolved) unresolved=true;
                if (numUnresolved<32) {
                    bool found=false;
                    char* name=h->strtab+sym->st_name;
                    for (int j=0;j<numUnresolved;++j) if (name==unresolvedList[j]) { found=true; break; }
                    if (!found) unresolvedList[numUnresolved++]=h->strtab+sym->st_name;
                }
                baseaddr+=sym->st_value;
                break;
            }
            unsigned int* patchaddr=reinterpret_cast<unsigned int*>(patchbase+r->r_offset);
            const unsigned int word=*patchaddr;
            switch (r->r_info&255u) {
            case 2: *patchaddr=word+baseaddr; break;
            case 4: *patchaddr=(word&EAGL_RELOCATION_OPCODE_MASK)|(((baseaddr+(word&EAGL_RELOCATION_TARGET_MASK)*4u)>>2)&EAGL_RELOCATION_TARGET_MASK); break;
            case 5: *reinterpret_cast<unsigned short*>(patchaddr)+=static_cast<unsigned short>(baseaddr>>16); break;
            case 6: *reinterpret_cast<unsigned short*>(patchaddr)+=static_cast<unsigned short>(baseaddr); break;
            }
            ++r;
            --relocations;
        }
    }
    RunConstructors();
    mIsResolved=true;
}
}

namespace EAGL4 {
void DynamicLoader::ReResolve(void* pNewAddr)
{
    HashPointer* h=static_cast<HashPointer*>(handle);
    const unsigned int RelOffset=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(pNewAddr)-reinterpret_cast<std::uintptr_t>(mpData));
    EAGL4Tool::ELFHeader* e=h->e;
    EAGL4Tool::ELF32_Sym* s=h->symtab;
    EAGL4Tool::ELFSectionHeader* sheader=h->sections;
    for (int i=0;i<e->e_shnum;++i) {
        EAGL4Tool::ELFSectionHeader* section=sheader+i;
        if (section->sh_type==9) {
            int relocations=static_cast<int>(section->sh_size)/8;
            char* patchbase=static_cast<char*>(section->sh_vinfo);
            EAGL4Tool::ELF32_Rel* r=static_cast<EAGL4Tool::ELF32_Rel*>(section->sh_voffset);
            while (relocations!=0) {
                EAGL4Tool::ELF32_Sym* sym=s+(r->r_info>>8);
                unsigned int* patchaddr=reinterpret_cast<unsigned int*>(patchbase+r->r_offset);
                unsigned int baseaddr=RelOffset;
                const unsigned char kind=sym->st_other;
                if (kind==2) {
                    HashPointer* hp=hashhead;
                    while (hp) {
                        if (hp!=h) {
                            void* addr=dlsym(hp,h->strtab+sym->st_name);
                            if (addr) { baseaddr=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(addr))-*patchaddr; break; }
                        }
                        hp=hp->next;
                    }
                }
                if (!(kind>2 && kind<=5)) {
                    switch (r->r_info&255u) {
                    case 2: *patchaddr+=baseaddr; break;
                    case 4: {
                        const unsigned int word=*patchaddr;
                        const int shifted=static_cast<int>(baseaddr+(word&EAGL_RELOCATION_TARGET_MASK)*4u)>>2;
                        *patchaddr=(word&EAGL_RELOCATION_OPCODE_MASK)|(static_cast<unsigned int>(shifted)&EAGL_RELOCATION_TARGET_MASK);
                        break;
                    }
                    case 5: *reinterpret_cast<unsigned short*>(patchaddr)+=static_cast<unsigned short>(static_cast<int>(baseaddr)>>16); break;
                    case 6: *reinterpret_cast<unsigned short*>(patchaddr)+=static_cast<unsigned short>(baseaddr); break;
                    }
                }
                ++r;
                --relocations;
            }
        }
        if (section->sh_offset) section->sh_offset+=RelOffset;
        if (section->sh_link) section->sh_link+=RelOffset;
        if (section->sh_info) section->sh_info+=RelOffset;
    }
    if (h->e) h->e=reinterpret_cast<EAGL4Tool::ELFHeader*>(reinterpret_cast<std::uintptr_t>(h->e)+RelOffset);
    if (h->sections) h->sections=reinterpret_cast<EAGL4Tool::ELFSectionHeader*>(reinterpret_cast<std::uintptr_t>(h->sections)+RelOffset);
    if (h->symtab) h->symtab=reinterpret_cast<EAGL4Tool::ELF32_Sym*>(reinterpret_cast<std::uintptr_t>(h->symtab)+RelOffset);
    if (h->strtab) h->strtab=reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(h->strtab)+RelOffset);
    if (mpData) mpData=reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(mpData)+RelOffset);
    if (destructors) {
        for (int i=nDestructors-1;i>=0;--i) destructors[i].data=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(destructors[i].data)+RelOffset);
    }
    for (int i=0;i<mNumPatchAddresses;++i) *mpPatchAddresses32[i]+=RelOffset;
    mIsResolved=true;
}
}

namespace EAGL4 { char DynamicLoader::AnimBankType[]="AnimationBank"; }

namespace EAGL4 {

char DynamicLoader::SkeletonType[]="Skeleton";
}
