#pragma once
#include "../Identifiers/FrontEnd.hpp"
#include "FEObject.h"
#include "FETypes.h"
class FEWideString;
struct ListBoxResource
{
    unsigned int Handle;
    unsigned int UserParam;
    unsigned int ResourceIndex;
    ListBoxResource() : Handle(0), UserParam(0), ResourceIndex(0) {}
    void Set(unsigned int handle, unsigned int param, unsigned int index)
    { Handle = handle; UserParam = param; ResourceIndex = index; }
};
struct FEListBoxCell
{
    unsigned int ulColor;
    FEPoint stScale;
    ListBoxResource stResource;
    unsigned int ulType;
    unsigned int ulJustification;
    union _u
    {
        struct r { float left, top, right, bottom; } rect;
        struct string { short* psString; unsigned int ulLabelHash; } string;
    } u;
    FEListBoxCell() : ulColor(0), stScale(1.0f), ulType(0)
    { u.string.psString = 0; u.string.ulLabelHash = DIALOG_MESSAGE_NOTHING_NATIVE; }
    unsigned int GetLabelHash() const;
    const short* GetStringPtr() const;
    FEWideString GetString() const;
    const FERect& GetUV() const { return *reinterpret_cast<const FERect*>(&u.rect); }
    FERect& SetUV() { return *reinterpret_cast<FERect*>(&u.rect); }
};
struct FEListEntryData
{
    float fValue;
    float fCummulativeValue;
    unsigned int ulJustification;
};
class FEListBox : public FEObject
{
    unsigned int mulFlags;
    unsigned int mulNumColumns;
    unsigned int mulNumRows;
    FEPoint mstViewDimensions;
    FEPoint mstCurrentLocation;
    FEListEntryData* mpstColumnData;
    FEListEntryData* mpstRowData;
    FEPoint mstSelectionSpeed;
    unsigned int mulCurrentColumn;
    unsigned int mulCurrentRow;
    FEListBoxCell* mpstCells;
    FEPoint mstTargetLocation;
    FEPoint mstDirection;
    float mfCurrentAlpha;
    float mfAlphaDelta;
public:
    FEListBox();
    FEListBox(const FEListBox& Object);
    virtual ~FEListBox();
    void Initialize(unsigned int ulNumColumns, unsigned int ulNumRows);
    void Terminate();
    using FEObject::Clone;
    FEObject* Clone();
    void SetNumColumns(unsigned int ulNumColumns);
    void SetNumRows(unsigned int ulNumRows);
    void SetViewDimensions(const FEPoint& stViewDimensions) { mstViewDimensions = stViewDimensions; }
    void SetCurrentLocation(const FEPoint& stCurrentLocation);
    void SetSelectionSpeed(const FEPoint& stSelectionSpeed) { mstSelectionSpeed = stSelectionSpeed; }
    void SetCurrentColumn(unsigned int ulCurrentColumn)
    {
        unsigned int current;
        if (mulNumColumns > 0u)
        {
            if (ulCurrentColumn >= mulNumColumns) current = mulNumColumns - 1;
            else current = ulCurrentColumn;
        }
        else current = 0;
        mulCurrentColumn = current;
    }
    void SetCurrentRow(unsigned int ulCurrentRow)
    {
        unsigned int current;
        if (mulNumRows > 0u)
        {
            if (ulCurrentRow >= mulNumRows) current = mulNumRows - 1;
            else current = ulCurrentRow;
        }
        else current = 0;
        mulCurrentRow = current;
    }
    void IncrementCellByRow();
    void IncrementCellByColumn();
    void SetColumnWidth(float fWidth);
    void SetColumnJustification(unsigned int ulJustification);
    void SetRowHeight(float fHeight);
    void SetRowJustification(unsigned int ulJustification);
    void SetCellColor(const FEColor& stColor) { const unsigned int value=stColor; GetPCellData(mulCurrentColumn, mulCurrentRow)->ulColor = value; }
    void SetCellScale(const FEPoint& scale) { GetPCellData(mulCurrentColumn, mulCurrentRow)->stScale = scale; }
    void SetCellResource(unsigned int ulResHandle, unsigned int ulResParam, unsigned int ulResIndex)
    { GetPCellData(mulCurrentColumn, mulCurrentRow)->stResource.Set(ulResHandle, ulResParam, ulResIndex); }
    void SetCellType(unsigned int ulType);
    void SetCellUV(const FERect& stUV) { GetPCellData(mulCurrentColumn, mulCurrentRow)->SetUV() = stUV; }
    void SetCellString(const short* psString);
    unsigned int GetNumColumns() const { return mulNumColumns; }
    unsigned int GetNumRows() const { return mulNumRows; }
    const FEPoint& GetViewDimensions() const;
    const FEPoint& GetCurrentLocation() const;
    const FEListEntryData* GetColumnData(unsigned int ulColumn) const { return &mpstColumnData[ulColumn]; }
    const FEListEntryData* GetRowData(unsigned int ulRow) const { return &mpstRowData[ulRow]; }
    const FEPoint& GetSelectionSpeed() const;
    unsigned int GetCurrentColumn() const;
    unsigned int GetCurrentRow() const;
    const FEListBoxCell* GetCellData(unsigned int ulColumn, unsigned int ulRow) const
    { return &mpstCells[ulRow * mulNumColumns + ulColumn]; }
    const FEListBoxCell* GetCurrentCellData() const { return GetCellData(mulCurrentColumn, mulCurrentRow); }
    const FEListEntryData* GetCurrentColumnData() const { return &mpstColumnData[mulCurrentColumn]; }
    const FEListEntryData* GetCurrentRowData() const { return &mpstRowData[mulCurrentRow]; }
    unsigned int GetFirstVisibleColumn() const;
    unsigned int GetFirstVisibleRow() const;
    unsigned int GetLastVisibleColumn() const;
    unsigned int GetLastVisibleRow() const;
    float GetAlphaHilite() const;
    bool GetCellInfo(unsigned int ulColumn, unsigned int ulRow, FERect& stCellRect, FERect& stClippedCellRect, FEListBoxCell& stCellInfo, unsigned int& justification) const;
    bool IsCurrent(unsigned int ulColumn, unsigned int ulRow) const;
    void ScrollSelection(int lColumnNum, int lRowNum);
    void Update(float fNumTicks);
    void SetAutoWrap(bool bStopWrap);
    bool IsAutoWrap() const;
private:
    FEListBoxCell* GetPCellData(unsigned int ulColumn, unsigned int ulRow)
    { return &mpstCells[ulRow * mulNumColumns + ulColumn]; }
    FEListEntryData* GetPColumnData(unsigned int ulColumn) { return &mpstColumnData[ulColumn]; }
    FEListEntryData* GetPRowData(unsigned int ulRow) { return &mpstRowData[ulRow]; }
    static void InitializeListEntry(FEListEntryData* pstEntries, unsigned int ulNumEntries);
    static void InitializeCell(FEListBoxCell* pstCells, unsigned int ulNumCells);
    void CleanupColumns();
    void CleanupRows();
    void CleanupCells();
    void RecalculateCummulative();
    void CompleteScroll();
    friend class FECodeListBox;

    friend class FEPackageReader;
};
