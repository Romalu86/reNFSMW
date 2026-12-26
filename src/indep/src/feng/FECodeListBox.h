#pragma once
#include "../Identifiers/FrontEndFlags.hpp"
#include "FEListBox.h"
class FEGameInterface;
class FECodeListBox;
typedef void (*FECodeListBoxSelectCB)(FECodeListBox*);
typedef void (*FECodeListBoxSetCellCB)(void*, FECodeListBox*, unsigned int, unsigned int);
class FECodeListBox : public FEObject
{
    FEGameInterface* mpobRenderer;
    unsigned int mulNumVisibleColumns;
    unsigned int mulNumVisibleRows;
    unsigned int mulFlags;
    unsigned int mulNumTotalColumns;
    unsigned int mulNumTotalRows;
    unsigned int mulCurrentVirtualColumn;
    unsigned int mulCurrentVirtualRow;
    unsigned int mulTargetColumn;
    unsigned int mulTargetRow;
    FEPoint mstViewDimensions;
    FEListBoxCell* mpstCells;
    unsigned int mulNumStrings;
    unsigned int mulStringSize;
    unsigned int mulCurrentString;
    short** mppsStringData;
    short* mpsStrings;
    float mfCurrentAlpha;
    float mfAlphaDelta;
    FEColor mstSelectionColor;
    FECodeListBoxSelectCB mpSelectionCallback;
    FECodeListBoxSetCellCB mpSetCellCallback;
    void* mpvCallbackData;
    static FECodeListBoxSelectCB mpDefaultCallback;
public:
    FECodeListBox();
    FECodeListBox(const FECodeListBox& Object, bool bReference);
    virtual ~FECodeListBox();
    void Initialize(unsigned int ulNumVisCols, unsigned int ulNumVisRows);
    virtual FEObject* Clone(bool bReference);
    void CopyProperties(const FECodeListBox& Object);
    void SetGameInterface(FEGameInterface* pobGameInterface) { mpobRenderer = pobGameInterface; }
    void FillAllCells();
    void SetTotalNumColumns(unsigned int ulNumTotalColumns);
    void SetTotalNumRows(unsigned int ulNumTotalRows);
    void SetCurrent(unsigned int ulCurrentColumn, unsigned int ulCurrentRow);
    void SetCurrentColumn(unsigned int ulVCurrentColumn);
    void SetCurrentRow(unsigned int ulVCurrentRow);
    void SetViewDimensions(const FEPoint& stViewDimensions) { mstViewDimensions = stViewDimensions; }
    unsigned int GetTotalNumColumns() const;
    unsigned int GetTotalNumRows() const;
    unsigned int GetNumVisColumns() const { return mulNumVisibleColumns; }
    unsigned int GetNumVisRows() const { return mulNumVisibleRows; }
    unsigned int GetCurrentColumn() const;
    unsigned int GetCurrentRow() const;
    const FEPoint& GetViewDimensions() const;
    void SetCellColor(unsigned int ulStartColumn, unsigned int ulStartRow, unsigned int color, unsigned int ulNumColumns, unsigned int ulNumRows);
    void SetCellScale(unsigned int ulStartColumn, unsigned int ulStartRow, const FEPoint& scale, unsigned int ulNumColumns, unsigned int ulNumRows);
    void SetCellResource(unsigned int ulStartColumn, unsigned int ulStartRow, unsigned int ulResHandle, unsigned int ulResParam, unsigned int ulResIndex, unsigned int ulNumColumns, unsigned int ulNumRows);
    void SetCellJustification(unsigned int ulStartColumn, unsigned int ulStartRow, unsigned int justification, unsigned int ulNumColumns, unsigned int ulNumRows);
    void SetCellType(unsigned int ulStartColumn, unsigned int ulStartRow, unsigned int ulType, unsigned int ulNumColumns, unsigned int ulNumRows);
    void SetCellUV(unsigned int ulColumn, unsigned int ulRow, const FERect& stUV);
    void SetCellString(unsigned int ulColumn, unsigned int ulRow, const short* psString, unsigned int ulLabelHash);
    void SetCellData(unsigned int ulStartColumn, unsigned int ulStartRow, unsigned int ulColor, const FEPoint& stScale, unsigned int ulJustification, unsigned int ulType, unsigned int ulNumColumns, unsigned int ulNumRows);
    void SetAllTypeResource(unsigned int ulType, unsigned int ulResHandle, unsigned int ulResParam, unsigned int ulResIndex);
    void SetAllType(unsigned int ulType);
    void SetAllColor(unsigned int ulColor);
    void SetAllScale(const FEPoint& stScale);
    void SetAllJustication(unsigned int ulJustification);
    const FEListBoxCell* GetCellData(unsigned int ulColumnIndex, unsigned int ulRowIndex) const;
    void AllocateStrings(unsigned int ulNumStrings, unsigned int ulStringSize);
    unsigned int GetNumStrings() const;
    unsigned int GetSizeStrings() const;
    unsigned int GetFirstVisibleColumn() const;
    unsigned int GetFirstVisibleRow() const;
    unsigned int GetLastVisibleColumn() const;
    unsigned int GetLastVisibleRow() const;
    bool GetCellInfo(unsigned int ulColumn, unsigned int ulRow, FERect& stCellRect, FEListBoxCell& stCellInfo) const;
    bool IsCurrent(unsigned int ulColumn, unsigned int ulRow) const;
    void ScrollSelection(int lColumnNum, int lRowNum);
    void Update(float fNumTicks);
    float GetAlphaHilite() const { return mfCurrentAlpha; }
    void SetFlags(unsigned int ulFlag, bool bSet)
    { ulFlag &= FE_LIST_WRITABLE_FLAGS; if (bSet) mulFlags |= ulFlag; else mulFlags &= ~ulFlag; }
    unsigned int GetFlags() const;
    void SetSelectionColor(const FEColor& stColor)
    {
        FEColor& target = mstSelectionColor;
        target.a = stColor.a;
        target.r = stColor.r;
        target.g = stColor.g;
        target.b = stColor.b;
    }
    const FEColor& GetSelectionColor() const { return mstSelectionColor; }
    void Reset();
    void SetSetCellCallback(FECodeListBoxSetCellCB pCallback, void* pvData);
    static void DefaultSelectCallback(FECodeListBox* pobListBox);
    void SetSelectionCallback(FECodeListBoxSelectCB pSelectionCallback);
    static void SetDefaultSelectionCallback(FECodeListBoxSelectCB pSelectionCallback);
    unsigned int GetVisualSelectionColumn();
    unsigned int GetVisualSelectionRow();
private:
    short* AllocateString();
    void DeallocateString(short* psString);
    FEListBoxCell* GetPCellData(unsigned int ulColumnIndex, unsigned int ulRowIndex) const
    { int r = GetRealRow(ulRowIndex); return &mpstCells[r * mulNumVisibleColumns + GetRealColumn(ulColumnIndex)]; }
    FEListBoxCell* GetRealCellData(int lColumnIndex, int lRowIndex)
    { return &mpstCells[lRowIndex * mulNumVisibleColumns + lColumnIndex]; }
    int GetRealColumn(int i) const;
    int GetRealRow(int i) const;
    int GetNewVirtual(int lNum, int lCurrent, int lNumTotal, unsigned int ulBuildFlag0, unsigned int ulBuildFlag1);
    bool CheckMovement(int lNumMove, int lCurrentVirtual, int lTarget, int lNumTotal, int lNumVis);
    bool MakeMove(int lNumMove, unsigned int& ulCurrentVirtual, unsigned int& ulTarget, unsigned int ulNumTotal, unsigned int ulNumVis);
    bool ScrollSelection(int lNumMove, unsigned int& ulCurrentVirtual, unsigned int& ulTarget, unsigned int ulNumTotal, unsigned int ulNumVis, bool bColumn);
    unsigned int CalculateCurrentFromTarget(unsigned int ulTarget, unsigned int ulNumTotal, unsigned int ulNumVisible);
    void SetPCellType(FEListBoxCell* pstCell, unsigned int ulType);
};
