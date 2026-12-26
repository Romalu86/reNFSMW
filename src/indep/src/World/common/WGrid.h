#pragma once
#include "../../Identifiers/WorldFlags.hpp"
#include "WGridNode.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../../libs/support/utility/UGroup.h"
#include "../../../libs/support/utility/UTLVector.h"
class OBB;
class WGrid
{
public:
    static bool Initialized();
    static WGrid& Get() { return *fgGrid; }
    static void Init(const UGroup* mapGroup);
    static void Shutdown();
    static void Restart();
    bool IsValidNode(unsigned short nodeIndex);
    WGridNode* FindNode(const UMath::Vector3& vector) const;
    WGridNode* FindNode(const UMath::Vector4& vector) const;
    WGridNode* GetNode(unsigned int row,unsigned int col) const
    { return fNodes[GetNodeInd(row,col)]; }
    WGridNode* GetNode(unsigned int index) const
    { unsigned int row,col;GetRowCol(index,row,col);return GetNode(row,col); }
    unsigned int GetNodeInd(unsigned int row,unsigned int col) const
    { return row*fNumCols+col; }
    void GetRowCol(unsigned int index,unsigned int& row,unsigned int& col) const
    { row=index/fNumCols;col=index-row*fNumCols;RangeCheckROWCOL(row,col); }
    void GetRowCol(const UMath::Vector3& point,unsigned int& row,unsigned int& col) const
    {
        col=static_cast<unsigned int>(static_cast<int>((point.x-fMin.x)*fInvEdgeSize));
        row=static_cast<unsigned int>(static_cast<int>((point.z-fMin.z)*fInvEdgeSize));
        RangeCheckROWCOL(row,col);
    }
    void GetRowCol(const UMath::Vector4& vector,unsigned int& row,unsigned int& column) const;
    void FindNodes(const UMath::Vector4& minBounds,const UMath::Vector4& maxBounds,UTL::Vector<unsigned int,16>& nodeIndices) const;
    void FindNodes(const UMath::Vector4* seg,UTL::Vector<unsigned int,16>& nodeIndList) const;
    void FindNodes(const UMath::Vector3& position,float radius,UTL::Vector<unsigned int,16>& nodes) const;
    void FindNodes(OBB* seg,UTL::Vector<unsigned int,16>& nodeIndList) const;
    void FindNodes(const UMath::Vector3& pt,float radiusInner,float radiusOuter,UTL::Vector<unsigned int,16>& nodeIndList) const;
    bool RangeCheck(const UMath::Vector3* pts) const;
    void RangeCheckROWCOL(unsigned int& row,unsigned int& col) const
    {
        if(col>=fNumCols)
        {
            if(col>=WORLD_GRID_NEGATIVE_INDEX_THRESHOLD) col=0;
            else col=fNumCols-1;
        }
        if(row>=fNumRows)
        {
            if(row>=WORLD_GRID_NEGATIVE_INDEX_THRESHOLD) row=0;
            else row=fNumRows-1;
        }
}
    UMath::Vector4 fMin;
    float fEdgeSize,fInvEdgeSize;
    unsigned int fNumRows,fNumCols;
    WGridNode** fNodes;
private:
    friend struct VehicleNavigationBindings;
    WGrid(const UMath::Vector4& vector,unsigned int rows,unsigned int cols,float edgeSize);
    ~WGrid();
    void FindNodesBox(const UMath::Vector4* pts,UTL::Vector<unsigned int,16>& nodeIndList) const;
    static WGrid* fgGrid;
    static const UGroup* fgMapGroup;
    static unsigned int fNumGrids;
};

inline bool WGrid::Initialized()
{
    return fgGrid != 0;
}
