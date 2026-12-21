#include "bMath.hpp"
#include <cmath>

// PC 0x0045EFA0; bMatrixToQuaternion__FR11bQuaternionRC8bMatrix4
void bMatrixToQuaternion(bQuaternion& quat, const bMatrix4& m)
{
    const float tr = m.v1.y + m.v0.x + m.v2.z;
    if (tr > 0.0f) {
        float t = std::sqrt(tr + 1.0f);
        quat.w = 0.5f * t;
        t = 0.5f / t;
        quat.x = (m.v1.z - m.v2.y) * t;
        quat.y = (m.v2.x - m.v0.z) * t;
        quat.z = (m.v0.y - m.v1.x) * t;
        return;
    }
    int i = 0;
    if (m[1][1] > m[0][0]) i = 1;
    if (m[2][2] > m[i][i]) i = 2;
    const int j = (i + 1) % 3;
    const int k = (j + 1) % 3;
    float t = std::sqrt(m[i][i] - m[j][j] - m[k][k] + 1.0f);
    float q[4];
    q[i] = 0.5f * t;
    if (t != 0.0f) t = 0.5f / t;
    q[3] = (m[j][k] - m[k][j]) * t;
    q[j] = (m[j][i] + m[i][j]) * t;
    q[k] = (m[k][i] + m[i][k]) * t;
    quat.x = q[0];
    quat.y = q[1];
    quat.z = q[2];
    quat.w = q[3];
}

// PC 0x0045F0E0; bConjugate__FP11bQuaternionPC11bQuaternion
bQuaternion* bConjugate(bQuaternion* qdest, const bQuaternion* q)
{
    const float y = q->y, z = q->z, w = q->w;
    qdest->x = -q->x;
    qdest->y = -y;
    qdest->z = -z;
    qdest->w = w;
    return qdest;
}

// PC 0x0045F110; bLength__FPC11bQuaternion
float bLength(const bQuaternion* q)
{
    const float w = q->w, z = q->z, y = q->y, x = q->x;
    return std::sqrt(x * x + y * y + z * z + w * w);
}


bQuaternion* PcMultiplyQuaternions(bQuaternion* destination,const bQuaternion* first,const bQuaternion* second)
{
    const float firstW=first->w,secondW=second->w;
    const float w=static_cast<float>(secondW)*firstW-
        ((static_cast<float>(first->z)*second->z+static_cast<float>(second->y)*first->y)+static_cast<float>(first->x)*second->x);
    const float crossX=static_cast<float>(first->y)*second->z-static_cast<float>(first->z)*second->y;
    const float crossY=static_cast<float>(first->z)*second->x-static_cast<float>(first->x)*second->z;
    const float crossZ=static_cast<float>(static_cast<float>(second->y)*first->x-static_cast<float>(first->y)*second->x);
    const float scaledX=static_cast<float>(static_cast<float>(firstW)*second->x+crossX);
    const float scaledY=static_cast<float>(firstW)*second->y+crossY;
    const float scaledZ=static_cast<float>(static_cast<float>(firstW)*second->z+crossZ);
    const float y=static_cast<float>(secondW)*first->y+scaledY;
    const float z=static_cast<float>(secondW)*first->z+scaledZ;
    const float x=static_cast<float>(secondW)*first->x+scaledX;
    destination->x=static_cast<float>(x);destination->y=static_cast<float>(y);
    destination->z=static_cast<float>(z);destination->w=static_cast<float>(w);
    return destination;
}


void bQuaternion::GetMatrix(bMatrix4* destination) const
{
    const float twiceX=(x)+x,twiceY=(y)+y;
    const float twiceZ=z+z;
    const float xx=static_cast<float>(twiceX*x),xy=static_cast<float>(twiceY*x),xz=static_cast<float>((twiceZ)*x);
    const float yy=static_cast<float>(twiceY*y),yz=static_cast<float>((twiceZ)*y),zz=static_cast<float>((twiceZ)*z);
    const float xw=static_cast<float>(twiceX*w);
    const float yw=twiceY*w,zw=(twiceZ)*w;
    bVector4& translation = destination->v3;
    translation.x=0.0f;translation.y=0.0f;translation.z=0.0f;
    destination->v0.w=0.0f;destination->v1.w=0.0f;destination->v2.w=0.0f;translation.w=1.0f;
    destination->v0.x=static_cast<float>((1.0f-yy)-zz);
    destination->v1.x=static_cast<float>((xy)-zw);
    destination->v2.x=static_cast<float>(yw+xz);
    destination->v0.y=static_cast<float>(zw+xy);
    const float diagonal=1.0f-xx;
    destination->v1.y=static_cast<float>(diagonal-zz);
    destination->v2.y=static_cast<float>((yz)-xw);
    destination->v0.z=static_cast<float>((xz)-yw);
    destination->v1.z=static_cast<float>((xw)+yz);
    destination->v2.z=static_cast<float>(diagonal-yy);
}

// PC00463A20..00463B83; original name/owner and parameter/local spellings

bQuaternion& bQuaternion::Slerp(bQuaternion& r, const bQuaternion& target, float t) const
{
    const float dotExtended = (((target.z) * z +
        (target.y) * y) + (target.x) * x) +
        (w) * target.w;
    const float dot = static_cast<float>(dotExtended);
    const float absoluteDot = static_cast<float>(std::fabs(dotExtended));
    float scale1;
    float scale2;
    if (1.0f - absoluteDot > 0.0500000007450580596923828125f)
    {
        const unsigned short theta = static_cast<unsigned short>(0x4000u - bASin(absoluteDot));
        const float sin_theta = bSin(theta);
        const float inverseSin = static_cast<float>(1.0f / sin_theta);
        const float thetaFloat = static_cast<float>(theta);
        const unsigned short firstAngle = static_cast<unsigned short>(static_cast<long long>((1.0f - t) * thetaFloat));
        scale1 = static_cast<float>((bSin(firstAngle)) * inverseSin);
        const unsigned short secondAngle = static_cast<unsigned short>(static_cast<long long>((thetaFloat) * t));
        scale2 = (bSin(secondAngle)) * inverseSin;
    }
    else
    {
        scale1 = static_cast<float>(1.0f - t);
        scale2 = t;
    }
    if (dot < 0.0f)
        scale1 = -scale1;
    const float firstX = (scale1) * x;
    const float firstY = (scale1) * y;
    const float firstZ = static_cast<float>((scale1) * z);
    const float firstW = static_cast<float>((scale1) * w);
    bQuaternion qtemp;
    qtemp.x = static_cast<float>(scale2 * target.x + firstX);
    qtemp.y = static_cast<float>(scale2 * target.y + firstY);
    qtemp.z = static_cast<float>(scale2 * target.z + firstZ);
    qtemp.w = static_cast<float>(scale2 * target.w + firstW);
    r = qtemp;
    return r;
}
