#include "../../../indep/src/ecstasy/eEnvMap.hpp"

eEnvMap TheOnlyEnvMap; //00982D60, Views+0 and Cameras+32.

// PC 006BD610..006BD616; PS2 eGetEnvMap__Fv.
eEnvMap* eGetEnvMap()
{
    return &TheOnlyEnvMap;
}

#include "../../../pc/src/ecstasy/eViewPlat.hpp"
#include <d3d9.h>
#include "../../../pc/src/ecstasy/GraphicsResources.hpp"
#include "../../../dependencies/DirectX9/D3DX26Math.hpp"
#include "../../../indep/src/ecstasy/eMath.hpp"
#include "../../../indep/src/misc/Timer.hpp"
#include <cstring>

#pragma data_seg(push, ".data$W24")
float environmentMapNearPlane=0.5f;    //008F9010
float environmentMapFarPlane=100.0f;   //008F9014
unsigned short environmentMapFieldOfView=0x4000; //00987DB8, CRT00888B20
 #pragma data_seg(pop)
#pragma data_seg(push, ".data$W25")
unsigned int environmentFaceUpdatePeriods[3]={6,4,1};
#pragma data_seg(pop) //008F901C
int environmentFaceSchedule[3][6][6]={ //008F9028..008F91D7
    {{1,0,0,0,0,0},{0,1,0,0,0,0},{0,0,1,0,0,0},
     {0,0,0,1,0,0},{0,0,0,0,1,0},{0,0,0,0,0,1}},
    {{1,1,0,0,1,0},{1,0,1,0,1,0},{1,0,0,1,1,0},
     {1,0,0,0,1,1},{0,0,0,0,0,0},{0,0,0,0,0,0}},
    {{1,1,1,1,1,1},{0,0,0,0,0,0},{0,0,0,0,0,0},
     {0,0,0,0,0,0},{0,0,0,0,0,0},{0,0,0,0,0,0}}
};
 //00901760
#pragma bss_seg(push)
#pragma data_seg(push)
#pragma bss_seg()
#pragma data_seg()
bVector3 environmentUpVector(0.0f, 0.0f, 1.0f, 0.0f);
#pragma data_seg(pop)
#pragma bss_seg(pop)

// PC006DA350..006DA8DF. Original own eEnvMapE.cpp procedure00CC6A7C.
#pragma inline_depth(0)
void eEnvMap::UpdateCameras(bVector3* viewer_world_position,bVector3* envmap_world_position)
{
    bVector3 a(0.0f, 0.0f, 0.0f, 0.0f);
    bVector3 b(1.0f, 0.0f, 0.0f, 0.0f);
    bMatrix4 camera_basis;
    BuildGraphicsLookAtMatrix(&camera_basis,&a,&b,&environmentUpVector);
    camera_basis.v0.w=0.0f;
    camera_basis.v1.w=0.0f;
    camera_basis.v2.w=0.0f;
    camera_basis.v3.x=0.0f;camera_basis.v3.y=0.0f;camera_basis.v3.z=0.0f;camera_basis.v3.w=1.0f;
    bMatrix4 camera_lookat_car;
    BuildGraphicsLookAtMatrix(&camera_lookat_car,viewer_world_position,
        envmap_world_position,&environmentUpVector);
    camera_lookat_car.v0.w=0.0f;
    camera_lookat_car.v1.w=0.0f;
    camera_lookat_car.v2.w=0.0f;
    camera_lookat_car.v3.x=0.0f;camera_lookat_car.v3.y=0.0f;camera_lookat_car.v3.z=0.0f;camera_lookat_car.v3.w=1.0f;
    PcCopyMatrix4(&environmentLightingMatrix,&camera_lookat_car);
    bMatrix4 orientation;
    bTransposeMatrix(&orientation,&camera_basis);
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&orientation),
        reinterpret_cast<const D3DXMATRIX*>(&camera_lookat_car),
        reinterpret_cast<const D3DXMATRIX*>(&orientation));
    orientation.v0.w=0.0f;
    orientation.v1.w=0.0f;
    orientation.v2.w=0.0f;
    orientation.v3.x=0.0f;orientation.v3.y=0.0f;orientation.v3.z=0.0f;orientation.v3.w=1.0f;
    bTransposeMatrix(&orientation,&orientation);
    const unsigned int detail=pcVideoSettingsWords[2];
    const unsigned int direction_array_index=eFrameCounter
        % environmentFaceUpdatePeriods[detail-1];
    const float near_z=environmentMapNearPlane;
    const float far_z=environmentMapFarPlane;
    const int* schedule=environmentFaceSchedule[detail-1][direction_array_index];
    for (int face=0;face<6;++face)
    {
        eView* view=Views[face];
        if (!view)
            continue;
        Camera* camera=view->pCamera;
        view->Active=schedule[face]!=0;
        if (!camera)
            continue;
        eRenderTarget* target=view->RenderTargetTable[0];
        bMatrix4 matrix;
        PcCopyMatrix4(&matrix,eViews[1].pCamera->GetCameraMatrix());
        matrix.v3.x=0.0f;matrix.v3.y=0.0f;matrix.v3.z=0.0f;matrix.v3.w=1.0f;
        bMatrix4 mirrorMatrix;
        mirrorMatrix.v0.x=1.0f;mirrorMatrix.v0.y=0.0f;mirrorMatrix.v0.z=0.0f;mirrorMatrix.v0.w=0.0f;
        mirrorMatrix.v1.x=0.0f;mirrorMatrix.v1.y=-1.0f;mirrorMatrix.v1.z=0.0f;mirrorMatrix.v1.w=0.0f;
        mirrorMatrix.v2.x=0.0f;mirrorMatrix.v2.y=0.0f;mirrorMatrix.v2.z=1.0f;mirrorMatrix.v2.w=0.0f;
        mirrorMatrix.v3.x=0.0f;mirrorMatrix.v3.y=0.0f;mirrorMatrix.v3.z=0.0f;mirrorMatrix.v3.w=1.0f;
        switch (target->ID)
        {
        case 5:
            eRotateY(&matrix,&matrix,0x8000);
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&mirrorMatrix));
            eRotateY(&matrix,&matrix,0x4000);
            break;
        case 6:
            eRotateY(&matrix,&matrix,0x8000);
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&mirrorMatrix));
            eRotateY(&matrix,&matrix,0xC000);
            break;
        case 7:
            eRotateY(&matrix,&matrix,0x8000);
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&mirrorMatrix));
            eRotateY(&matrix,&matrix,0x8000);
            eRotateX(&matrix,&matrix,0xC000);
            break;
        case 8:
            eRotateY(&matrix,&matrix,0x8000);
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&mirrorMatrix));
            eRotateY(&matrix,&matrix,0x8000);
            eRotateX(&matrix,&matrix,0x4000);
            break;
        case 9:
            eRotateY(&matrix,&matrix,0x8000);
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&mirrorMatrix));
            eRotateY(&matrix,&matrix,0x8000);
            break;
        case 10:
            eRotateY(&matrix,&matrix,0x8000);
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(&mirrorMatrix));
            break;
        default:
            std::memset(&matrix,0,sizeof(matrix));
            break;
        }
        matrix.v3.x=static_cast<float>(-((static_cast<float>(matrix.v2.x)*envmap_world_position->z
            +static_cast<float>(matrix.v1.x)*envmap_world_position->y)
            +static_cast<float>(matrix.v0.x)*envmap_world_position->x));
        matrix.v3.y=static_cast<float>(-((static_cast<float>(matrix.v2.y)*envmap_world_position->z
            +static_cast<float>(matrix.v1.y)*envmap_world_position->y)
            +static_cast<float>(matrix.v0.y)*envmap_world_position->x));
        matrix.v3.z=static_cast<float>(-((static_cast<float>(matrix.v2.z)*envmap_world_position->z
            +static_cast<float>(matrix.v1.z)*envmap_world_position->y)
            +static_cast<float>(matrix.v0.z)*envmap_world_position->x));
        camera->SetCameraMatrix(matrix,RealTimeElapsed);
        camera->SetRenderDash(0);
        camera->SetFocalDistance(0.0f);
        camera->SetNearZ(near_z);
        camera->SetFarZ(far_z);
        camera->SetFieldOfView(environmentMapFieldOfView);
    }
}
#pragma inline_depth()
