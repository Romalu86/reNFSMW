#include "../eagl4anim/Skeleton.h"
struct D3DXMATRIX;
extern "C" D3DXMATRIX* __stdcall D3DXMatrixMultiply(D3DXMATRIX* result,const D3DXMATRIX* firstMatrix,const D3DXMATRIX* secondMatrix);
static void MatrixMultiplyDefault(EAGL4::Transform* result,const EAGL4::Transform* a,const EAGL4::Transform* b)
{
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(result),reinterpret_cast<const D3DXMATRIX*>(b),reinterpret_cast<const D3DXMATRIX*>(a));
}
namespace EAGL4Anim { MatrixMultiplier MatrixMultiply=MatrixMultiplyDefault; }
