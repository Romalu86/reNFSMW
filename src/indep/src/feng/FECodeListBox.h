#pragma once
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
    FECodeListBox(const FECodeListBox&, bool reference);
    virtual ~FECodeListBox();
    void Initialize(unsigned int, unsigned int);
    virtual FEObject* Clone(bool reference);
    void CopyProperties(const FECodeListBox&);
    void SetGameInterface(FEGameInterface* game) { mpobRenderer = game; }
    void FillAllCells();
    void SetTotalNumColumns(unsigned int);
    void SetTotalNumRows(unsigned int);
    void SetCurrent(unsigned int, unsigned int);
    void SetCurrentColumn(unsigned int);
    void SetCurrentRow(unsigned int);
    void SetViewDimensions(const FEPoint& view) { mstViewDimensions = view; }
    unsigned int GetTotalNumColumns() const;
    unsigned int GetTotalNumRows() const;
    unsigned int GetNumVisColumns() const { return mulNumVisibleColumns; }
    unsigned int GetNumVisRows() const { return mulNumVisibleRows; }
    unsigned int GetCurrentColumn() const;
    unsigned int GetCurrentRow() const;
    const FEPoint& GetViewDimensions() const;
    void SetCellColor(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    void SetCellScale(unsigned int, unsigned int, const FEPoint&, unsigned int, unsigned int);
    void SetCellResource(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    void SetCellJustification(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    void SetCellType(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    void SetCellUV(unsigned int, unsigned int, const FERect&);
    void SetCellString(unsigned int, unsigned int, const short*, unsigned int);
    void SetCellData(unsigned int, unsigned int, unsigned int, const FEPoint&, unsigned int, unsigned int, unsigned int, unsigned int);
    void SetAllTypeResource(unsigned int, unsigned int, unsigned int, unsigned int);
    void SetAllType(unsigned int);
    void SetAllColor(unsigned int);
    void SetAllScale(const FEPoint&);
    void SetAllJustication(unsigned int);
    const FEListBoxCell* GetCellData(unsigned int, unsigned int) const;
    void AllocateStrings(unsigned int, unsigned int);
    unsigned int GetNumStrings() const;
    unsigned int GetSizeStrings() const;
    unsigned int GetFirstVisibleColumn() const;
    unsigned int GetFirstVisibleRow() const;
    unsigned int GetLastVisibleColumn() const;
    unsigned int GetLastVisibleRow() const;
    bool GetCellInfo(unsigned int, unsigned int, FERect&, FEListBoxCell&) const;
    bool IsCurrent(unsigned int, unsigned int) const;
    void ScrollSelection(int, int);
    void Update(float);
    float GetAlphaHilite() const { return mfCurrentAlpha; }
    void SetFlags(unsigned int flag, bool set)
    { flag &= 0xfffffffe; if (set) mulFlags |= flag; else mulFlags &= ~flag; }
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
    void SetSetCellCallback(FECodeListBoxSetCellCB, void*);
    static void DefaultSelectCallback(FECodeListBox*);
    void SetSelectionCallback(FECodeListBoxSelectCB);
    static void SetDefaultSelectionCallback(FECodeListBoxSelectCB);
    unsigned int GetVisualSelectionColumn();
    unsigned int GetVisualSelectionRow();
private:
    short* AllocateString();
    void DeallocateString(short*);
    FEListBoxCell* GetPCellData(unsigned int column, unsigned int row) const
    { int r = GetRealRow(row); return &mpstCells[r * mulNumVisibleColumns + GetRealColumn(column)]; }
    FEListBoxCell* GetRealCellData(int column, int row)
    { return &mpstCells[row * mulNumVisibleColumns + column]; }
    int GetRealColumn(int) const;
    int GetRealRow(int) const;
    int GetNewVirtual(int, int, int, unsigned int, unsigned int);
    bool CheckMovement(int, int, int, int, int);
    bool MakeMove(int, unsigned int&, unsigned int&, unsigned int, unsigned int);
    bool ScrollSelection(int, unsigned int&, unsigned int&, unsigned int, unsigned int, bool);
    unsigned int CalculateCurrentFromTarget(unsigned int, unsigned int, unsigned int);
    void SetPCellType(FEListBoxCell*, unsigned int);
};
