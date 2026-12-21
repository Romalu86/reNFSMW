#pragma once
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
    static void Init(const UGroup*);
    static void Shutdown();
    static void Restart();
    bool IsValidNode(unsigned short);
    WGridNode* FindNode(const UMath::Vector3&) const;
    WGridNode* FindNode(const UMath::Vector4&) const;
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
    void GetRowCol(const UMath::Vector4&,unsigned int&,unsigned int&) const;
    void FindNodes(const UMath::Vector4&,const UMath::Vector4&,UTL::Vector<unsigned int,16>&) const;
    void FindNodes(const UMath::Vector4*,UTL::Vector<unsigned int,16>&) const;
    void FindNodes(const UMath::Vector3&,float,UTL::Vector<unsigned int,16>&) const;
    void FindNodes(OBB*,UTL::Vector<unsigned int,16>&) const;
    void FindNodes(const UMath::Vector3&,float,float,UTL::Vector<unsigned int,16>&) const;
    bool RangeCheck(const UMath::Vector3*) const;
    void RangeCheckROWCOL(unsigned int& row,unsigned int& col) const
    {
        if(col>=fNumCols)
        {
            if(col>=0x7FFFFFFFU) col=0;
            else col=fNumCols-1;
        }
        if(row>=fNumRows)
        {
            if(row>=0x7FFFFFFFU) row=0;
            else row=fNumRows-1;
        }
}
    UMath::Vector4 fMin;
    float fEdgeSize,fInvEdgeSize;
    unsigned int fNumRows,fNumCols;
    WGridNode** fNodes;
private:
    friend struct VehicleNavigationBindings;
    WGrid(const UMath::Vector4&,unsigned int,unsigned int,float);
    ~WGrid();
    void FindNodesBox(const UMath::Vector4*,UTL::Vector<unsigned int,16>&) const;
    static WGrid* fgGrid;
    static const UGroup* fgMapGroup;
    static unsigned int fNumGrids;
};

// R24 native effect and original own header definition scope.
inline bool WGrid::Initialized()
{
    return fgGrid != 0;
}
