#include <cstring>
#include "FEWideString.h"
#include "FECodeListBox.h"
#include "FEGameInterface.h"

FECodeListBoxSelectCB FECodeListBox::mpDefaultCallback = FECodeListBox::DefaultSelectCallback;

FECodeListBox::FECodeListBox()
    : mpobRenderer(0), mulNumVisibleColumns(0), mulNumVisibleRows(0), mulFlags(2),
      mulNumTotalColumns(0), mulNumTotalRows(0), mulCurrentVirtualColumn(0),
      mulCurrentVirtualRow(0), mulTargetColumn(0), mulTargetRow(0),
      mstViewDimensions(0.0f), mpstCells(0), mulNumStrings(0), mulStringSize(0),
      mulCurrentString(0), mppsStringData(0), mpsStrings(0), mfCurrentAlpha(1.0f),
      mfAlphaDelta(-1.0f / 720.0f), mstSelectionColor(0xffffffff),
      mpSelectionCallback(mpDefaultCallback), mpSetCellCallback(0), mpvCallbackData(0)
{
    Type = FE_CodeList;
}

FECodeListBox::~FECodeListBox()
{
    if (mpstCells != 0) delete[] mpstCells;
    if (mpsStrings != 0) delete[] mpsStrings;
    if (mppsStringData != 0) delete[] mppsStringData;
}

void FECodeListBox::SetTotalNumColumns(unsigned int columns)
{
    mulNumTotalColumns = columns;
    mulCurrentVirtualColumn = CalculateCurrentFromTarget(mulTargetColumn, columns, mulNumVisibleColumns);
}

void FECodeListBox::SetTotalNumRows(unsigned int rows)
{
    mulNumTotalRows = rows;
    mulCurrentVirtualRow = CalculateCurrentFromTarget(mulTargetRow, rows, mulNumVisibleRows);
}

void FECodeListBox::SetCurrent(unsigned int column, unsigned int row)
{
    mulTargetColumn = column;
    mulTargetRow = row;
    mulCurrentVirtualColumn = CalculateCurrentFromTarget(column, mulNumTotalColumns, mulNumVisibleColumns);
    mulCurrentVirtualRow = CalculateCurrentFromTarget(row, mulNumTotalRows, mulNumVisibleRows);
    FillAllCells();
}

void FECodeListBox::SetCurrentColumn(unsigned int column)
{
    mulTargetColumn = column;
    mulCurrentVirtualColumn = CalculateCurrentFromTarget(column, mulNumTotalColumns, mulNumVisibleColumns);
    FillAllCells();
}

void FECodeListBox::SetCurrentRow(unsigned int row)
{
    mulTargetRow = row;
    mulCurrentVirtualRow = CalculateCurrentFromTarget(row, mulNumTotalRows, mulNumVisibleRows);
    FillAllCells();
}

void FECodeListBox::Reset()
{
    if ((mulFlags & 8) != 0)
        SetCurrent(mulNumVisibleColumns / 2, mulNumVisibleRows / 2);
    else
        SetCurrent(0, 0);
}

void FECodeListBox::Update(float ticks)
{
    if (mpSelectionCallback != 0)
        mpSelectionCallback(this);
    mfCurrentAlpha += mfAlphaDelta * ticks;
    if (mfCurrentAlpha < 0.0f) {
        mfCurrentAlpha = 0.0f;
        mfAlphaDelta = -mfAlphaDelta;
    } else if (mfCurrentAlpha > 1.0f) {
        mfCurrentAlpha = 1.0f;
        mfAlphaDelta = -mfAlphaDelta;
    }
}

void FECodeListBox::DefaultSelectCallback(FECodeListBox* list)
{
    FEColor color = list->GetSelectionColor();
    color.a = static_cast<int>(list->GetAlphaHilite() * 255.0f);
    list->SetSelectionColor(color);
}

short* FECodeListBox::AllocateString()
{
    short* result = mppsStringData[mulCurrentString++];
    *result = 0;
    return result;
}

void FECodeListBox::DeallocateString(short* string)
{
    mppsStringData[--mulCurrentString] = string;
}

int FECodeListBox::GetRealColumn(int index) const
{
    int offset = index;
    int total = static_cast<int>(mulNumTotalColumns);
    int visible = static_cast<int>(mulNumVisibleColumns);
    if (!total) return -1;
    if (index >= total) offset = index % total;
    offset -= static_cast<int>(mulCurrentVirtualColumn);
    int result = offset;
    if (result < 0) result += total;
    if (result >= 0) result %= visible;
    else if (visible > 1) result = visible - (-result % visible);
    else result = 0;
    return result;
}

int FECodeListBox::GetRealRow(int index) const
{
    int offset = index;
    int total = static_cast<int>(mulNumTotalRows);
    int visible = static_cast<int>(mulNumVisibleRows);
    if (!total) return -1;
    if (index >= total) offset = index % total;
    offset -= static_cast<int>(mulCurrentVirtualRow);
    int result = offset;
    if (result < 0) result += total;
    if (result >= 0) result %= visible;
    else if (visible > 1) result = visible - (-result % visible);
    else result = 0;
    return result;
}

unsigned int FECodeListBox::CalculateCurrentFromTarget(unsigned int target, unsigned int total, unsigned int visible)
{
    if (target >= total) target = total != 0 ? total - 1 : 0;
    int result = static_cast<int>(target);
    if ((mulFlags & 8) != 0) {
        result -= visible / 2;
        if (result >= 0) result %= static_cast<int>(total);
        else if (static_cast<int>(total) > 1) result = total - (-result % static_cast<int>(total));
        else result = 0;
    }
    return result;
}

void FECodeListBox::SetPCellType(FEListBoxCell* cell, unsigned int type)
{
    if (cell->ulType != type) {
        if (cell->ulType == 2) {
            DeallocateString(cell->u.string.psString);
            cell->u.string.psString = 0;
        }
        cell->ulType = type;
        if (type == 2)
            cell->u.string.psString = AllocateString();
    }
}

void FECodeListBox::SetAllTypeResource(unsigned int type, unsigned int handle, unsigned int param, unsigned int index)
{
    for (unsigned int row = 0; row < mulNumVisibleRows; ++row)
        for (unsigned int column = 0; column < mulNumVisibleColumns; ++column) {
            FEListBoxCell* cell = GetRealCellData(column, row);
            SetPCellType(cell, type);
            cell->stResource.Set(handle, param, index);
        }
}

void FECodeListBox::SetAllType(unsigned int type)
{
    for (unsigned int row = 0; row < mulNumVisibleRows; ++row)
        for (unsigned int column = 0; column < mulNumVisibleColumns; ++column)
            SetPCellType(GetRealCellData(column, row), type);
}

void FECodeListBox::SetAllColor(unsigned int color)
{
    for (unsigned int row = 0; row < mulNumVisibleRows; ++row)
        for (unsigned int column = 0; column < mulNumVisibleColumns; ++column)
            GetRealCellData(column, row)->ulColor = color;
}

void FECodeListBox::SetAllScale(const FEPoint& scale)
{
    for (unsigned int row = 0; row < mulNumVisibleRows; ++row)
        for (unsigned int column = 0; column < mulNumVisibleColumns; ++column)
            GetRealCellData(column, row)->stScale = scale;
}

void FECodeListBox::SetAllJustication(unsigned int justification)
{
    for (unsigned int row = 0; row < mulNumVisibleRows; ++row)
        for (unsigned int column = 0; column < mulNumVisibleColumns; ++column)
            GetRealCellData(column, row)->ulJustification = justification;
}

void FECodeListBox::SetCellColor(unsigned int column, unsigned int row, unsigned int color, unsigned int columns, unsigned int rows)
{
    rows += row;
    columns += column;
    for (unsigned int r = row; r < rows; ++r)
        for (unsigned int c = column; c < columns; ++c)
            GetPCellData(c, r)->ulColor = color;
}

void FECodeListBox::SetCellScale(unsigned int column, unsigned int row, const FEPoint& scale, unsigned int columns, unsigned int rows)
{
    rows += row;
    columns += column;
    for (unsigned int r = row; r < rows; ++r)
        for (unsigned int c = column; c < columns; ++c)
            GetPCellData(c, r)->stScale = scale;
}

void FECodeListBox::SetCellResource(unsigned int column, unsigned int row, unsigned int handle, unsigned int param,
    unsigned int index, unsigned int columns, unsigned int rows)
{
    rows += row;
    columns += column;
    for (unsigned int r = row; r < rows; ++r)
        for (unsigned int c = column; c < columns; ++c)
            GetPCellData(c, r)->stResource.Set(handle, param, index);
}

void FECodeListBox::SetCellJustification(unsigned int column, unsigned int row, unsigned int justification,
    unsigned int columns, unsigned int rows)
{
    rows += row;
    columns += column;
    for (unsigned int r = row; r < rows; ++r)
        for (unsigned int c = column; c < columns; ++c)
            GetPCellData(c, r)->ulJustification = justification;
}

void FECodeListBox::SetCellType(unsigned int column, unsigned int row, unsigned int type, unsigned int columns, unsigned int rows)
{
    rows += row;
    columns += column;
    for (unsigned int r = row; r < rows; ++r)
        for (unsigned int c = column; c < columns; ++c)
            SetPCellType(GetPCellData(c, r), type);
}

bool FECodeListBox::IsCurrent(unsigned int column, unsigned int row) const
{
    int c = static_cast<int>(column);
    int columns = static_cast<int>(mulNumTotalColumns);
    if (c >= 0) c %= columns;
    else if (columns > 1) c = columns - (-c % columns);
    else c = 0;
    int r = static_cast<int>(row);
    int rows = static_cast<int>(mulNumTotalRows);
    if (r >= 0) r %= rows;
    else if (rows > 1) r = rows - (-r % rows);
    else r = 0;
    return static_cast<unsigned int>(c) == mulTargetColumn && static_cast<unsigned int>(r) == mulTargetRow;
}

int FECodeListBox::GetNewVirtual(int move, int current, int total, unsigned int buildFlag0, unsigned int buildFlag1)
{
    if (move == 0) return current;
    int result = current + move;
    if (result >= 0) result %= total;
    else if (total > 1) result = total - (-result % total);
    else result = 0;
    if (move > 0) mulFlags |= buildFlag0;
    else mulFlags &= ~buildFlag0;
    mulFlags |= buildFlag1;
    return result;
}

#pragma optimize("s", on)
#pragma inline_depth(1)
bool FECodeListBox::CheckMovement(int move, int current, int target, int total, int visible)
{
    if ((mulFlags & 4) != 0 && total <= visible) {
        mpobRenderer->NotificationMessage(FEHashUpper("CLB AT MIN"), this, 0xff, 0);
        mpobRenderer->NotificationMessage(FEHashUpper("CLB AT MAX"), this, 0xff, 0);
        return false;
    }
    if ((mulFlags & 2) == 0) return true;
    if ((mulFlags & 4) != 0) {
        if (current + move < 0) {
            mpobRenderer->NotificationMessage(FEHashUpper("CLB AT MIN"), this, 0xff, 0);
            return false;
        }
        if (current + move < total - visible) return true;
    } else {
        if (target + move < 0) {
            mpobRenderer->NotificationMessage(FEHashUpper("CLB AT MIN"), this, 0xff, 0);
            return false;
        }
        if (target + move < total) return true;
    }
    mpobRenderer->NotificationMessage(FEHashUpper("CLB AT MAX"), this, 0xff, 0);
    return false;
}
#pragma inline_depth()
#pragma optimize("", on)

void FECodeListBox::FillAllCells()
{
    if (!mulNumTotalColumns || !mulNumTotalRows || !mulNumVisibleRows || !mulNumVisibleColumns)
        return;
    int row = static_cast<int>(mulCurrentVirtualRow);
    int startColumn = static_cast<int>(mulCurrentVirtualColumn);
    unsigned int rows = mulNumVisibleRows;
    if (rows > mulNumTotalRows) rows = mulNumTotalRows;
    unsigned int columns = mulNumVisibleColumns;
    if (columns > mulNumTotalColumns) columns = mulNumTotalColumns;
    if (mpSetCellCallback != 0) {
        for (unsigned int r = 0; r < rows; ++r) {
            int column = startColumn;
            for (unsigned int c = 0; c < columns; ++c) {
                mpSetCellCallback(mpvCallbackData, this, column, row);
                int nextIndex = column + 1;
                int total = static_cast<int>(mulNumTotalColumns);
                if (nextIndex >= 0) column = nextIndex % total;
                else if (total > 1) column = total - (-nextIndex % total);
                else column = 0;
            }
            int nextIndex = row + 1;
            int total = static_cast<int>(mulNumTotalRows);
            if (nextIndex >= 0) row = nextIndex % total;
            else if (total > 1) row = total - (-nextIndex % total);
            else row = 0;
        }
    }
    else if (mpobRenderer != 0) {
        for (unsigned int r = 0; r < rows; ++r) {
            int column = startColumn;
            for (unsigned int c = 0; c < columns; ++c) {
                mpobRenderer->SetCellData(this, column, row);
                int nextIndex = column + 1;
                int total = static_cast<int>(mulNumTotalColumns);
                if (nextIndex >= 0) column = nextIndex % total;
                else if (total > 1) column = total - (-nextIndex % total);
                else column = 0;
            }
            int nextIndex = row + 1;
            int total = static_cast<int>(mulNumTotalRows);
            if (nextIndex >= 0) row = nextIndex % total;
            else if (total > 1) row = total - (-nextIndex % total);
            else row = 0;
        }
    }
}

// PC 005B98F0 | PS2 Initialize__13FECodeListBoxUiUi
void FECodeListBox::Initialize(unsigned int columns, unsigned int rows)
{
    FEListBoxCell* oldCells = mpstCells;
    unsigned int oldColumns = mulNumVisibleColumns;
    unsigned int oldRows = mulNumVisibleRows;
    mulNumVisibleColumns = columns;
    mulNumVisibleRows = rows;
    mpstCells = new FEListBoxCell[columns * rows];
    FEListBox::InitializeCell(mpstCells, mulNumVisibleColumns * mulNumVisibleRows);
    SetTotalNumColumns(mulNumVisibleColumns);
    SetTotalNumRows(mulNumVisibleRows);
    if (mulFlags & 1)
    {
        unsigned int copiedColumns = oldColumns > mulNumVisibleColumns ? mulNumVisibleColumns : oldColumns;
        unsigned int copiedRows = oldRows > mulNumVisibleRows ? mulNumVisibleRows : oldRows;
        if (oldCells)
        {
            for (unsigned int row = 0; row < copiedRows; ++row)
            {
                std::memcpy(mpstCells + row * mulNumVisibleColumns, oldCells + row * oldColumns,
                            mulNumVisibleColumns * sizeof(FEListBoxCell));
                for (unsigned int column = copiedColumns; column < oldColumns; ++column)
                {
                    FEListBoxCell* cell = &oldCells[row * oldColumns + column];
                    if (cell->ulType == 2)
                        DeallocateString(cell->u.string.psString);
                }
            }
            for (unsigned int row = copiedRows; row < oldRows; ++row)
                for (unsigned int column = 0; column < oldColumns; ++column)
                {
                    FEListBoxCell* cell = &oldCells[row * oldColumns + column];
                    if (cell->ulType == 2)
                        DeallocateString(cell->u.string.psString);
                }
            delete[] oldCells;
        }
    }
    mulFlags |= 1;
}

// PC 005B42D0 | PS2 AllocateStrings__13FECodeListBoxUiUi
void FECodeListBox::AllocateStrings(unsigned int count, unsigned int length)
{
    short* oldStrings = mpsStrings;
    short** oldPointers = mppsStringData;
    mulNumStrings = 0;
    mulCurrentString = 0;
    mulStringSize = 0;
    mpsStrings = 0;
    mppsStringData = 0;
    if (count != 0 && length != 0)
    {
        mpsStrings = new short[count * length];
        mppsStringData = new short*[count];
        std::memset(mpsStrings, 0, count * length * sizeof(short));
        for (unsigned int index = 0; index < count; ++index)
            mppsStringData[index] = mpsStrings + index * length;
        mulNumStrings = count;
        mulStringSize = length;
        if (oldStrings && oldPointers)
            for (unsigned int row = 0; row < mulNumVisibleRows; ++row)
                for (unsigned int column = 0; column < mulNumVisibleColumns; ++column)
                {
                    FEListBoxCell* cell = GetRealCellData(column, row);
                    if (cell->ulType == 2)
                    {
                        short* oldString = cell->u.string.psString;
                        cell->u.string.psString = AllocateString();
                        CopyString(cell->u.string.psString, oldString, length);
                    }
                }
    }
    if (oldStrings)
        delete[] oldStrings;
    if (oldPointers)
        delete[] oldPointers;
}

// PC 005BDB00 | PS2 CopyProperties__13FECodeListBoxRC13FECodeListBox
void FECodeListBox::CopyProperties(const FECodeListBox& object)
{
    mulFlags |= object.mulFlags & 0x0E;
    mstViewDimensions = object.mstViewDimensions;
    mulNumTotalColumns = object.mulNumTotalColumns;
    mulNumTotalRows = object.mulNumTotalRows;
    Initialize(object.mulNumVisibleColumns, object.mulNumVisibleRows);
    if (mpsStrings)
    {
        delete[] mpsStrings;
        mpsStrings = 0;
    }
    if (mppsStringData)
    {
        delete[] mppsStringData;
        mppsStringData = 0;
    }
    mulNumStrings = 0;
    mulCurrentString = 0;
    mulStringSize = 0;
    AllocateStrings(object.mulNumStrings, object.mulStringSize);
    unsigned int count = mulNumVisibleColumns * mulNumVisibleRows;
    for (unsigned int index = 0; index < count; ++index)
    {
        mpstCells[index].ulColor = object.mpstCells[index].ulColor;
        mpstCells[index].ulType = object.mpstCells[index].ulType;
        mpstCells[index].stScale = object.mpstCells[index].stScale;
        mpstCells[index].stResource.Handle = object.mpstCells[index].stResource.Handle;
        mpstCells[index].stResource.ResourceIndex = object.mpstCells[index].stResource.ResourceIndex;
        mpstCells[index].stResource.UserParam = object.mpstCells[index].stResource.UserParam;
        mpstCells[index].ulJustification = object.mpstCells[index].ulJustification;
        if (mpstCells[index].ulType == 2)
        {
            const short* string = object.mpstCells[index].u.string.psString;
            if (!string)
                return;
            mpstCells[index].u.string.psString = AllocateString();
            CopyString(mpstCells[index].u.string.psString, string);
        }
        if (mpstCells[index].ulType == 1)
            mpstCells[index].SetUV() = object.mpstCells[index].GetUV();
    }
}

// PC 005C3F90 | PS2 __13FECodeListBoxRC13FECodeListBoxb
FECodeListBox::FECodeListBox(const FECodeListBox& object, bool reference)
: FEObject(object, reference), mpobRenderer(object.mpobRenderer),
      mulNumVisibleColumns(0), mulNumVisibleRows(0), mulFlags(0),
      mulNumTotalColumns(object.mulNumTotalColumns), mulNumTotalRows(object.mulNumTotalRows),
      mulCurrentVirtualColumn(0), mulCurrentVirtualRow(0), mulTargetColumn(0), mulTargetRow(0),
      mstViewDimensions(object.mstViewDimensions), mpstCells(0), mulNumStrings(0),
      mulStringSize(0), mulCurrentString(0), mppsStringData(0), mpsStrings(0),
      mfCurrentAlpha(1.0f), mfAlphaDelta(-1.0f / 720.0f), mstSelectionColor(0xFFFFFFFF),
      mpSelectionCallback(object.mpSelectionCallback), mpSetCellCallback(object.mpSetCellCallback),
      mpvCallbackData(object.mpvCallbackData)
{
    CopyProperties(object);
}

// PC 005C40B0 | PS2 Clone__13FECodeListBoxb
FEObject* FECodeListBox::Clone(bool reference)
{
    return new FECodeListBox(*this, reference);
}

void FECodeListBox::ScrollSelection(int lColumnNum, int lRowNum)
{
    ScrollSelection(lColumnNum, mulCurrentVirtualColumn, mulTargetColumn,
                    mulNumTotalColumns, mulNumVisibleColumns, true);
    ScrollSelection(lRowNum, mulCurrentVirtualRow, mulTargetRow,
                    mulNumTotalRows, mulNumVisibleRows, false);
}

namespace {
unsigned int WrapCodeListSelection(int value,int total) {
    if (value>=0) return static_cast<unsigned int>(value%total);
    if (total<=1) return 0;
    return static_cast<unsigned int>(total-(-value%total));
}
}
#pragma inline_depth(1)
bool FECodeListBox::MakeMove(int move,unsigned int& current,unsigned int& target,unsigned int total,unsigned int visible) {
    if (mulFlags & 8) {
        current=WrapCodeListSelection(static_cast<int>(current+move),static_cast<int>(total));
        target=WrapCodeListSelection(static_cast<int>(target+move),static_cast<int>(total));
        return true;
    }
    if ((mulFlags & 6)==6) {
        current=WrapCodeListSelection(static_cast<int>(current+move),static_cast<int>(total));
        target=current;
        return true;
    }
    const unsigned int oldTarget=target;
    target=WrapCodeListSelection(static_cast<int>(target+move),static_cast<int>(total));
    if (move<0) {
        if (current!=oldTarget) return false;
        current=target;
        return true;
    }
    if (current==oldTarget) return false;
    const unsigned int distance=target<=current ? target-current+total : target-current;
    if (distance<visible) return false;
    current=WrapCodeListSelection(static_cast<int>(current+move),static_cast<int>(total));
    return true;
}
#pragma inline_depth()
bool FECodeListBox::ScrollSelection(int move,unsigned int& current,unsigned int& target,unsigned int total,unsigned int visible,bool horizontal) {
    if (!move) return false;
    if (!CheckMovement(move,static_cast<int>(current),static_cast<int>(target),static_cast<int>(total),static_cast<int>(visible))) return false;
    if (!MakeMove(move,current,target,total,visible)) return false;
    if (!total) return true;
    if (horizontal) {
        if (move>0) {
            const unsigned int last=mulNumVisibleColumns-1;
            const unsigned int column=WrapCodeListSelection(static_cast<int>(mulCurrentVirtualColumn+mulNumVisibleColumns-1),static_cast<int>(mulNumTotalColumns));
            if (!mpSetCellCallback && !mpobRenderer) return true;
            for (unsigned int row=0;row<mulNumVisibleRows;++row) {
                short* string=GetRealCellData(0,row)->u.string.psString;
                for (unsigned int col=0;col<last;++col) *GetRealCellData(col,row)=*GetRealCellData(col+1,row);
                GetRealCellData(last,row)->u.string.psString=string;
                const unsigned int virtualRow=WrapCodeListSelection(static_cast<int>(mulCurrentVirtualRow+row),static_cast<int>(mulNumTotalRows));
                if (mpSetCellCallback) mpSetCellCallback(mpvCallbackData,this,column,virtualRow);
                else mpobRenderer->SetCellData(this,column,virtualRow);
            }
        } else {
            if (!mpSetCellCallback && !mpobRenderer) return true;
            for (unsigned int row=0;row<mulNumVisibleRows;++row) {
                const unsigned int last=mulNumVisibleColumns-1;
                short* string=GetRealCellData(last,row)->u.string.psString;
                for (unsigned int col=last;col;--col) *GetRealCellData(col,row)=*GetRealCellData(col-1,row);
                GetRealCellData(0,row)->u.string.psString=string;
                const unsigned int virtualRow=WrapCodeListSelection(static_cast<int>(mulCurrentVirtualRow+row),static_cast<int>(mulNumTotalRows));
                if (mpSetCellCallback) mpSetCellCallback(mpvCallbackData,this,mulCurrentVirtualColumn,virtualRow);
                else mpobRenderer->SetCellData(this,mulCurrentVirtualColumn,virtualRow);
            }
        }
    } else if (move>0) {
        const unsigned int last=mulNumVisibleRows-1;
        WrapCodeListSelection(static_cast<int>(mulCurrentVirtualRow+mulNumVisibleRows-1),static_cast<int>(mulNumTotalRows));
        if (!mpSetCellCallback && !mpobRenderer) return true;
        for (unsigned int col=0;col<mulNumVisibleColumns;++col) {
            short* string=GetRealCellData(col,0)->u.string.psString;
            for (unsigned int row=0;row<last;++row) *GetRealCellData(col,row)=*GetRealCellData(col,row+1);
            GetRealCellData(col,last)->u.string.psString=string;
            const unsigned int virtualColumn=WrapCodeListSelection(static_cast<int>(mulCurrentVirtualColumn+col),static_cast<int>(mulNumTotalColumns));
            if (mpSetCellCallback) mpSetCellCallback(mpvCallbackData,this,virtualColumn,static_cast<unsigned int>(move));
            else mpobRenderer->SetCellData(this,virtualColumn,static_cast<unsigned int>(move));
        }
    } else {
        if (!mpSetCellCallback && !mpobRenderer) return true;
        for (unsigned int col=0;col<mulNumVisibleColumns;++col) {
            const unsigned int last=mulNumVisibleRows-1;
            short* string=GetRealCellData(col,last)->u.string.psString;
            for (unsigned int row=last;row;--row) *GetRealCellData(col,row)=*GetRealCellData(col,row-1);
            GetRealCellData(col,0)->u.string.psString=string;
            const unsigned int virtualRow=WrapCodeListSelection(static_cast<int>(mulCurrentVirtualRow),static_cast<int>(mulNumTotalRows));
            if (mpSetCellCallback) mpSetCellCallback(mpvCallbackData,this,mulCurrentVirtualColumn,virtualRow);
            else mpobRenderer->SetCellData(this,mulCurrentVirtualColumn,virtualRow);
        }
    }
    return true;
}
