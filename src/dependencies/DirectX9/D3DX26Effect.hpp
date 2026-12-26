#pragma once
#include "../../indep/src/Identifiers/RenderingFlags.hpp"
#include "D3DX26Math.hpp"
#include <d3d9.h>
#include <cstring>

namespace D3DX26Abi
{
    template<class Result>
    inline Result Read(const void* storage, unsigned int byteOffset)
    {
        Result result;
        std::memcpy(&result, static_cast<const unsigned char*>(storage) + byteOffset, sizeof(result));
        return result;
    }

    template<class Function>
    inline Function Method(const void* object, unsigned int byteOffset)
    {
        const void* table = Read<const void*>(object, 0);
        return Read<Function>(table, byteOffset);
    }
}

struct D3DXEFFECT_DESC
{
    __declspec(align(4)) unsigned char NativeBytes[16];
    UINT Parameters() const { return D3DX26Abi::Read<UINT>(NativeBytes, 4); }
    UINT Techniques() const { return D3DX26Abi::Read<UINT>(NativeBytes, 8); }
};
struct D3DXPARAMETER_DESC
{
    __declspec(align(4)) unsigned char NativeBytes[44];
    const char* Semantic() const { return D3DX26Abi::Read<const char*>(NativeBytes, 4); }
};
struct D3DXTECHNIQUE_DESC
{
    __declspec(align(4)) unsigned char NativeBytes[12];
    const char* Name() const { return D3DX26Abi::Read<const char*>(NativeBytes, 0); }
    UINT Passes() const { return D3DX26Abi::Read<UINT>(NativeBytes, 4); }
};

typedef const char* D3DXHANDLE;
struct D3DXMACRO;
struct ID3DXInclude;
struct ID3DXBuffer;

class ID3DXEffectPool
{
public:
    ULONG Release()
    {
        typedef ULONG (D3DX26_CALL* Function)(ID3DXEffectPool*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_RELEASE))(this);
    }
private:
    const unsigned char* methods;
    ID3DXEffectPool();
    ~ID3DXEffectPool();
};

class ID3DXEffect
{
public:
    ULONG Release()
    {
        typedef ULONG (D3DX26_CALL* Function)(ID3DXEffect*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_RELEASE))(this);
    }
    HRESULT GetDesc(D3DXEFFECT_DESC* description)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXEFFECT_DESC*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_GET_DESC))(this, description);
    }
    HRESULT GetParameterDesc(D3DXHANDLE handle, D3DXPARAMETER_DESC* description)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, D3DXPARAMETER_DESC*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_GET_PARAMETER_DESC))(this, handle, description);
    }
    HRESULT GetTechniqueDesc(D3DXHANDLE handle, D3DXTECHNIQUE_DESC* description)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, D3DXTECHNIQUE_DESC*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_GET_TECHNIQUE_DESC))(this, handle, description);
    }
    D3DXHANDLE GetParameter(D3DXHANDLE parent, UINT index)
    {
        typedef D3DXHANDLE (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, UINT);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_GET_PARAMETER))(this, parent, index);
    }

    D3DXHANDLE GetParameterByName(D3DXHANDLE parent, const char* name)
    {
        typedef D3DXHANDLE (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const char*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_GET_PARAMETER_BY_NAME))(this, parent, name);
    }
    D3DXHANDLE GetTechnique(UINT index)
    {
        typedef D3DXHANDLE (D3DX26_CALL* Function)(ID3DXEffect*, UINT);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_GET_TECHNIQUE))(this, index);
    }
    D3DXHANDLE GetAnnotationByName(D3DXHANDLE handle, const char* name)
    {
        typedef D3DXHANDLE (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const char*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_GET_ANNOTATION_BY_NAME))(this, handle, name);
    }
    HRESULT SetInt(D3DXHANDLE handle, int value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, int);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_SET_INT))(this, handle, value);
    }
    HRESULT GetInt(D3DXHANDLE handle, int* value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, int*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_GET_INT))(this, handle, value);
    }
    HRESULT SetIntArray(D3DXHANDLE handle, const int* value, UINT count)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const int*, UINT);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_SET_INT_ARRAY))(this, handle, value, count);
    }
    HRESULT SetFloat(D3DXHANDLE handle, float value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, float);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_SET_FLOAT))(this, handle, value);
    }
    HRESULT SetVector(D3DXHANDLE handle, const D3DXVECTOR4* value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const D3DXVECTOR4*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_SET_VECTOR))(this, handle, value);
    }

    HRESULT SetVectorArray(D3DXHANDLE handle,const D3DXVECTOR4* values,UINT count)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*,D3DXHANDLE,const D3DXVECTOR4*,UINT);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_SET_VECTOR_ARRAY))(this,handle,values,count);
    }
    HRESULT SetMatrix(D3DXHANDLE handle, const D3DXMATRIX* value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const D3DXMATRIX*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_SET_MATRIX))(this, handle, value);
    }

    HRESULT SetMatrixArray(D3DXHANDLE handle, const D3DXMATRIX* values, UINT count)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const D3DXMATRIX*, UINT);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_SET_MATRIX_ARRAY))(this, handle, values, count);
    }
    HRESULT SetTexture(D3DXHANDLE handle, IDirect3DBaseTexture9* value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, IDirect3DBaseTexture9*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_SET_TEXTURE))(this, handle, value);
    }
    HRESULT SetTechnique(D3DXHANDLE handle)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_SET_TECHNIQUE))(this, handle);
    }
    HRESULT ValidateTechnique(D3DXHANDLE handle)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_VALIDATE_TECHNIQUE))(this, handle);
    }
    HRESULT Begin(UINT* passes, DWORD flags)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, UINT*, DWORD);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_BEGIN))(this, passes, flags);
    }
    HRESULT BeginPass(UINT pass)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, UINT);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_BEGIN_PASS))(this, pass);
    }
    HRESULT CommitChanges()
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_COMMIT_CHANGES))(this);
    }
    HRESULT EndPass()
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_END_PASS))(this);
    }
    HRESULT End()
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_END))(this);
    }
    HRESULT OnLostDevice()
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*);
        return (*reinterpret_cast<const Function*>(methods + D3DX26_OFFSET_ON_LOST_DEVICE))(this);
    }

    HRESULT OnResetDevice()
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*);
        return D3DX26Abi::Method<Function>(this, D3DX26_OFFSET_ON_RESET_DEVICE)(this);
    }
private:
    const unsigned char* methods;
    ID3DXEffect();
    ~ID3DXEffect();
};

extern "C" {
D3DX26_IMPORT HRESULT D3DX26_CALL D3DXCreateEffectFromResourceA(IDirect3DDevice9*, HMODULE, const char*, const D3DXMACRO*, ID3DXInclude*, DWORD, ID3DXEffectPool*, ID3DXEffect**, ID3DXBuffer**);
D3DX26_IMPORT HRESULT D3DX26_CALL D3DXCreateEffectPool(ID3DXEffectPool**);
}
