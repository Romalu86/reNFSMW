#include "../Identifiers/InterfaceValues.hpp"
#include "../Identifiers/FrontEndFlags.hpp"
#include <cmath>
#include "FEListBox.h"
#include "FEWideString.h"
#include <cstring>

FEListBox::FEListBox()
    : mulFlags(4), mulNumColumns(0), mulNumRows(0), mstViewDimensions(0.0f),
      mstCurrentLocation(0.0f), mpstColumnData(0), mpstRowData(0),
      mstSelectionSpeed(1.0f), mulCurrentColumn(0), mulCurrentRow(0),
      mpstCells(0), mstTargetLocation(0.0f), mstDirection(0.0f),
      mfCurrentAlpha(1.0f), mfAlphaDelta(-1.0f / 720.0f)
{
    Type = FE_List;
}

FEListBox::~FEListBox() { Terminate(); }

void FEListBox::Terminate()
{
    if ((mulFlags & 1) == 0)
        return;
    mulFlags &= ~1U;
    CleanupColumns();
    CleanupRows();
    CleanupCells();
}

void FEListBox::SetColumnWidth(float fWidth)
{
    FEListEntryData* column = GetPColumnData(mulCurrentColumn);
    float cumulative = fWidth + column->fCummulativeValue;
    column->fValue = fWidth;
    for (unsigned int i = mulCurrentColumn + 1; i < mulNumColumns; ++i) {
        column = GetPColumnData(i);
        column->fCummulativeValue = cumulative;
        cumulative += column->fValue;
    }
}

void FEListBox::SetRowHeight(float fHeight)
{
    FEListEntryData* row = GetPRowData(mulCurrentRow);
    float cumulative = fHeight + row->fCummulativeValue;
    row->fValue = fHeight;
    for (unsigned int i = mulCurrentRow + 1; i < mulNumRows; ++i) {
        row = GetPRowData(i);
        row->fCummulativeValue = cumulative;
        cumulative += row->fValue;
    }
}

void FEListBox::SetCellType(unsigned int type)
{
    FEListBoxCell* cell = GetPCellData(mulCurrentColumn, mulCurrentRow);
    if (cell->ulType != type) {
        if (cell->ulType == 2 && cell->u.string.psString != 0) {
            delete[] cell->u.string.psString;
            cell->u.string.psString = 0;
        }
        cell->ulType = type;
    }
}

void FEListBox::SetCellString(const short* string)
{
    FEListBoxCell* cell = GetPCellData(mulCurrentColumn, mulCurrentRow);
    if (cell->u.string.psString != 0) {
        delete[] cell->u.string.psString;
        cell->u.string.psString = 0;
    }
    if (string == 0)
        return;
    unsigned int ulNewLength=0;
    while (string[ulNewLength]) ++ulNewLength;
    ++ulNewLength;
    cell->u.string.psString = new short[ulNewLength];
    std::memcpy(cell->u.string.psString, string, ulNewLength * sizeof(short));
}

void FEListBox::IncrementCellByRow()
{
    if (++mulCurrentRow >= mulNumRows) {
        mulCurrentRow = 0;
        if (++mulCurrentColumn >= mulNumColumns)
            mulCurrentColumn = 0;
    }
}

void FEListBox::IncrementCellByColumn()
{
    if (++mulCurrentColumn >= mulNumColumns) {
        mulCurrentColumn = 0;
        if (++mulCurrentRow >= mulNumRows)
            mulCurrentRow = 0;
    }
}

void FEListBox::SetAutoWrap(bool bStopWrap)
{
    if (bStopWrap) mulFlags &= ~4U;
    else mulFlags |= 4;
}

void FEListBox::InitializeCell(FEListBoxCell* pstCells, unsigned int ulNumCells)
{
    for (unsigned int i = 0; i < ulNumCells; ++i) {
        pstCells[i].ulColor = FE_COLOR_OPAQUE_WHITE;
        pstCells[i].stScale.h = 1.0f;
        pstCells[i].stScale.v = 1.0f;
        pstCells[i].stResource.Handle = 0;
        pstCells[i].stResource.UserParam = 0;
        pstCells[i].stResource.ResourceIndex = 0;
        pstCells[i].ulType = 0;
        pstCells[i].u.rect.left = 0.0f;
        pstCells[i].u.rect.top = 0.0f;
        pstCells[i].u.rect.right = 1.0f;
        pstCells[i].u.rect.bottom = 1.0f;
        pstCells[i].ulJustification = 0;
    }
}

void FEListBox::CleanupColumns()
{
    if (mulNumColumns != 0) {
        delete[] mpstColumnData;
        mpstColumnData = 0;
        mulNumColumns = 0;
    }
}

void FEListBox::CleanupRows()
{
    if (mulNumRows != 0) {
        delete[] mpstRowData;
        mpstRowData = 0;
        mulNumRows = 0;
    }
}

void FEListBox::CleanupCells()
{
    unsigned int count = mulNumRows * mulNumColumns;
    if (count != 0) {
        for (unsigned int i = 0; i < count; ++i) {
            if (mpstCells[i].ulType == 2 && mpstCells[i].u.string.psString != 0) {
                delete[] mpstCells[i].u.string.psString;
                mpstCells[i].u.string.psString = 0;
            }
        }
        delete[] mpstCells;
        mpstCells = 0;
    }
}

void FEListBox::RecalculateCummulative()
{
    FEListEntryData* entry = mpstColumnData;
    float cumulative = 0.0f;
    for (unsigned int i = 0; i < mulNumColumns; ++entry, ++i) {
        entry->fCummulativeValue = cumulative;
        cumulative += entry->fValue;
    }
    entry = mpstRowData;
    cumulative = 0.0f;
    for (unsigned int i = 0; i < mulNumRows; ++entry, ++i) {
        entry->fCummulativeValue = cumulative;
        cumulative += entry->fValue;
    }
}

void FEListBox::CompleteScroll()
{
    mstCurrentLocation = mstTargetLocation;
    mulFlags &= ~FE_LIST_SCROLL_STATE;
    if (mulCurrentColumn == 0) {
        mulFlags &= ~8U;
        mstCurrentLocation.h = 0.0f;
    }
    if (mulCurrentRow == 0) {
        mulFlags &= ~16U;
        mstCurrentLocation.v = 0.0f;
    }
}

void FEListBox::Initialize(unsigned int ulNumColumns, unsigned int ulNumRows)
{
    if (mulFlags & 1)
    {
        SetNumColumns(ulNumColumns);
        SetNumRows(ulNumRows);
        return;
    }
    mulFlags |= 1;
    if (ulNumColumns)
    {
        mulNumColumns = ulNumColumns;
        mpstColumnData = new FEListEntryData[ulNumColumns];
        InitializeListEntry(mpstColumnData, ulNumColumns);
    }
    if (ulNumRows)
    {
        mulNumRows = ulNumRows;
        mpstRowData = new FEListEntryData[ulNumRows];
        InitializeListEntry(mpstRowData, ulNumRows);
    }
    unsigned int count = ulNumColumns * ulNumRows;
    if (count)
    {
        mpstCells = new FEListBoxCell[count];
        InitializeCell(mpstCells, count);
    }
}

void FEListBox::InitializeListEntry(FEListEntryData* pstEntries, unsigned int ulNumEntries)
{
    std::memset(pstEntries, 0, ulNumEntries * sizeof(FEListEntryData));
}

void FEListBox::SetNumColumns(unsigned int ulNumColumns)
{
    if (ulNumColumns == 0)
    {
        CleanupColumns();
        CleanupCells();
        return;
    }
    FEListEntryData* entries = new FEListEntryData[ulNumColumns];
    unsigned int copied = 0;
    if (mulNumColumns)
    {
        copied = ulNumColumns > mulNumColumns ? mulNumColumns : ulNumColumns;
        std::memcpy(entries, mpstColumnData, copied * sizeof(FEListEntryData));
        delete[] mpstColumnData;
    }
    InitializeListEntry(entries + copied, ulNumColumns - copied);
    unsigned int count = ulNumColumns * mulNumRows;
    FEListBoxCell* cells = 0;
    if (count)
    {
        cells = new FEListBoxCell[count];
        if (mpstCells)
        {
            for (unsigned int row = 0; row < mulNumRows; ++row)
            {
                std::memcpy(cells + row * ulNumColumns, mpstCells + row * mulNumColumns, copied);
                InitializeCell(cells + row * ulNumColumns + copied, ulNumColumns - copied);
            }
            delete[] mpstCells;
        }
        else
            InitializeCell(cells, count);
    }
    mulNumColumns = ulNumColumns;
    mpstCells = cells;
    mpstColumnData = entries;
}

void FEListBox::SetNumRows(unsigned int ulNumRows)
{
    if (ulNumRows == 0)
    {
        CleanupRows();
        CleanupCells();
        return;
    }
    FEListEntryData* entries = new FEListEntryData[ulNumRows];
    unsigned int copied = 0;
    if (mulNumRows)
    {
        copied = ulNumRows > mulNumRows ? mulNumRows : ulNumRows;
        std::memcpy(entries, mpstRowData, copied * sizeof(FEListEntryData));
        delete[] mpstRowData;
    }
    InitializeListEntry(entries + copied, ulNumRows - copied);
    unsigned int count = ulNumRows * mulNumColumns;
    FEListBoxCell* cells = 0;
    if (count)
    {
        cells = new FEListBoxCell[count];
        if (mpstCells)
        {
            std::memcpy(cells, mpstCells, copied * mulNumColumns);
            InitializeCell(cells + copied * mulNumColumns, (ulNumRows - copied) * mulNumColumns);
            delete[] mpstCells;
        }
        else
            InitializeCell(cells, count);
    }
    mulNumRows = ulNumRows;
    mpstRowData = entries;
    mpstCells = cells;
}

unsigned int FEListBox::GetFirstVisibleColumn() const
{
    unsigned int index = 0;
    for (; index < mulNumColumns - 1; ++index)
        if (!(GetColumnData(index + 1)->fCummulativeValue <= mstCurrentLocation.h))
            return index;
    if (!(mulFlags & 8))
        return index;
    const FEListEntryData* entry = GetColumnData(index);
    float position = entry->fCummulativeValue + entry->fValue - mstCurrentLocation.h;
    position -= GetColumnData(index)->fValue;
    unsigned int visited = 0;
    while (position > 0.0f)
    {
        if (index == 0)
            index = mulNumColumns;
        --index;
        if (++visited >= mulNumColumns)
            return 0;
        position -= GetColumnData(index)->fValue;
    }
    return index;
}

unsigned int FEListBox::GetFirstVisibleRow() const
{
    unsigned int index = 0;
    for (; index < mulNumRows - 1; ++index)
        if (!(GetRowData(index + 1)->fCummulativeValue <= mstCurrentLocation.v))
            return index;
    if (!(mulFlags & 16))
        return index;
    const FEListEntryData* entry = GetRowData(index);
    float position = entry->fCummulativeValue + entry->fValue - mstCurrentLocation.v;
    position -= GetRowData(index)->fValue;
    unsigned int visited = 0;
    while (position > 0.0f)
    {
        if (index == 0)
            index = mulNumRows;
        --index;
        if (++visited >= mulNumRows)
            return 0;
        position -= GetRowData(index)->fValue;
    }
    return index;
}

unsigned int FEListBox::GetLastVisibleColumn() const
{
    unsigned int index = GetFirstVisibleColumn();
    const FEListEntryData* entry = GetColumnData(index);
    float position = entry->fCummulativeValue + entry->fValue - mstCurrentLocation.h;
    if (!(mulFlags & 8))
    {
        for (; index < mulNumColumns && !(position >= mstViewDimensions.h); ++index)
            position += GetColumnData(index)->fValue;
        if (index >= mulNumColumns)
            return index;
    }
    else
    {
        unsigned int first = index;
        unsigned int real = index;
        while (!(position >= mstViewDimensions.h))
        {
            ++index;
            if (++real >= mulNumColumns)
                real = 0;
            position += GetColumnData(real)->fValue;
            if (real == first)
                break;
        }
    }
    return index + 1;
}

unsigned int FEListBox::GetLastVisibleRow() const
{
    unsigned int index = GetFirstVisibleRow();
    const FEListEntryData* entry = GetRowData(index);
    float position = entry->fCummulativeValue + entry->fValue - mstCurrentLocation.v;
    if (!(mulFlags & 16))
    {
        for (; index < mulNumRows && !(position >= mstViewDimensions.v); ++index)
            position += GetRowData(index)->fValue;
        if (index >= mulNumRows)
            return index;
    }
    else
    {
        unsigned int first = index;
        unsigned int real = index;
        while (!(position >= mstViewDimensions.v))
        {
            ++index;
            if (++real >= mulNumRows)
                real = 0;
            position += GetRowData(real)->fValue;
            if (real == first)
                break;
        }
    }
    return index + 1;
}

bool FEListBox::GetCellInfo(unsigned int ulColumn, unsigned int ulRow, FERect& stCellRect, FERect& stClippedCellRect, FEListBoxCell& stCellInfo, unsigned int& justification) const
{
    justification = 0;
    const FEListEntryData* entry;
    if (!(mulFlags & 8))
    {
        entry = GetColumnData(ulColumn);
        stCellRect.left = entry->fCummulativeValue - mstCurrentLocation.h;
    }
    else
    {
        unsigned int real = GetFirstVisibleColumn();
        unsigned int virtualColumn = real;
        entry = GetColumnData(real);
        stCellRect.left = entry->fCummulativeValue - mstCurrentLocation.h;
        unsigned int visited = 0;
        while (virtualColumn != ulColumn && visited < mulNumColumns)
        {
            stCellRect.left += entry->fValue;
            ++virtualColumn;
            if (++real >= mulNumColumns)
                real = 0;
            entry = GetColumnData(real);
            ++visited;
        }
    }
    stCellRect.right = stCellRect.left + entry->fValue;
    justification |= entry->ulJustification;
    if (!(mulFlags & 16))
    {
        entry = GetRowData(ulRow);
        stCellRect.top = entry->fCummulativeValue - mstCurrentLocation.v;
    }
    else
    {
        unsigned int real = GetFirstVisibleRow();
        unsigned int virtualRow = real;
        entry = GetRowData(real);
        stCellRect.top = entry->fCummulativeValue - mstCurrentLocation.v;
        unsigned int visited = 0;
        while (virtualRow != ulRow && visited < mulNumRows)
        {
            stCellRect.top += entry->fValue;
            ++virtualRow;
            if (++real >= mulNumColumns)
                real = 0;
            entry = GetRowData(real);
            ++visited;
        }
    }
    stCellRect.bottom = stCellRect.top + entry->fValue;
    justification |= entry->ulJustification;
    stClippedCellRect.left = stClippedCellRect.top = stClippedCellRect.right = stClippedCellRect.bottom = 0.0f;
    if (stCellRect.left >= mstViewDimensions.h || stCellRect.top >= mstViewDimensions.v ||
        !(stCellRect.right > 0.0f) || !(stCellRect.bottom > 0.0f))
        return false;
    stClippedCellRect.left = stCellRect.left < 0.0f ? 0.0f : stCellRect.left;
    stClippedCellRect.top = stCellRect.top < 0.0f ? 0.0f : stCellRect.top;
    stClippedCellRect.right = stCellRect.right > mstViewDimensions.h ? mstViewDimensions.h : stCellRect.right;
    stClippedCellRect.bottom = stCellRect.bottom > mstViewDimensions.v ? mstViewDimensions.v : stCellRect.bottom;
    stCellInfo = *GetCellData(ulColumn % mulNumColumns, ulRow % mulNumRows);
    return true;
}

#pragma optimize("y", off)
void FEListBox::Update(float fNumTicks)
{
    mfCurrentAlpha += mfAlphaDelta * fNumTicks;
    if (mfCurrentAlpha < 0.0f)
    {
        mfCurrentAlpha = 0.0f;
        mfAlphaDelta = -mfAlphaDelta;
    }
    else if (mfCurrentAlpha > 1.0f)
    {
        mfCurrentAlpha = 1.0f;
        mfAlphaDelta = -mfAlphaDelta;
    }
    if (mulFlags & 2)
    {
        float distance = std::fabs(mstDirection.h * mstSelectionSpeed.h + mstDirection.v * mstSelectionSpeed.v) * fNumTicks;
        mstCurrentLocation.h += mstDirection.h * distance;
        mstCurrentLocation.v += mstDirection.v * distance;
        if ((mstDirection.h * mstTargetLocation.h + mstDirection.v * mstTargetLocation.v) -
            (mstDirection.h * mstCurrentLocation.h + mstDirection.v * mstCurrentLocation.v) < 0.0f)
            CompleteScroll();
    }
}
#pragma optimize("", on)

void FEListBox::ScrollSelection(int lColumnNum, int lRowNum)
{
    if ((mulFlags & FE_LIST_SCROLL_BOTH) == FE_LIST_SCROLL_BOTH)
        return;
    if (mulFlags & FE_LIST_SCROLL_HORIZONTAL)
        lColumnNum = 0;
    if (mulFlags & FE_LIST_SCROLL_VERTICAL)
        lRowNum = 0;
    if (lColumnNum == 0 && lRowNum == 0)
        return;
    if (lColumnNum != 0 && !(mulFlags & FE_LIST_SCROLL_HORIZONTAL))
    {
        int nextIndex = static_cast<int>(mulCurrentColumn) + lColumnNum;
        if (mulFlags & 4)
        {
            if (nextIndex >= static_cast<int>(mulNumColumns))
                nextIndex = static_cast<int>(mulNumColumns) - 1;
            if (nextIndex < 0)
                nextIndex = 0;
            mulCurrentColumn = nextIndex;
            mstTargetLocation.h = GetColumnData(nextIndex)->fCummulativeValue;
        }
        else if (nextIndex < 0)
        {
            unsigned int index = mulNumColumns + nextIndex;
            mstTargetLocation.h = GetColumnData(index)->fCummulativeValue;
            mstCurrentLocation.h = mstTargetLocation.h;
            do
            {
                mstCurrentLocation.h += GetColumnData(index)->fValue;
                index = (index + 1) % mulNumColumns;
            } while (index != mulCurrentColumn);
            mulCurrentColumn = static_cast<unsigned int>(nextIndex) % mulNumColumns;
            mulFlags |= 8;
        }
        else if (nextIndex >= static_cast<int>(mulNumColumns))
        {
            mstTargetLocation.h = mstCurrentLocation.h;
            unsigned int index = mulCurrentColumn;
            do
            {
                mstTargetLocation.h += GetColumnData(index % mulNumColumns)->fValue;
                ++index;
            } while (index != static_cast<unsigned int>(nextIndex));
            mulCurrentColumn = static_cast<unsigned int>(nextIndex) % mulNumColumns;
            mulFlags |= 8;
        }
        else
        {
            mulCurrentColumn = nextIndex;
            mstTargetLocation.h = GetColumnData(nextIndex)->fCummulativeValue;
        }
        float remaining = 0.0f;
        for (unsigned int index = mulCurrentColumn; index < mulNumColumns; ++index)
            remaining += GetColumnData(index)->fValue;
        if (mulFlags & 4)
        {
            if (remaining < mstViewDimensions.h)
                mstTargetLocation.h -= mstViewDimensions.h - remaining;
        }
        else if (remaining < mstViewDimensions.h)
            mulFlags |= 8;
        mulFlags |= FE_LIST_SCROLL_HORIZONTAL;
    }
    if (lRowNum != 0 && !(mulFlags & FE_LIST_SCROLL_VERTICAL))
    {
        int nextIndex = static_cast<int>(mulCurrentRow) + lRowNum;
        if (mulFlags & 4)
        {
            if (nextIndex >= static_cast<int>(mulNumRows))
                nextIndex = static_cast<int>(mulNumRows) - 1;
            if (nextIndex < 0)
                nextIndex = 0;
            mulCurrentRow = nextIndex;
            mstTargetLocation.v = GetRowData(nextIndex)->fCummulativeValue;
        }
        else if (nextIndex < 0)
        {
            unsigned int index = mulNumRows + nextIndex;
            mstTargetLocation.v = GetRowData(index)->fCummulativeValue;
            mstCurrentLocation.v = mstTargetLocation.v;
            do
            {
                mstCurrentLocation.v += GetRowData(index)->fValue;
                index = (index + 1) % mulNumRows;
            } while (index != mulCurrentRow);
            mulCurrentRow = static_cast<unsigned int>(nextIndex) % mulNumRows;
            mulFlags |= 8;
        }
        else if (nextIndex >= static_cast<int>(mulNumRows))
        {
            mstTargetLocation.v = mstCurrentLocation.v;
            unsigned int index = mulCurrentRow;
            do
            {
                mstTargetLocation.v += GetRowData(index % mulNumRows)->fValue;
                ++index;
            } while (index != static_cast<unsigned int>(nextIndex));
            mulCurrentRow = static_cast<unsigned int>(nextIndex) % mulNumRows;
            mulFlags |= 8;
        }
        else
        {
            mulCurrentRow = nextIndex;
            mstTargetLocation.v = GetRowData(nextIndex)->fCummulativeValue;
        }
        float remaining = 0.0f;
        for (unsigned int index = mulCurrentRow; index < mulNumRows; ++index)
            remaining += GetRowData(index)->fValue;
        if (mulFlags & 4)
        {
            if (remaining < mstViewDimensions.v)
                mstTargetLocation.v -= mstViewDimensions.v - remaining;
        }
        else if (remaining < mstViewDimensions.v)
            mulFlags |= 16;
        mulFlags |= FE_LIST_SCROLL_VERTICAL;
    }
    mulFlags |= 2;
    mstDirection.h = mstTargetLocation.h - mstCurrentLocation.h;
    mstDirection.v = mstTargetLocation.v - mstCurrentLocation.v;
    float length = std::sqrt(mstDirection.h * mstDirection.h + mstDirection.v * mstDirection.v);
    if (length < 0.1f)
        CompleteScroll();
    else
    {
        float reciprocal = 1.0f / length;
        mstDirection.h *= reciprocal;
        mstDirection.v *= reciprocal;
    }
}

FEListBox::FEListBox(const FEListBox& object)
: FEObject(object, false), mulFlags(object.mulFlags & 4), mulNumColumns(0), mulNumRows(0),
      mstViewDimensions(0.0f), mstCurrentLocation(0.0f), mpstColumnData(0),
      mpstRowData(0), mstSelectionSpeed(1.0f), mulCurrentColumn(0), mulCurrentRow(0),
      mstTargetLocation(0.0f), mstDirection(0.0f), mfCurrentAlpha(1.0f), mfAlphaDelta(-1.0f / 720.0f)
{
    Initialize(object.mulNumColumns, object.mulNumRows);
    mstViewDimensions = object.mstViewDimensions;
    mstSelectionSpeed = object.mstSelectionSpeed;
    for (unsigned int row = 0; row < mulNumRows; ++row)
    {
        mpstRowData[row].fCummulativeValue = object.mpstRowData[row].fCummulativeValue;
        mpstRowData[row].fValue = object.mpstRowData[row].fValue;
        mpstRowData[row].ulJustification = object.mpstRowData[row].ulJustification;
    }
    for (unsigned int column = 0; column < mulNumColumns; ++column)
    {
        mpstColumnData[column].fCummulativeValue = object.mpstColumnData[column].fCummulativeValue;
        mpstColumnData[column].fValue = object.mpstColumnData[column].fValue;
        mpstColumnData[column].ulJustification = object.mpstColumnData[column].ulJustification;
    }
    unsigned int count = mulNumColumns * mulNumRows;
    for (unsigned int index = 0; index < count; ++index)
    {
        mpstCells[index].ulColor = object.mpstCells[index].ulColor;
        mpstCells[index].ulType = object.mpstCells[index].ulType;
        mpstCells[index].stScale = object.mpstCells[index].stScale;
        mpstCells[index].stResource.Handle = object.mpstCells[index].stResource.Handle;
        mpstCells[index].stResource.ResourceIndex = object.mpstCells[index].stResource.ResourceIndex;
        mpstCells[index].stResource.UserParam = object.mpstCells[index].stResource.UserParam;
        if (mpstCells[index].ulType == 2)
        {
            const short* string = object.mpstCells[index].u.string.psString;
            if (!string)
                return;
            unsigned int length = GetStringLength(string) + 1;
            mpstCells[index].u.string.psString = new short[length];
            std::memcpy(mpstCells[index].u.string.psString, string, length * sizeof(short));
        }
        if (mpstCells[index].ulType == 1)
            mpstCells[index].SetUV() = object.mpstCells[index].GetUV();
    }
}
