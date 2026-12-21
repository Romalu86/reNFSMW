#include "../eagl4anim/Skeleton.h"
struct D3DXMATRIX;
extern "C" D3DXMATRIX* __stdcall D3DXMatrixMultiply(D3DXMATRIX*,const D3DXMATRIX*,const D3DXMATRIX*);
static void MatrixMultiplyDefault(EAGL4::Transform* out,const EAGL4::Transform* a,const EAGL4::Transform* b)
{
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(out),reinterpret_cast<const D3DXMATRIX*>(b),reinterpret_cast<const D3DXMATRIX*>(a));
}
namespace EAGL4Anim { MatrixMultiplier MatrixMultiply=MatrixMultiplyDefault; }
