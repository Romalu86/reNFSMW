#include <stdlib.h>

#define lmem_c

#include "lua.h"

#include "ldebug.h"
#include "ldo.h"
#include "lmem.h"
#include "lobject.h"
#include "lstate.h"

#pragma bss_seg(push, ".bss$755")
static LuaReallocator allocateBlock;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$756")
static LuaDeallocator releaseBlock;
#pragma bss_seg(pop)
void luaM_setallocator(LuaReallocator allocate, LuaDeallocator release) {
  allocateBlock = allocate;
  releaseBlock = release;
}
const char *luaM_gettypename(LuaAllocType type) {
  static const char *const names[] = {"INVALID", "CHAR", "INT", "STATE",
    "GLOBALSTATE", "TABLE", "TOBJECT", "LOCVAR", "TSTRINGPTR", "GCOBJECTPTR",
    "INSTRUCTION", "CALLINFO", "CLOSURE", "UPVAL", "PROTO", "PROTOPTR", "UDATA", "NODE"};
  return type >= LUAALLOC_CHAR && type <= LUAALLOC_NODE ? names[type] : names[0];
}

#define MINSIZEARRAY	4

void *luaM_growaux (lua_State *L, void *block, int *size, int size_elems,
                    int limit, const char *errormsg, LuaAllocType type) {
  void *newblock;
  int newsize = (*size)*2;
  if (newsize < MINSIZEARRAY)
    newsize = MINSIZEARRAY;
  else if (*size >= limit/2) {
    if (*size < limit - MINSIZEARRAY)
      newsize = limit;
    else luaG_runerror(L, errormsg);
  }
  newblock = luaM_realloc(L, block,
                          cast(lu_mem, *size)*cast(lu_mem, size_elems),
                          cast(lu_mem, newsize)*cast(lu_mem, size_elems), type);
  *size = newsize;
  return newblock;
}

void *luaM_realloc (lua_State *L, void *block, lu_mem oldsize, lu_mem size, LuaAllocType type) {

  if (size == 0) {
    if (block != NULL) {
      releaseBlock(L, block, oldsize, type);
      block = NULL;
    }
    else return NULL;
  }
  else if (size >= MAX_SIZET)
    luaG_runerror(L, "memory allocation error: block too big");
  else {
    block = allocateBlock(L, block, oldsize, size, type);
    if (block == NULL) {
      if (L)
        luaD_throw(L, LUA_ERRMEM);
      else return NULL;
    }
  }
  if (L) {

    G(L)->nblocks -= oldsize;
    G(L)->nblocks += size;
  }
  return block;
}
