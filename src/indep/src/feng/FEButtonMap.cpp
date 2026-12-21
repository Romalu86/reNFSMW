#include "FEMath.h"
#include "FEGameInterface.h"
#include "FEObject.h"
#include "FEButtonMap.h"

void FEButtonMap::SetCount(unsigned int count)
{
    delete[] pList;
    pList = 0;
    if (count != 0)
        pList = new FEObject*[count];
    Count = count;
}

static FEVector2 DirectionVectors[8] = {
    FEVector2(0.0f, -1.0f), FEVector2(0.70711f, -0.70711f),
    FEVector2(1.0f, 0.0f), FEVector2(0.70711f, 0.70711f),
    FEVector2(0.0f, 1.0f), FEVector2(-0.70711f, 0.70711f),
    FEVector2(-1.0f, 0.0f), FEVector2(-0.70711f, -0.70711f)
};
static FEVector2 PassOffsets[5] = {
    FEVector2(0.0f, 0.0f), FEVector2(640.0f, 0.0f),
    FEVector2(-640.0f, 0.0f), FEVector2(0.0f, 480.0f), FEVector2(0.0f, -480.0f)
};
static unsigned int PassWrapMode[5] = {3, 1, 1, 2, 2};

// PC 005B3DF0 | PS2 ComputeButtonLocation__11FEButtonMapP8FEObjectP15FEGameInterfaceR9FEVector2
void FEButtonMap::ComputeButtonLocation(FEObject* object, FEGameInterface* game, FEVector2& position)
{
    if (game && object->RenderContext)
    {
        FEMatrix4 matrix;
        if (game->GetContextTransform(object->RenderContext, matrix))
        {
            FEVector3 transformed;
            FEMultMatrix(&transformed, &matrix, &object->GetObjData()->Pos);
            position.x = transformed.x;
            position.y = transformed.y;
            return;
        }
    }
    position.x = object->GetObjData()->Pos.x;
    position.y = object->GetObjData()->Pos.y;
}

// PC 005B9640 | PS2 GetButtonFrom__11FEButtonMapP8FEObjectiP15FEGameInterface16FEButtonWrapMode
FEObject* FEButtonMap::GetButtonFrom(FEObject* button, int direction, FEGameInterface* game, FEButtonWrapMode wrap)
{
    float bestScore = 1.0e30f;
    unsigned int bestIndex = 0;
    FEVector2 origin;
    FEVector2 from;
    FEVector2 to;
    ComputeButtonLocation(button, game, origin);
    for (unsigned int pass = 0; pass < 5; ++pass)
    {
        if (pass == 0 || (PassWrapMode[pass] & wrap))
        {
            from.x = origin.x + PassOffsets[pass].x;
            from.y = origin.y + PassOffsets[pass].y;
            for (unsigned int i = 0; i < Count; ++i)
            {
                if (!(pList[i]->Flags & 0x04000000) && pList[i] != button)
                {
                    ComputeButtonLocation(pList[i], game, to);
                    FEVector2 delta = to - from;
                    float distance = delta.Length();
                    if (!(distance < 0.0001f))
                    {
                        delta *= 1.0f / distance;
                        float angle = delta.Dot(DirectionVectors[direction]);
                        if (angle >= 0.0f)
                            angle *= angle;
                        float score;
                        if (angle >= 0.25f)
                            score = (1.0f - angle) * 200.0f + distance;
                        else
                            score = 1500.0f;
                        if (score < bestScore)
                        {
                            bestScore = score;
                            bestIndex = i;
                        }
                    }
                }
            }
        }
    }
    return bestScore < 1500.0f ? pList[bestIndex] : 0;
}

unsigned int FEDirection_Message[8] = {
    0x72619778u, 0x6FD81B16u, 0xB5971BF1u, 0xAB1A49C9u, 0x911C0A4Bu, 0x79891376u, 0x9120409Eu, 0x6FFB6F23u
};
