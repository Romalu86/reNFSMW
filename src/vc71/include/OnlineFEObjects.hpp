#pragma once
#include "../../indep/src/Identifiers/FrontEndFlags.hpp"
inline void FEngHideObject(FEObject* object)
{
    if (object)
    {
        object->Flags |= FE_DIRTY_CODE_AND_HIDDEN;
        if (object->Type == FE_Group)
        {
            FEGroup* feGroup = static_cast<FEGroup*>(object);
            FEObject* child = feGroup->GetFirstChild();
            int count = static_cast<int>(feGroup->GetNumChildren());
            for (int i = 0; i < count; ++i)
            {
                FEngSetInvisible(child);
                child = child->GetNext();
            }
        }
    }
}
