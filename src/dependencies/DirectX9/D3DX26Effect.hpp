#pragma once
#include "D3DX26Math.hpp"
#include <d3d9.h>
#include <cstring>

// This file is an ABI view of objects supplied by d3dx9_26.dll. It declares
// only observed slots; it does not reconstruct an SDK class or its full vtable.
// A view cannot be constructed, destroyed or used to allocate a COM object.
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

// Exact native SDK output extents. Only fields actually read by the game
// are given accessors. Unobserved descriptor members are not invented.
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
static_assert(sizeof(void*) == 4, "Native D3DX COM pointers are x86");
static_assert(sizeof(D3DXEFFECT_DESC) == 16, "Observed effect descriptor extent");
static_assert(sizeof(D3DXPARAMETER_DESC) == 44, "Observed parameter descriptor extent");
static_assert(sizeof(D3DXTECHNIQUE_DESC) == 12, "Observed technique descriptor extent");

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
        return (*reinterpret_cast<const Function*>(methods + 0x08))(this);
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
        return (*reinterpret_cast<const Function*>(methods + 0x08))(this);
    }
    HRESULT GetDesc(D3DXEFFECT_DESC* description)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXEFFECT_DESC*);
        return (*reinterpret_cast<const Function*>(methods + 0x0C))(this, description);
    }
    HRESULT GetParameterDesc(D3DXHANDLE handle, D3DXPARAMETER_DESC* description)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, D3DXPARAMETER_DESC*);
        return (*reinterpret_cast<const Function*>(methods + 0x10))(this, handle, description);
    }
    HRESULT GetTechniqueDesc(D3DXHANDLE handle, D3DXTECHNIQUE_DESC* description)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, D3DXTECHNIQUE_DESC*);
        return (*reinterpret_cast<const Function*>(methods + 0x14))(this, handle, description);
    }
    D3DXHANDLE GetParameter(D3DXHANDLE parent, UINT index)
    {
        typedef D3DXHANDLE (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, UINT);
        return (*reinterpret_cast<const Function*>(methods + 0x20))(this, parent, index);
    }
    // Thirteen calls in native006D4DC0: parentNULL, literal parameter name.
    D3DXHANDLE GetParameterByName(D3DXHANDLE parent, const char* name)
    {
        typedef D3DXHANDLE (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const char*);
        return (*reinterpret_cast<const Function*>(methods + 0x24))(this, parent, name);
    }
    D3DXHANDLE GetTechnique(UINT index)
    {
        typedef D3DXHANDLE (D3DX26_CALL* Function)(ID3DXEffect*, UINT);
        return (*reinterpret_cast<const Function*>(methods + 0x30))(this, index);
    }
    D3DXHANDLE GetAnnotationByName(D3DXHANDLE handle, const char* name)
    {
        typedef D3DXHANDLE (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const char*);
        return (*reinterpret_cast<const Function*>(methods + 0x4C))(this, handle, name);
    }
    HRESULT SetInt(D3DXHANDLE handle, int value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, int);
        return (*reinterpret_cast<const Function*>(methods + 0x68))(this, handle, value);
    }
    HRESULT GetInt(D3DXHANDLE handle, int* value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, int*);
        return (*reinterpret_cast<const Function*>(methods + 0x6C))(this, handle, value);
    }
    HRESULT SetIntArray(D3DXHANDLE handle, const int* value, UINT count)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const int*, UINT);
        return (*reinterpret_cast<const Function*>(methods + 0x70))(this, handle, value, count);
    }
    HRESULT SetFloat(D3DXHANDLE handle, float value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, float);
        return (*reinterpret_cast<const Function*>(methods + 0x78))(this, handle, value);
    }
    HRESULT SetVector(D3DXHANDLE handle, const D3DXVECTOR4* value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const D3DXVECTOR4*);
        return (*reinterpret_cast<const Function*>(methods + 0x88))(this, handle, value);
    }
    // Native006D3203/006D2BAD/006D4003 supplies four16-byte vectors.
    HRESULT SetVectorArray(D3DXHANDLE handle,const D3DXVECTOR4* values,UINT count)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*,D3DXHANDLE,const D3DXVECTOR4*,UINT);
        return (*reinterpret_cast<const Function*>(methods + 0x90))(this,handle,values,count);
    }
    HRESULT SetMatrix(D3DXHANDLE handle, const D3DXMATRIX* value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const D3DXMATRIX*);
        return (*reinterpret_cast<const Function*>(methods + 0x98))(this, handle, value);
    }
    // Native006C7FF2 supplies sixteen consecutive64-byte matrices.
    HRESULT SetMatrixArray(D3DXHANDLE handle, const D3DXMATRIX* values, UINT count)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, const D3DXMATRIX*, UINT);
        return (*reinterpret_cast<const Function*>(methods + 0xA0))(this, handle, values, count);
    }
    HRESULT SetTexture(D3DXHANDLE handle, IDirect3DBaseTexture9* value)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE, IDirect3DBaseTexture9*);
        return (*reinterpret_cast<const Function*>(methods + 0xD0))(this, handle, value);
    }
    HRESULT SetTechnique(D3DXHANDLE handle)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE);
        return (*reinterpret_cast<const Function*>(methods + 0xE8))(this, handle);
    }
    HRESULT ValidateTechnique(D3DXHANDLE handle)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, D3DXHANDLE);
        return (*reinterpret_cast<const Function*>(methods + 0xF0))(this, handle);
    }
    HRESULT Begin(UINT* passes, DWORD flags)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, UINT*, DWORD);
        return (*reinterpret_cast<const Function*>(methods + 0xFC))(this, passes, flags);
    }
    HRESULT BeginPass(UINT pass)
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*, UINT);
        return (*reinterpret_cast<const Function*>(methods + 0x100))(this, pass);
    }
    HRESULT CommitChanges()
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*);
        return (*reinterpret_cast<const Function*>(methods + 0x104))(this);
    }
    HRESULT EndPass()
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*);
        return (*reinterpret_cast<const Function*>(methods + 0x108))(this);
    }
    HRESULT End()
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*);
        return (*reinterpret_cast<const Function*>(methods + 0x10C))(this);
    }
    HRESULT OnLostDevice()
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*);
        return (*reinterpret_cast<const Function*>(methods + 0x114))(this);
    }
    // Native006DB2A8, after the device and dependent buffers are recreated.
    HRESULT OnResetDevice()
    {
        typedef HRESULT (D3DX26_CALL* Function)(ID3DXEffect*);
        return D3DX26Abi::Method<Function>(this, 0x118)(this);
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
