#pragma once

// Narrow x86 ABI declarations for the thirteen actual d3dx9_26.dll imports.
// These are storage/call contracts, not replacement math implementations.
#if defined(_MSC_VER)
# define D3DX26_CALL __stdcall
# define D3DX26_IMPORT __declspec(dllimport)
#elif defined(__i386__)
# define D3DX26_CALL __attribute__((stdcall))
# if defined(_WIN32)
#  define D3DX26_IMPORT __attribute__((dllimport))
# else
#  define D3DX26_IMPORT
# endif
#else
# error This recovered D3DX ABI targets 32-bit x86 only.
#endif

struct D3DXMATRIX { float m[4][4]; };
struct D3DXVECTOR3 { float x, y, z; };
struct D3DXVECTOR4 { float x, y, z, w; };
static_assert(sizeof(D3DXMATRIX) == 64, "Native matrix storage");
static_assert(sizeof(D3DXVECTOR3) == 12, "Native vector3 storage");
static_assert(sizeof(D3DXVECTOR4) == 16, "Native vector4 storage");

extern "C" {
D3DX26_IMPORT D3DXMATRIX* D3DX26_CALL D3DXMatrixMultiply(D3DXMATRIX*, const D3DXMATRIX*, const D3DXMATRIX*);
D3DX26_IMPORT D3DXVECTOR4* D3DX26_CALL D3DXVec4Transform(D3DXVECTOR4*, const D3DXVECTOR4*, const D3DXMATRIX*);
D3DX26_IMPORT D3DXVECTOR4* D3DX26_CALL D3DXVec3Transform(D3DXVECTOR4*, const D3DXVECTOR3*, const D3DXMATRIX*);
D3DX26_IMPORT D3DXMATRIX* D3DX26_CALL D3DXMatrixInverse(D3DXMATRIX*, float*, const D3DXMATRIX*);
D3DX26_IMPORT D3DXMATRIX* D3DX26_CALL D3DXMatrixOrthoLH(D3DXMATRIX*, float, float, float, float);
D3DX26_IMPORT D3DXMATRIX* D3DX26_CALL D3DXMatrixPerspectiveLH(D3DXMATRIX*, float, float, float, float);
D3DX26_IMPORT D3DXMATRIX* D3DX26_CALL D3DXMatrixTranslation(D3DXMATRIX*, float, float, float);
D3DX26_IMPORT D3DXVECTOR3* D3DX26_CALL D3DXVec3TransformCoordArray(D3DXVECTOR3*, unsigned int, const D3DXVECTOR3*, unsigned int, const D3DXMATRIX*, unsigned int);
D3DX26_IMPORT D3DXVECTOR3* D3DX26_CALL D3DXVec3Normalize(D3DXVECTOR3*, const D3DXVECTOR3*);
D3DX26_IMPORT D3DXVECTOR3* D3DX26_CALL D3DXVec3TransformNormal(D3DXVECTOR3*, const D3DXVECTOR3*, const D3DXMATRIX*);
D3DX26_IMPORT D3DXMATRIX* D3DX26_CALL D3DXMatrixTranspose(D3DXMATRIX*, const D3DXMATRIX*);
}
