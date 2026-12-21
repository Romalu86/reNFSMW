#pragma once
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
    { u.string.psString = 0; u.string.ulLabelHash = 0xffffffff; }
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
    FEListBox(const FEListBox&);
    virtual ~FEListBox();
    void Initialize(unsigned int, unsigned int);
    void Terminate();
    using FEObject::Clone;
    FEObject* Clone();
    void SetNumColumns(unsigned int);
    void SetNumRows(unsigned int);
    void SetViewDimensions(const FEPoint& value) { mstViewDimensions = value; }
    void SetCurrentLocation(const FEPoint&);
    void SetSelectionSpeed(const FEPoint& value) { mstSelectionSpeed = value; }
    void SetCurrentColumn(unsigned int value)
    {
        unsigned int current;
        if (mulNumColumns > 0u)
        {
            if (value >= mulNumColumns) current = mulNumColumns - 1;
            else current = value;
        }
        else current = 0;
        mulCurrentColumn = current;
    }
    void SetCurrentRow(unsigned int value)
    {
        unsigned int current;
        if (mulNumRows > 0u)
        {
            if (value >= mulNumRows) current = mulNumRows - 1;
            else current = value;
        }
        else current = 0;
        mulCurrentRow = current;
    }
    void IncrementCellByRow();
    void IncrementCellByColumn();
    void SetColumnWidth(float);
    void SetColumnJustification(unsigned int);
    void SetRowHeight(float);
    void SetRowJustification(unsigned int);
    void SetCellColor(const FEColor& color) { const unsigned int value=color; GetPCellData(mulCurrentColumn, mulCurrentRow)->ulColor = value; }
    void SetCellScale(const FEPoint& scale) { GetPCellData(mulCurrentColumn, mulCurrentRow)->stScale = scale; }
    void SetCellResource(unsigned int handle, unsigned int param, unsigned int index)
    { GetPCellData(mulCurrentColumn, mulCurrentRow)->stResource.Set(handle, param, index); }
    void SetCellType(unsigned int);
    void SetCellUV(const FERect& uv) { GetPCellData(mulCurrentColumn, mulCurrentRow)->SetUV() = uv; }
    void SetCellString(const short*);
    unsigned int GetNumColumns() const { return mulNumColumns; }
    unsigned int GetNumRows() const { return mulNumRows; }
    const FEPoint& GetViewDimensions() const;
    const FEPoint& GetCurrentLocation() const;
    const FEListEntryData* GetColumnData(unsigned int index) const { return &mpstColumnData[index]; }
    const FEListEntryData* GetRowData(unsigned int index) const { return &mpstRowData[index]; }
    const FEPoint& GetSelectionSpeed() const;
    unsigned int GetCurrentColumn() const;
    unsigned int GetCurrentRow() const;
    const FEListBoxCell* GetCellData(unsigned int column, unsigned int row) const
    { return &mpstCells[row * mulNumColumns + column]; }
    const FEListBoxCell* GetCurrentCellData() const { return GetCellData(mulCurrentColumn, mulCurrentRow); }
    const FEListEntryData* GetCurrentColumnData() const { return &mpstColumnData[mulCurrentColumn]; }
    const FEListEntryData* GetCurrentRowData() const { return &mpstRowData[mulCurrentRow]; }
    unsigned int GetFirstVisibleColumn() const;
    unsigned int GetFirstVisibleRow() const;
    unsigned int GetLastVisibleColumn() const;
    unsigned int GetLastVisibleRow() const;
    float GetAlphaHilite() const;
    bool GetCellInfo(unsigned int, unsigned int, FERect&, FERect&, FEListBoxCell&, unsigned int&) const;
    bool IsCurrent(unsigned int, unsigned int) const;
    void ScrollSelection(int, int);
    void Update(float);
    void SetAutoWrap(bool);
    bool IsAutoWrap() const;
private:
    FEListBoxCell* GetPCellData(unsigned int column, unsigned int row)
    { return &mpstCells[row * mulNumColumns + column]; }
    FEListEntryData* GetPColumnData(unsigned int index) { return &mpstColumnData[index]; }
    FEListEntryData* GetPRowData(unsigned int index) { return &mpstRowData[index]; }
    static void InitializeListEntry(FEListEntryData*, unsigned int);
    static void InitializeCell(FEListBoxCell*, unsigned int);
    void CleanupColumns();
    void CleanupRows();
    void CleanupCells();
    void RecalculateCummulative();
    void CompleteScroll();
    friend class FECodeListBox;
    // Access inferred from the original reader methods and direct PC field writes.
    friend class FEPackageReader;
};
