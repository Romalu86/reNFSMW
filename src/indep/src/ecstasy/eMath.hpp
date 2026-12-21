#pragma once
#include "bMath.hpp"

// Original header path: PS2 N_SOL 0x0090359C (case preserved).
extern bMatrix4 eMathIdentityMatrix;
extern bMatrix4 eMathZeroMatrix;
void eMulMatrix(bMatrix4* destination, bMatrix4* first, bMatrix4* second);
void eMulVector(bVector4* destination, const bMatrix4* matrix, const bVector4* vector);
void eMulVector(bVector3* destination, const bMatrix4* matrix, const bVector3* vector);
void eMathInit();
void eCreateAxisRotationMatrix(bMatrix4* destination, bVector3& axis, unsigned short angle);
float eSin(float angle);
void eCreateRotationZ(bMatrix4* destination, unsigned short angle);
void eRotateX(bMatrix4* destination, bMatrix4* source, unsigned short angle);
void eRotateY(bMatrix4* destination, bMatrix4* source, unsigned short angle);
void eRotateZ(bMatrix4* destination, bMatrix4* source, unsigned short angle);
void eTranslate(bMatrix4* destination, bMatrix4* source, bVector3* offset);
void eCreateTranslationMatrix(bMatrix4* destination, bVector3& offset);
bMatrix4* eInvertTransformationMatrix(bMatrix4* destination, const bMatrix4* source);
bMatrix4* eVectorStarMatrix(bMatrix4* destination, bVector3* vector, bMatrix4* source);
bMatrix4* eInvertRotationMatrix(bMatrix4* destination, bMatrix4* source);

// Original named dependency, own source eMathE.cpp; body still pending.
void eCreateLookAtMatrix(bMatrix4*,bVector3&,bVector3&,bVector3&);
