#pragma once
inline void FEngHideObject(FEObject* object)
{
    if (object)
    {
        object->Flags |= 0x02400001u;
        if (object->Type == FE_Group)
        {
            FEGroup* group = static_cast<FEGroup*>(object);
            FEObject* child = group->GetFirstChild();
            int count = static_cast<int>(group->GetNumChildren());
            for (int i = 0; i < count; ++i)
            {
                FEngSetInvisible(child);
                child = child->GetNext();
            }
        }
    }
}
