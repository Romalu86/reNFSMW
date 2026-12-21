/* Lua 5.0.1; EA typed allocator contract, see lua.h license. */
#ifndef lmem_h
#define lmem_h
#include <stddef.h>
#include "llimits.h"
#include "lua.h"
#define MEMERRMSG "not enough memory"
typedef enum LuaAllocType {
  LUAALLOC_INVALID=0, LUAALLOC_CHAR=1, LUAALLOC_FIRST=1, LUAALLOC_INT=2,
  LUAALLOC_STATE=3, LUAALLOC_GLOBALSTATE=4, LUAALLOC_TABLE=5,
  LUAALLOC_TOBJECT=6, LUAALLOC_LOCVAR=7, LUAALLOC_TSTRINGPTR=8,
  LUAALLOC_GCOBJECTPTR=9, LUAALLOC_INSTRUCTION=10, LUAALLOC_CALLINFO=11,
  LUAALLOC_CLOSURE=12, LUAALLOC_UPVAL=13, LUAALLOC_PROTO=14,
  LUAALLOC_PROTOPTR=15, LUAALLOC_UDATA=16, LUAALLOC_NODE=17, LUAALLOC_LAST=17
} LuaAllocType;
typedef void *(*LuaReallocator)(lua_State *, void *, unsigned int, unsigned int, LuaAllocType);
typedef void (*LuaDeallocator)(lua_State *, void *, unsigned int, LuaAllocType);
void luaM_setallocator(LuaReallocator allocate, LuaDeallocator release);
const char *luaM_gettypename(LuaAllocType type);
void *luaM_realloc(lua_State *L, void *oldblock, lu_mem oldsize, lu_mem size, LuaAllocType type);
void *luaM_growaux(lua_State *L, void *block, int *size, int size_elem,
                   int limit, const char *errormsg, LuaAllocType type);
/* The C89 callers supply the same LuaAllocType as the C11 selection. */
#define luaM_free(L,b,s,type) luaM_realloc(L,(b),(s),0,(type))
#define luaM_freelem(L,b,tag) luaM_realloc(L,(b),sizeof(*(b)),0,(tag))
#define luaM_freearray(L,b,n,t,tag) luaM_realloc(L,(b),cast(lu_mem,n)*cast(lu_mem,sizeof(t)),0,(tag))
#define luaM_malloc(L,s,type) luaM_realloc(L,NULL,0,(s),(type))
#define luaM_new(L,t,tag) cast(t *,luaM_malloc(L,sizeof(t),(tag)))
#define luaM_newvector(L,n,t,tag) cast(t *,luaM_malloc(L,cast(lu_mem,n)*cast(lu_mem,sizeof(t)),(tag)))
#define luaM_growvector(L,v,nelems,size,t,limit,e,tag) \
  if (((nelems)+1)>(size)) ((v)=cast(t *,luaM_growaux(L,v,&(size),sizeof(t),limit,e,(tag))))
#define luaM_reallocvector(L,v,oldn,n,t,tag) \
  ((v)=cast(t *,luaM_realloc(L,v,cast(lu_mem,oldn)*cast(lu_mem,sizeof(t)),cast(lu_mem,n)*cast(lu_mem,sizeof(t)),(tag))))
#endif
