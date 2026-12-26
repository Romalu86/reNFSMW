#pragma once
#include "FEList.h"
#include "FETypeNode.h"
class FEObject;
class FEScript;
class FETypeLib
{
    FEList List;
    bool bAutoCreateHideScripts;
public:
    FETypeLib() : bAutoCreateHideScripts(false) {}
    ~FETypeLib() {}
    bool Startup();
    void Shutdown();
    void SetAutoCreateHide(bool value);
    bool GetAutoCreateHide() const;
    FETypeNode* CreateBaseObjectType(const char* name);
    FETypeNode* FindType(const char* name);
    FETypeNode* FindType(unsigned int id);
    void AddType(FETypeNode* pNode) { List.AddTail(pNode); }
    void RemoveType(FETypeNode* node);
    FETypeNode* GetFirstType() { return static_cast<FETypeNode*>(List.GetHead()); }
    FEObject* CreateFEObject(FETypeNode* feTypeNode, bool initScript);
    FEObject* CreateFEObject(unsigned int id, bool initScript);
    FEScript* CreateObjectScript(FETypeNode* pType);
    FEScript* CreateObjectScript(unsigned int id);
    FEList* GetList();
private:
    FETypeNode* CreateImageObjectType(const char* pName);
    FETypeNode* CreateMultiImageObjectType(const char* pName);
};
