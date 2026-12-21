#include "WGrid.h"
#include "../../../bware/inc/bware.hpp"
#pragma bss_seg(push, ".bss$W08")
WGrid* WGrid::fgGrid;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W07")
const UGroup* WGrid::fgMapGroup;
#pragma bss_seg(pop)
unsigned int WGrid::fNumGrids;
WGrid::WGrid(const UMath::Vector4& min,unsigned int rows,unsigned int cols,float edge)
    : fMin(min),fEdgeSize(edge),fInvEdgeSize(1.0f/edge),fNumRows(rows),fNumCols(cols)
{
    int count=static_cast<int>(rows*cols);
    fNodes=static_cast<WGridNode**>(bMalloc(static_cast<int>(4U*static_cast<unsigned int>(count)),0));
    for(int i=0;i<count;++i)fNodes[i]=0;
}
WGrid::~WGrid() { bFree(fNodes); }
void WGrid::Restart() { Shutdown();Init(fgMapGroup); }
bool WGrid::RangeCheck(const UMath::Vector3* points) const
{
    unsigned int row0,col0,row1,col1;
    GetRowCol(points[0],row0,col0);
    GetRowCol(points[1],row1,col1);
    if(row0>row1){unsigned int t=row0;row0=row1;row1=t;}
    if(col0>col1){unsigned int t=col0;col0=col1;col1=t;}
    if (row1-row0>20U) return false;
    return static_cast<bool>(col1-col0<=20U);
}
#pragma optimize("y", off)
void WGrid::FindNodesBox(const UMath::Vector4* points,UTL::Vector<unsigned int,16>& nodes) const
{
    unsigned int row0,col0,row1,col1;
    UMath::Vector3 first,last;
    first.x=points[0].x;first.z=points[0].z;
    last.x=points[1].x;last.z=points[1].z;
    GetRowCol(first,row0,col0);
    GetRowCol(last,row1,col1);
    if(row0>row1){unsigned int t=row0;row0=row1;row1=t;}
    if(col0>col1){unsigned int t=col0;col0=col1;col1=t;}
    if(row1-row0>20U)row1=row0;
    if(col1-col0>20U)col1=col0;
    RangeCheckROWCOL(row0,col0);
    RangeCheckROWCOL(row1,col1);
    for(unsigned int col=col0;col<=col1;++col)
        for(unsigned int row=row0;row<=row1;++row)
            nodes.push_back(GetNodeInd(row,col));
}
#pragma optimize("", on)
#pragma auto_inline(off)
void WGrid::FindNodes(const UMath::Vector3& position,float radius,UTL::Vector<unsigned int,16>& nodes) const
{
    UMath::Vector4 bounds[2];
    bounds[0].x=position.x-radius;bounds[0].y=bounds[1].y=0.0f;bounds[0].z=position.z-radius;
    bounds[1].x=radius+position.x;bounds[1].z=radius+position.z;
    FindNodesBox(bounds,nodes);
}
#pragma auto_inline(on)

// PC 0076CEB0..0076D0EF; complete36-byte WGrid allocation and original resource views.
void WGrid::Init(const UGroup* mapGroup)
{
    fgMapGroup=mapGroup;
    if(mapGroup) {
        const UGroup* cDatGroup=mapGroup->GroupLocateTag(0x43446174u);
        const UData* carpGridData=cDatGroup->DataLocateTag(0x43477264u);
        const WGrid* carpGrid=static_cast<const WGrid*>(carpGridData->GetDataConst());
        if(carpGrid->fNumRows && carpGrid->fNumCols)
            fgGrid=new(__FILE__,__LINE__) WGrid(carpGrid->fMin,carpGrid->fNumRows,carpGrid->fNumCols,carpGrid->fEdgeSize);
        else {
            UMath::Vector4 c;
            c.x=-10000.0f;c.y=-10000.0f;c.z=-10000.0f;c.w=1.0f;
            fgGrid=new(__FILE__,__LINE__) WGrid(c,2,2,10000.0f);
        }
        cDatGroup->DataCountType(0x4347636Eu);
        const UData* nodeDat=cDatGroup->DataLocateFirst(0x4347636Eu,0xFFFFFFFFu,0xFFFFFFFFu);
        if(nodeDat!=cDatGroup->DataEnd()) {
            const WGridNode* n=static_cast<const WGridNode*>(nodeDat->GetDataConst());
            for(unsigned int i=0;i<nodeDat->DataCount();++i) {
                fgGrid->fNodes[n->GetNodeInd()]=const_cast<WGridNode*>(n);
                n=reinterpret_cast<const WGridNode*>(reinterpret_cast<const char*>(n)+n->TotalSize());
            }
        }
    } else {
        UMath::Vector4 c;
        c.x=-10000.0f;c.y=-10000.0f;c.z=-10000.0f;c.w=1.0f;
        fgGrid=new WGrid(c,2,2,10000.0f);
    }
}

// PC 007816F0; canonical ShutDown owns the original list destructor boundary.
void WGrid::Shutdown()
{
    if(fgGrid) {
        for(int i=0;i<static_cast<int>(fgGrid->fNumRows*fgGrid->fNumCols);++i) {
            if(fgGrid->fNodes[i]) {
                fgGrid->fNodes[i]->ShutDown();
                fgGrid->fNodes[i]=0;
            }
        }
        delete fgGrid;
        fgGrid=0;
    }
    fgMapGroup=0;
}

#include <cmath>
extern "C" float rsqrt(float);

// Native data00905D48; exact original spelling is not proved.
int pcGridSegmentNodeLimit=100;

// Native0077AE80..0077B6C0. Original source overload and all native fallback branches.
void WGrid::FindNodes(const UMath::Vector4* seg,UTL::Vector<unsigned int,16>& nodeIndList) const
{
    float points[2][2]={{seg[0].x,seg[0].z},{seg[1].x,seg[1].z}};
    float fDirX=points[1][0]-points[0][0];
    float fDirY=points[1][1]-points[0][1];
    int iStartPosX=static_cast<int>(static_cast<long double>(static_cast<int>(static_cast<long double>(points[0][0])-fMin.x))*fInvEdgeSize);
    int iStartPosY=static_cast<int>(static_cast<long double>(static_cast<int>(static_cast<long double>(points[0][1])-fMin.z))*fInvEdgeSize);
    const bool bStartPosOut=iStartPosX<0 || iStartPosX>=static_cast<int>(fNumCols) || iStartPosY<0 || iStartPosY>=static_cast<int>(fNumRows);
    int iEndPosX=static_cast<int>(static_cast<long double>(static_cast<int>(static_cast<long double>(points[1][0])-fMin.x))*fInvEdgeSize);
    int iEndPosY=static_cast<int>(static_cast<long double>(static_cast<int>(static_cast<long double>(points[1][1])-fMin.z))*fInvEdgeSize);
    const bool bEndPosOut=iEndPosX<0 || iEndPosX>=static_cast<int>(fNumCols) || iEndPosY<0 || iEndPosY>=static_cast<int>(fNumRows);
    if(std::fabs(fDirX)<0.05f) fDirX=0.05f;
    if(std::fabs(fDirY)<0.05f) fDirY=0.05f;
    if(bStartPosOut)
    {
        if(bEndPosOut) return;
        const float fRevDirX=-fDirX,fRevDirY=-fDirY;
        const float fBarrierPosX=static_cast<float>(fRevDirX>0.0f ?
            static_cast<long double>(fNumCols)*fEdgeSize+fMin.x-0.1f : static_cast<long double>(fMin.x)+0.1f);
        const long double fBarrierPosY=fRevDirY>0.0f ?
            static_cast<long double>(fNumRows)*fEdgeSize+fMin.z-0.1f : static_cast<long double>(fMin.z)+0.1f;
        const long double fBarrierDistX=(static_cast<long double>(fBarrierPosX)-points[1][0])/fRevDirX;
        const float savedDistanceX=static_cast<float>(fBarrierDistX);
        const float fBarrierDistY=static_cast<float>((fBarrierPosY-points[1][1])/fRevDirY);
        if(fBarrierDistX<fBarrierDistY)
        {
            points[0][0]=fBarrierPosX;
            points[0][1]=static_cast<float>(static_cast<long double>(savedDistanceX)*fRevDirY+points[1][1]);
        }
        else
        {
            points[0][0]=static_cast<float>(static_cast<long double>(fBarrierDistY)*fRevDirX+points[1][0]);
            points[0][1]=static_cast<float>(fBarrierPosY);
        }
        iStartPosX=static_cast<int>(static_cast<long double>(static_cast<int>(static_cast<long double>(points[0][0])-fMin.x))*fInvEdgeSize);
        iStartPosY=static_cast<int>(static_cast<long double>(static_cast<int>(static_cast<long double>(points[0][1])-fMin.z))*fInvEdgeSize);
    }
    else if(bEndPosOut)
    {
        const long double fBarrierPosX=fDirX>0.0f ?
            static_cast<long double>(fNumCols)*fEdgeSize+fMin.x-0.1f : static_cast<long double>(fMin.x)+0.1f;
        const float fBarrierPosY=static_cast<float>(fDirY>0.0f ?
            static_cast<long double>(fNumRows)*fEdgeSize+fMin.z-0.1f : static_cast<long double>(fMin.z)+0.1f);
        const long double fBarrierDistX=(fBarrierPosX-points[0][0])/fDirX;
        const float savedDistanceX=static_cast<float>(fBarrierDistX);
        const float fBarrierDistY=static_cast<float>((static_cast<long double>(fBarrierPosY)-points[0][1])/fDirY);
        long double endX;
        if(fBarrierDistX<fBarrierDistY)
        {
            endX=fBarrierPosX;
            points[1][1]=static_cast<float>(static_cast<long double>(savedDistanceX)*fDirY+points[0][1]);
        }
        else
        {
            points[1][1]=fBarrierPosY;
            endX=static_cast<long double>(fBarrierDistY)*fDirX+points[0][0];
        }
        iEndPosX=static_cast<int>(static_cast<long double>(static_cast<int>(endX-fMin.x))*fInvEdgeSize);
        iEndPosY=static_cast<int>(static_cast<long double>(static_cast<int>(static_cast<long double>(points[1][1])-fMin.z))*fInvEdgeSize);
    }
    nodeIndList.push_back(static_cast<unsigned int>(iStartPosY)*fNumCols+static_cast<unsigned int>(iStartPosX));
    int iNumNodes=1;
    const long double length=rsqrt(static_cast<float>(static_cast<long double>(fDirY)*fDirY+static_cast<long double>(fDirX)*fDirX));
    const float savedLength=static_cast<float>(length);
    if(length<=fEdgeSize && (iStartPosX==iEndPosX || iStartPosY==iEndPosY))
    {
        if(iStartPosX!=iEndPosX || iStartPosY!=iEndPosY)
            nodeIndList.push_back(static_cast<unsigned int>(iEndPosY)*fNumCols+static_cast<unsigned int>(iEndPosX));
        return;
    }
    const long double inverseLength=1.0L/savedLength;
    const float fVx=static_cast<float>(fDirX*inverseLength);
    const long double extendedVy=fDirY*inverseLength;
    const float fVy=static_cast<float>(extendedVy);
    const float fInvVx=std::fabs(fVx)>=0.0001f ? static_cast<float>(1.0L/fVx) : 10000.0f;
    const long double absVy=extendedVy<0.0f ? -extendedVy : extendedVy;
    const float fInvVy=absVy>=0.0001f ? static_cast<float>(1.0L/extendedVy) : 10000.0f;
    const bool bEast=fVx>=0.0f,bNorth=extendedVy>=0.0f;
    float fCurX=points[0][0],fCurY=points[0][1];
    int iCurPosX=iStartPosX,iCurPosY=iStartPosY;
    const double scaledX=static_cast<double>(static_cast<long double>(points[0][0])*fInvEdgeSize);
    const double scaledY=static_cast<double>(static_cast<long double>(points[0][1])*fInvEdgeSize);
    float fWallX=static_cast<float>(static_cast<long double>(bEast?std::ceil(scaledX):std::floor(scaledX))*fEdgeSize);
    float fWallY=static_cast<float>(static_cast<long double>(bNorth?std::ceil(scaledY):std::floor(scaledY))*fEdgeSize);
    while(iCurPosX!=iEndPosX && iCurPosY!=iEndPosY)
    {
        const long double fRx=(static_cast<long double>(fWallX)-fCurX)*fInvVx;
        const float fRy=static_cast<float>((static_cast<long double>(fWallY)-fCurY)*fInvVy);
        if(fRx<fRy)
        {
            fCurX=fWallX;
            fCurY=static_cast<float>(fRx*fVy+fCurY);
            if(bEast) { fWallX+=fEdgeSize;++iCurPosX; }
            else { fWallX-=fEdgeSize;--iCurPosX; }
        }
        else
        {
            fCurY=fWallY;
            fCurX=static_cast<float>(static_cast<long double>(fRy)*fVx+fCurX);
            if(bNorth) { fWallY+=fEdgeSize;++iCurPosY; }
            else { fWallY-=fEdgeSize;--iCurPosY; }
        }
        nodeIndList.push_back(static_cast<unsigned int>(iCurPosY)*fNumCols+static_cast<unsigned int>(iCurPosX));
        if(++iNumNodes>pcGridSegmentNodeLimit) goto too_many_nodes;
    }
    if(iCurPosX==iEndPosX)
    {
        if(iCurPosY==iEndPosY) return;
        if(bNorth)
        {
            for(++iCurPosY;iCurPosY<=iEndPosY;++iCurPosY)
            {
                nodeIndList.push_back(static_cast<unsigned int>(iCurPosY)*fNumCols+static_cast<unsigned int>(iCurPosX));
                if(++iNumNodes>pcGridSegmentNodeLimit) goto too_many_nodes;
            }
        }
        else
        {
            for(--iCurPosY;iCurPosY>=iEndPosY;--iCurPosY)
            {
                nodeIndList.push_back(static_cast<unsigned int>(iCurPosY)*fNumCols+static_cast<unsigned int>(iCurPosX));
                if(++iNumNodes>pcGridSegmentNodeLimit) goto too_many_nodes;
            }
        }
    }
    else if(bEast)
    {
        for(++iCurPosX;iCurPosX<=iEndPosX;++iCurPosX)
        {
            nodeIndList.push_back(static_cast<unsigned int>(iCurPosY)*fNumCols+static_cast<unsigned int>(iCurPosX));
            if(++iNumNodes>pcGridSegmentNodeLimit) goto too_many_nodes;
        }
    }
    else
    {
        for(--iCurPosX;iCurPosX>=iEndPosX;--iCurPosX)
        {
            nodeIndList.push_back(static_cast<unsigned int>(iCurPosY)*fNumCols+static_cast<unsigned int>(iCurPosX));
            if(++iNumNodes>pcGridSegmentNodeLimit) goto too_many_nodes;
        }
    }
    return;
too_many_nodes:
    nodeIndList.clear();
    UMath::Vector3 position;
    position.x=seg[0].x;position.z=seg[0].z;
    WGrid::Get().FindNodes(position,1.0f,nodeIndList);
}
