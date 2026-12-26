#include "../Identifiers/FrontEnd.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../misc/bFile.hpp"
class UnicodeFile
{
public:
    UnicodeFile(); UnicodeFile(const char* filename); ~UnicodeFile();
    bool Load(const char* filename); void Unload(); void LineWrap(int maxCharacters);
    short* First(); short* Next();
private:
    void FixEndian(); void FixEOLs(); short *data_,*next_,*end_;
};

UnicodeFile::UnicodeFile() : data_(0), next_(0), end_(0)
{
}

UnicodeFile::~UnicodeFile()
{
    Unload();
}

void UnicodeFile::Unload()
{
    if (data_)
    {
        bFree(data_);
        data_ = 0;
    }
}

short* UnicodeFile::First()
{
    if (!data_) return 0;
    next_ = data_;
    if (*data_ == static_cast<short>(FE_ENCODING_BYTE_ORDER_MARK)) ++next_;
    return next_;
}

short* UnicodeFile::Next()
{
    if (data_ && next_)
    {
        while (next_ != end_ && *next_ != 0)
            ++next_;
        while (next_ != end_ && *next_ == 0)
            ++next_;
        if (next_ == end_)
            next_ = 0;
        return next_;
    }
    return 0;
}

void UnicodeFile::FixEndian()
{
    for (short* codeUnit = data_; codeUnit != end_; ++codeUnit) bEndianSwap16(codeUnit);
}

void UnicodeFile::FixEOLs()
{
    for (short* codeUnit = data_; codeUnit != end_; ++codeUnit) if (*codeUnit == 10 || *codeUnit == 13) *codeUnit = 0;
}

void UnicodeFile::LineWrap(int maxCharacters)
{
    for (short* p = First(); p; p = Next())
    {
        int count = 0; short* lastSpace = 0;
        while (*p)
        {
            ++count;
            if (count > 1 && *p == 32 && *(p - 1) != 32) lastSpace = p;
            if (count >= maxCharacters && lastSpace)
            {
                while (*lastSpace == 32) *lastSpace++ = 0;
                count = p - lastSpace; lastSpace = 0;
            }
            ++p;
        }
    }
}

bool UnicodeFile::Load(const char* filename)
{
    int size;
    data_ = static_cast<short*>(bGetFile(filename, &size, 0));
    next_ = 0;
    if (data_)
    {
        end_ = data_ + size / 2;
        if (*data_ == static_cast<short>(FE_ENCODING_SWAPPED_BYTE_ORDER_MARK)) FixEndian();
        FixEOLs(); *(end_ - 1) = 0;
    }
    return static_cast<bool>(data_);
}
