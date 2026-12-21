#pragma once
#include "FETypes.h"
#include "FEMath.h"
class FEGenericVal
{
public:
    unsigned int Data[4];
private:
    operator float() const;
    operator int() const;
    operator FEVector2() const;
    operator FEVector3() const;
    operator FEQuaternion() const;
    operator FEColor() const;
public:
    operator unsigned char*() const;
    operator float*() const;
    operator int*() const;
    operator FEVector2*() const;
    operator FEVector3*() const;
    operator FEQuaternion*() const { return reinterpret_cast<FEQuaternion*>(const_cast<unsigned int*>(Data)); }
    operator FEColor*() const;
    FEGenericVal& operator=(const FEGenericVal& value)
    { Data[0]=value.Data[0]; Data[1]=value.Data[1]; Data[2]=value.Data[2]; Data[3]=value.Data[3]; return *this; }
    FEGenericVal& operator=(const int& value) { *reinterpret_cast<int*>(Data)=value; return *this; }
    FEGenericVal& operator=(const FEVector2& value) { *reinterpret_cast<FEVector2*>(Data)=value; return *this; }
    FEGenericVal& operator=(const FEVector3& value) { *reinterpret_cast<FEVector3*>(Data)=value; return *this; }
    FEGenericVal& operator=(const FEQuaternion& value) { *reinterpret_cast<FEQuaternion*>(Data)=value; return *this; }
    FEGenericVal& operator=(const FEColor& value) { Data[3]=value.a; Data[2]=value.r; Data[1]=value.g; Data[0]=value.b; return *this; }
};
