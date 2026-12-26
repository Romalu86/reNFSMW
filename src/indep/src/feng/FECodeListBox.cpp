#include "../Identifiers/InterfaceValues.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "../Identifiers/MenuFlags.hpp"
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
      mfAlphaDelta(-1.0f / 720.0f), mstSelectionColor(FE_COLOR_OPAQUE_WHITE),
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

void FECodeListBox::SetTotalNumColumns(unsigned int ulNumTotalColumns)
{
    mulNumTotalColumns = ulNumTotalColumns;
    mulCurrentVirtualColumn = CalculateCurrentFromTarget(mulTargetColumn, ulNumTotalColumns, mulNumVisibleColumns);
}

void FECodeListBox::SetTotalNumRows(unsigned int ulNumTotalRows)
{
    mulNumTotalRows = ulNumTotalRows;
    mulCurrentVirtualRow = CalculateCurrentFromTarget(mulTargetRow, ulNumTotalRows, mulNumVisibleRows);
}

void FECodeListBox::SetCurrent(unsigned int ulCurrentColumn, unsigned int ulCurrentRow)
{
    mulTargetColumn = ulCurrentColumn;
    mulTargetRow = ulCurrentRow;
    mulCurrentVirtualColumn = CalculateCurrentFromTarget(ulCurrentColumn, mulNumTotalColumns, mulNumVisibleColumns);
    mulCurrentVirtualRow = CalculateCurrentFromTarget(ulCurrentRow, mulNumTotalRows, mulNumVisibleRows);
    FillAllCells();
}

void FECodeListBox::SetCurrentColumn(unsigned int ulVCurrentColumn)
{
    mulTargetColumn = ulVCurrentColumn;
    mulCurrentVirtualColumn = CalculateCurrentFromTarget(ulVCurrentColumn, mulNumTotalColumns, mulNumVisibleColumns);
    FillAllCells();
}

void FECodeListBox::SetCurrentRow(unsigned int ulVCurrentRow)
{
    mulTargetRow = ulVCurrentRow;
    mulCurrentVirtualRow = CalculateCurrentFromTarget(ulVCurrentRow, mulNumTotalRows, mulNumVisibleRows);
    FillAllCells();
}

void FECodeListBox::Reset()
{
    if ((mulFlags & 8) != 0)
        SetCurrent(mulNumVisibleColumns / 2, mulNumVisibleRows / 2);
    else
        SetCurrent(0, 0);
}

void FECodeListBox::Update(float fNumTicks)
{
    if (mpSelectionCallback != 0)
        mpSelectionCallback(this);
    mfCurrentAlpha += mfAlphaDelta * fNumTicks;
    if (mfCurrentAlpha < 0.0f) {
        mfCurrentAlpha = 0.0f;
        mfAlphaDelta = -mfAlphaDelta;
    } else if (mfCurrentAlpha > 1.0f) {
        mfCurrentAlpha = 1.0f;
        mfAlphaDelta = -mfAlphaDelta;
    }
}

void FECodeListBox::DefaultSelectCallback(FECodeListBox* pobListBox)
{
    FEColor color = pobListBox->GetSelectionColor();
    color.a = static_cast<int>(pobListBox->GetAlphaHilite() * 255.0f);
    pobListBox->SetSelectionColor(color);
}

short* FECodeListBox::AllocateString()
{
    short* result = mppsStringData[mulCurrentString++];
    *result = 0;
    return result;
}

void FECodeListBox::DeallocateString(short* psString)
{
    mppsStringData[--mulCurrentString] = psString;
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

unsigned int FECodeListBox::CalculateCurrentFromTarget(unsigned int ulTarget, unsigned int ulNumTotal, unsigned int ulNumVisible)
{
    if (ulTarget >= ulNumTotal) ulTarget = ulNumTotal != 0 ? ulNumTotal - 1 : 0;
    int result = static_cast<int>(ulTarget);
    if ((mulFlags & 8) != 0) {
        result -= ulNumVisible / 2;
        if (result >= 0) result %= static_cast<int>(ulNumTotal);
        else if (static_cast<int>(ulNumTotal) > 1) result = ulNumTotal - (-result % static_cast<int>(ulNumTotal));
        else result = 0;
    }
    return result;
}

void FECodeListBox::SetPCellType(FEListBoxCell* pstCell, unsigned int type)
{
    if (pstCell->ulType != type) {
        if (pstCell->ulType == 2) {
            DeallocateString(pstCell->u.string.psString);
            pstCell->u.string.psString = 0;
        }
        pstCell->ulType = type;
        if (type == 2)
            pstCell->u.string.psString = AllocateString();
    }
}

void FECodeListBox::SetAllTypeResource(unsigned int ulType, unsigned int ulResHandle, unsigned int ulResParam, unsigned int ulResIndex)
{
    for (unsigned int row = 0; row < mulNumVisibleRows; ++row)
        for (unsigned int column = 0; column < mulNumVisibleColumns; ++column) {
            FEListBoxCell* cell = GetRealCellData(column, row);
            SetPCellType(cell, ulType);
            cell->stResource.Set(ulResHandle, ulResParam, ulResIndex);
        }
}

void FECodeListBox::SetAllType(unsigned int ulType)
{
    for (unsigned int row = 0; row < mulNumVisibleRows; ++row)
        for (unsigned int column = 0; column < mulNumVisibleColumns; ++column)
            SetPCellType(GetRealCellData(column, row), ulType);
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

void FECodeListBox::SetCellColor(unsigned int ulStartColumn, unsigned int ulStartRow, unsigned int color, unsigned int ulNumColumns, unsigned int ulNumRows)
{
    ulNumRows += ulStartRow;
    ulNumColumns += ulStartColumn;
    for (unsigned int r = ulStartRow; r < ulNumRows; ++r)
        for (unsigned int c = ulStartColumn; c < ulNumColumns; ++c)
            GetPCellData(c, r)->ulColor = color;
}

void FECodeListBox::SetCellScale(unsigned int ulStartColumn, unsigned int ulStartRow, const FEPoint& scale, unsigned int ulNumColumns, unsigned int ulNumRows)
{
    ulNumRows += ulStartRow;
    ulNumColumns += ulStartColumn;
    for (unsigned int r = ulStartRow; r < ulNumRows; ++r)
        for (unsigned int c = ulStartColumn; c < ulNumColumns; ++c)
            GetPCellData(c, r)->stScale = scale;
}

void FECodeListBox::SetCellResource(unsigned int ulStartColumn, unsigned int ulStartRow, unsigned int ulResHandle, unsigned int ulResParam,
    unsigned int ulResIndex, unsigned int ulNumColumns, unsigned int ulNumRows)
{
    ulNumRows += ulStartRow;
    ulNumColumns += ulStartColumn;
    for (unsigned int r = ulStartRow; r < ulNumRows; ++r)
        for (unsigned int c = ulStartColumn; c < ulNumColumns; ++c)
            GetPCellData(c, r)->stResource.Set(ulResHandle, ulResParam, ulResIndex);
}

void FECodeListBox::SetCellJustification(unsigned int ulStartColumn, unsigned int ulStartRow, unsigned int justification,
    unsigned int ulNumColumns, unsigned int ulNumRows)
{
    ulNumRows += ulStartRow;
    ulNumColumns += ulStartColumn;
    for (unsigned int r = ulStartRow; r < ulNumRows; ++r)
        for (unsigned int c = ulStartColumn; c < ulNumColumns; ++c)
            GetPCellData(c, r)->ulJustification = justification;
}

void FECodeListBox::SetCellType(unsigned int ulStartColumn, unsigned int ulStartRow, unsigned int ulType, unsigned int ulNumColumns, unsigned int ulNumRows)
{
    ulNumRows += ulStartRow;
    ulNumColumns += ulStartColumn;
    for (unsigned int r = ulStartRow; r < ulNumRows; ++r)
        for (unsigned int c = ulStartColumn; c < ulNumColumns; ++c)
            SetPCellType(GetPCellData(c, r), ulType);
}

bool FECodeListBox::IsCurrent(unsigned int ulColumn, unsigned int ulRow) const
{
    int c = static_cast<int>(ulColumn);
    int columns = static_cast<int>(mulNumTotalColumns);
    if (c >= 0) c %= columns;
    else if (columns > 1) c = columns - (-c % columns);
    else c = 0;
    int r = static_cast<int>(ulRow);
    int rows = static_cast<int>(mulNumTotalRows);
    if (r >= 0) r %= rows;
    else if (rows > 1) r = rows - (-r % rows);
    else r = 0;
    return static_cast<unsigned int>(c) == mulTargetColumn && static_cast<unsigned int>(r) == mulTargetRow;
}

int FECodeListBox::GetNewVirtual(int lNum, int lCurrent, int lNumTotal, unsigned int ulBuildFlag0, unsigned int ulBuildFlag1)
{
    if (lNum == 0) return lCurrent;
    int result = lCurrent + lNum;
    if (result >= 0) result %= lNumTotal;
    else if (lNumTotal > 1) result = lNumTotal - (-result % lNumTotal);
    else result = 0;
    if (lNum > 0) mulFlags |= ulBuildFlag0;
    else mulFlags &= ~ulBuildFlag0;
    mulFlags |= ulBuildFlag1;
    return result;
}

#pragma optimize("s", on)
#pragma inline_depth(1)
bool FECodeListBox::CheckMovement(int lNumMove, int lCurrentVirtual, int lTarget, int lNumTotal, int lNumVis)
{
    if ((mulFlags & 4) != 0 && lNumTotal <= lNumVis) {
        mpobRenderer->NotificationMessage(FEHashUpper("CLB AT MIN"), this, FE_MSG_ALL_PLAYERS, 0);
        mpobRenderer->NotificationMessage(FEHashUpper("CLB AT MAX"), this, FE_MSG_ALL_PLAYERS, 0);
        return false;
    }
    if ((mulFlags & 2) == 0) return true;
    if ((mulFlags & 4) != 0) {
        if (lCurrentVirtual + lNumMove < 0) {
            mpobRenderer->NotificationMessage(FEHashUpper("CLB AT MIN"), this, FE_MSG_ALL_PLAYERS, 0);
            return false;
        }
        if (lCurrentVirtual + lNumMove < lNumTotal - lNumVis) return true;
    } else {
        if (lTarget + lNumMove < 0) {
            mpobRenderer->NotificationMessage(FEHashUpper("CLB AT MIN"), this, FE_MSG_ALL_PLAYERS, 0);
            return false;
        }
        if (lTarget + lNumMove < lNumTotal) return true;
    }
    mpobRenderer->NotificationMessage(FEHashUpper("CLB AT MAX"), this, FE_MSG_ALL_PLAYERS, 0);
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

void FECodeListBox::Initialize(unsigned int ulNumVisCols, unsigned int ulNumVisRows)
{
    FEListBoxCell* oldCells = mpstCells;
    unsigned int oldColumns = mulNumVisibleColumns;
    unsigned int oldRows = mulNumVisibleRows;
    mulNumVisibleColumns = ulNumVisCols;
    mulNumVisibleRows = ulNumVisRows;
    mpstCells = new FEListBoxCell[ulNumVisCols * ulNumVisRows];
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

void FECodeListBox::AllocateStrings(unsigned int ulNumStrings, unsigned int ulStringSize)
{
    short* oldStrings = mpsStrings;
    short** oldPointers = mppsStringData;
    mulNumStrings = 0;
    mulCurrentString = 0;
    mulStringSize = 0;
    mpsStrings = 0;
    mppsStringData = 0;
    if (ulNumStrings != 0 && ulStringSize != 0)
    {
        mpsStrings = new short[ulNumStrings * ulStringSize];
        mppsStringData = new short*[ulNumStrings];
        std::memset(mpsStrings, 0, ulNumStrings * ulStringSize * sizeof(short));
        for (unsigned int index = 0; index < ulNumStrings; ++index)
            mppsStringData[index] = mpsStrings + index * ulStringSize;
        mulNumStrings = ulNumStrings;
        mulStringSize = ulStringSize;
        if (oldStrings && oldPointers)
            for (unsigned int row = 0; row < mulNumVisibleRows; ++row)
                for (unsigned int column = 0; column < mulNumVisibleColumns; ++column)
                {
                    FEListBoxCell* cell = GetRealCellData(column, row);
                    if (cell->ulType == 2)
                    {
                        short* oldString = cell->u.string.psString;
                        cell->u.string.psString = AllocateString();
                        CopyString(cell->u.string.psString, oldString, ulStringSize);
                    }
                }
    }
    if (oldStrings)
        delete[] oldStrings;
    if (oldPointers)
        delete[] oldPointers;
}

void FECodeListBox::CopyProperties(const FECodeListBox& object)
{
    mulFlags |= object.mulFlags & FE_CODE_LIST_COPY_FLAGS;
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

FECodeListBox::FECodeListBox(const FECodeListBox& object, bool bReference)
: FEObject(object, bReference), mpobRenderer(object.mpobRenderer),
      mulNumVisibleColumns(0), mulNumVisibleRows(0), mulFlags(0),
      mulNumTotalColumns(object.mulNumTotalColumns), mulNumTotalRows(object.mulNumTotalRows),
      mulCurrentVirtualColumn(0), mulCurrentVirtualRow(0), mulTargetColumn(0), mulTargetRow(0),
      mstViewDimensions(object.mstViewDimensions), mpstCells(0), mulNumStrings(0),
      mulStringSize(0), mulCurrentString(0), mppsStringData(0), mpsStrings(0),
      mfCurrentAlpha(1.0f), mfAlphaDelta(-1.0f / 720.0f), mstSelectionColor(FE_COLOR_OPAQUE_WHITE),
      mpSelectionCallback(object.mpSelectionCallback), mpSetCellCallback(object.mpSetCellCallback),
      mpvCallbackData(object.mpvCallbackData)
{
    CopyProperties(object);
}

FEObject* FECodeListBox::Clone(bool bReference)
{
    return new FECodeListBox(*this, bReference);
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
bool FECodeListBox::MakeMove(int lNumMove,unsigned int& ulCurrentVirtual,unsigned int& ulTarget,unsigned int ulNumTotal,unsigned int ulNumVis) {
    if (mulFlags & 8) {
        ulCurrentVirtual=WrapCodeListSelection(static_cast<int>(ulCurrentVirtual+lNumMove),static_cast<int>(ulNumTotal));
        ulTarget=WrapCodeListSelection(static_cast<int>(ulTarget+lNumMove),static_cast<int>(ulNumTotal));
        return true;
    }
    if ((mulFlags & 6)==6) {
        ulCurrentVirtual=WrapCodeListSelection(static_cast<int>(ulCurrentVirtual+lNumMove),static_cast<int>(ulNumTotal));
        ulTarget=ulCurrentVirtual;
        return true;
    }
    const unsigned int oldTarget=ulTarget;
    ulTarget=WrapCodeListSelection(static_cast<int>(ulTarget+lNumMove),static_cast<int>(ulNumTotal));
    if (lNumMove<0) {
        if (ulCurrentVirtual!=oldTarget) return false;
        ulCurrentVirtual=ulTarget;
        return true;
    }
    if (ulCurrentVirtual==oldTarget) return false;
    const unsigned int distance=ulTarget<=ulCurrentVirtual ? ulTarget-ulCurrentVirtual+ulNumTotal : ulTarget-ulCurrentVirtual;
    if (distance<ulNumVis) return false;
    ulCurrentVirtual=WrapCodeListSelection(static_cast<int>(ulCurrentVirtual+lNumMove),static_cast<int>(ulNumTotal));
    return true;
}
#pragma inline_depth()
bool FECodeListBox::ScrollSelection(int lNumMove,unsigned int& ulCurrentVirtual,unsigned int& ulTarget,unsigned int ulNumTotal,unsigned int ulNumVis,bool bColumn) {
    if (!lNumMove) return false;
    if (!CheckMovement(lNumMove,static_cast<int>(ulCurrentVirtual),static_cast<int>(ulTarget),static_cast<int>(ulNumTotal),static_cast<int>(ulNumVis))) return false;
    if (!MakeMove(lNumMove,ulCurrentVirtual,ulTarget,ulNumTotal,ulNumVis)) return false;
    if (!ulNumTotal) return true;
    if (bColumn) {
        if (lNumMove>0) {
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
    } else if (lNumMove>0) {
        const unsigned int last=mulNumVisibleRows-1;
        WrapCodeListSelection(static_cast<int>(mulCurrentVirtualRow+mulNumVisibleRows-1),static_cast<int>(mulNumTotalRows));
        if (!mpSetCellCallback && !mpobRenderer) return true;
        for (unsigned int col=0;col<mulNumVisibleColumns;++col) {
            short* string=GetRealCellData(col,0)->u.string.psString;
            for (unsigned int row=0;row<last;++row) *GetRealCellData(col,row)=*GetRealCellData(col,row+1);
            GetRealCellData(col,last)->u.string.psString=string;
            const unsigned int virtualColumn=WrapCodeListSelection(static_cast<int>(mulCurrentVirtualColumn+col),static_cast<int>(mulNumTotalColumns));
            if (mpSetCellCallback) mpSetCellCallback(mpvCallbackData,this,virtualColumn,static_cast<unsigned int>(lNumMove));
            else mpobRenderer->SetCellData(this,virtualColumn,static_cast<unsigned int>(lNumMove));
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
