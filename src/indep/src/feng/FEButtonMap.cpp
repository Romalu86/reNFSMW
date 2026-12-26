#include "../Identifiers/FrontEndFlags.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include "FEMath.h"
#include "FEGameInterface.h"
#include "FEObject.h"
#include "FEButtonMap.h"

void FEButtonMap::SetCount(unsigned int NewCount)
{
    delete[] pList;
    pList = 0;
    if (NewCount != 0)
        pList = new FEObject*[NewCount];
    Count = NewCount;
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

void FEButtonMap::ComputeButtonLocation(FEObject* pButton, FEGameInterface* pInterface, FEVector2& position)
{
    if (pInterface && pButton->RenderContext)
    {
        FEMatrix4 matrix;
        if (pInterface->GetContextTransform(pButton->RenderContext, matrix))
        {
            FEVector3 transformed;
            FEMultMatrix(&transformed, &matrix, &pButton->GetObjData()->Pos);
            position.x = transformed.x;
            position.y = transformed.y;
            return;
        }
    }
    position.x = pButton->GetObjData()->Pos.x;
    position.y = pButton->GetObjData()->Pos.y;
}

FEObject* FEButtonMap::GetButtonFrom(FEObject* pButton, int direction, FEGameInterface* pInterface, FEButtonWrapMode WrapMode)
{
    float bestScore = 1.0e30f;
    unsigned int bestIndex = 0;
    FEVector2 origin;
    FEVector2 from;
    FEVector2 to;
    ComputeButtonLocation(pButton, pInterface, origin);
    for (unsigned int pass = 0; pass < 5; ++pass)
    {
        if (pass == 0 || (PassWrapMode[pass] & WrapMode))
        {
            from.x = origin.x + PassOffsets[pass].x;
            from.y = origin.y + PassOffsets[pass].y;
            for (unsigned int i = 0; i < Count; ++i)
            {
                if (!(pList[i]->Flags & FF_IGNORE_BUTTON_INT) && pList[i] != pButton)
                {
                    ComputeButtonLocation(pList[i], pInterface, to);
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
    FE_KEY_PAD_UP, FE_MSG_PAD_UPRIGHT, FE_MSG_PAD_RIGHT, FE_MSG_PAD_DOWN_RIGHT, FE_KEY_PAD_DOWN, FE_MSG_PAD_DOWN_LEFT, FE_MSG_PAD_LEFT, FE_MSG_PAD_UP_LEFT
};
