#include "bMath.hpp"
#include <math.h>

// PC-only candidate bodies; x87 code-generation equality remains unverified.

// PC 0x0045F800; bInitializeBoundingBox__FP8bVector2T0
void bInitializeBoundingBox(bVector2* minimum, bVector2* maximum)
{
    minimum->x = 3.40282346638528859811704183484516925440e+38f;
    minimum->y = 3.40282346638528859811704183484516925440e+38f;
    maximum->x = -3.40282346638528859811704183484516925440e+38f;
    maximum->y = -3.40282346638528859811704183484516925440e+38f;
}

// PC 0x0045F830; bInitializeBoundingBox__FP8bVector2T0PC8bVector2
void bInitializeBoundingBox(bVector2* bbox_min, bVector2* bbox_max, const bVector2* point)
{
    const float x = point->x;
    const float y = point->y;
    bbox_min->x = x;
    bbox_min->y = y;
    bbox_max->x = x;
    bbox_max->y = y;
}

// PC 0x0045F850; bExpandBoundingBox__FP8bVector2T0PC8bVector2
void bExpandBoundingBox(bVector2* bbox_min, bVector2* bbox_max, const bVector2* point)
{
    const float lo_x = bMath::Minimum(bbox_min->x, point->x);
    const float lo_y = bMath::Minimum(bbox_min->y, point->y);
    const float hi_x = bMath::Maximum(bbox_max->x, point->x);
    const float hi_y = bMath::Maximum(bbox_max->y, point->y);
    bbox_min->x = lo_x;
    bbox_min->y = lo_y;
    bbox_max->x = hi_x;
    bbox_max->y = hi_y;
}

// PC 0x0045F8D0; bExpandBoundingBox__FP8bVector2T0PC8bVector2f
void bExpandBoundingBox(bVector2* bbox_min, bVector2* bbox_max, const bVector2* point, float extra_width)
{
    const float new_min_x = bMath::Minimum(bbox_min->x, point->x - extra_width);
    const float new_min_y = bMath::Minimum(bbox_min->y, point->y - extra_width);
    const float new_max_x = bMath::Maximum(bbox_max->x, extra_width + point->x);
    const float new_max_y = bMath::Maximum(bbox_max->y, extra_width + point->y);
    bbox_min->x = new_min_x;
    bbox_min->y = new_min_y;
    bbox_max->x = new_max_x;
    bbox_max->y = new_max_y;
}

// PC 0x0045F960; bExpandBoundingBox__FP8bVector2T0PC8bVector2T2
void bExpandBoundingBox(bVector2* bbox_min, bVector2* bbox_max, const bVector2* bbox2_min, const bVector2* bbox2_max)
{
    const float lo_x = bMath::Minimum(bbox_min->x, bbox2_min->x);
    const float lo_y = bMath::Minimum(bbox_min->y, bbox2_min->y);
    const float hi_x = bMath::Maximum(bbox_max->x, bbox2_max->x);
    const float hi_y = bMath::Maximum(bbox_max->y, bbox2_max->y);
    bbox_min->x = lo_x;
    bbox_min->y = lo_y;
    bbox_max->x = hi_x;
    bbox_max->y = hi_y;
}

// PC 0x0045F9F0; bBoundingBoxIsInside__FPC8bVector2T0T0f
int bBoundingBoxIsInside(const bVector2* minimum, const bVector2* maximum, const bVector2* point, float tolerance)
{
    if (minimum->x - tolerance > point->x || tolerance + maximum->x < point->x) return 0;
    if (minimum->y - tolerance > point->y || tolerance + maximum->y < point->y) return 0;
    return 1;
}

// PC 0x0045FA50; bBoundingBoxIsInside__FPC8bVector2T0T0T0
int bBoundingBoxIsInside(const bVector2* bbox_min, const bVector2* bbox_max, const bVector2* bbox2_min, const bVector2* bbox2_max)
{
    return (bbox2_min->x >= bbox_min->x && bbox2_max->x <= bbox_max->x) &&
           (bbox2_min->y >= bbox_min->y && bbox2_max->y <= bbox_max->y);
}

// PC 0x0045FAA0; bBoundingBoxOverlapping__FPC8bVector2T0T0T0
int bBoundingBoxOverlapping(const bVector2* minimum, const bVector2* maximum, const bVector2* other_minimum, const bVector2* other_maximum)
{
    return (other_minimum->x < maximum->x && other_maximum->x > minimum->x) &&
           (other_minimum->y < maximum->y && other_maximum->y > minimum->y);
}

// PC 0x0045FAF0; bBoundingBoxDistOutside__FPC8bVector2T0T0
float bBoundingBoxDistOutside(const bVector2* bbox_min, const bVector2* bbox_max, const bVector2* point)
{
    const float x = point->x;
    const float y = point->y;
    float result = bbox_min->x - x;
    const float lower_y = bbox_min->y - y;
    result = result > lower_y ? result : lower_y;
    const float upper_x = x - bbox_max->x;
    result = result > upper_x ? result : upper_x;
    const float upper_y = y - bbox_max->y;
    result = result > upper_y ? result : upper_y;
    return result;
}

// PC 0x0045FB70; bInitializeBoundingBox__FP8bVector3T0
void bInitializeBoundingBox(bVector3* minimum, bVector3* maximum)
{
    minimum->x = 3.40282346638528859811704183484516925440e+38f;
    minimum->y = 3.40282346638528859811704183484516925440e+38f;
    minimum->z = 3.40282346638528859811704183484516925440e+38f;
    maximum->x = -3.40282346638528859811704183484516925440e+38f;
    maximum->y = -3.40282346638528859811704183484516925440e+38f;
    maximum->z = -3.40282346638528859811704183484516925440e+38f;
}

// PC 0x0045FBA0; bInitializeBoundingBox__FP8bVector3T0PC8bVector3
void bInitializeBoundingBox(bVector3* minimum, bVector3* maximum, const bVector3* point)
{
    const float x = point->x;
    const float y = point->y;
    const float z = point->z;
    minimum->x = x;
    minimum->y = y;
    minimum->z = z;
    maximum->x = x;
    maximum->y = y;
    maximum->z = z;
}

// PC 0x0045FBD0; bExpandBoundingBox__FP8bVector3T0PC8bVector3
void bExpandBoundingBox(bVector3* bbox_min, bVector3* bbox_max, const bVector3* point)
{
    const float x = point->x;
    const float y = point->y;
    const float z = point->z;
    if (x < bbox_min->x) bbox_min->x = x;
    if (y < bbox_min->y) bbox_min->y = y;
    if (z < bbox_min->z) bbox_min->z = z;
    if (x > bbox_max->x) bbox_max->x = x;
    if (y > bbox_max->y) bbox_max->y = y;
    if (z > bbox_max->z) bbox_max->z = z;
}

// PC 0x0045FC60; bExpandBoundingBox__FP8bVector3T0PC8bVector3f
void bExpandBoundingBox(bVector3* minimum, bVector3* maximum, const bVector3* point, float radius)
{
    const float lo_x = point->x - radius;
    const float lo_y = point->y - radius;
    const float lo_z = point->z - radius;
    const float hi_x = radius + point->x;
    const float hi_y = radius + point->y;
    const float hi_z = radius + point->z;
    if (lo_x < minimum->x) minimum->x = lo_x;
    if (lo_y < minimum->y) minimum->y = lo_y;
    if (lo_z < minimum->z) minimum->z = lo_z;
    if (hi_x > maximum->x) maximum->x = hi_x;
    if (hi_y > maximum->y) maximum->y = hi_y;
    if (hi_z > maximum->z) maximum->z = hi_z;
}

// PC 0x0045FD30; bExpandBoundingBox__FP8bVector3T0PC8bVector3T2
void bExpandBoundingBox(bVector3* minimum, bVector3* maximum, const bVector3* other_minimum, const bVector3* other_maximum)
{
    const float lo_x = other_minimum->x;
    const float lo_y = other_minimum->y;
    const float lo_z = other_minimum->z;
    const float hi_x = other_maximum->x;
    const float hi_y = other_maximum->y;
    const float hi_z = other_maximum->z;
    if (lo_x < minimum->x) minimum->x = lo_x;
    if (lo_y < minimum->y) minimum->y = lo_y;
    if (lo_z < minimum->z) minimum->z = lo_z;
    if (hi_x > maximum->x) maximum->x = hi_x;
    if (hi_y > maximum->y) maximum->y = hi_y;
    if (hi_z > maximum->z) maximum->z = hi_z;
}

// PC 0x0045FDE0; bBoundingBoxIsInside__FPC8bVector3T0T0f
int bBoundingBoxIsInside(const bVector3* minimum, const bVector3* maximum, const bVector3* point, float tolerance)
{
    if (minimum->x - tolerance > point->x || tolerance + maximum->x < point->x) return 0;
    if (minimum->y - tolerance > point->y || tolerance + maximum->y < point->y) return 0;
    if (minimum->z - tolerance > point->z || tolerance + maximum->z < point->z) return 0;
    return 1;
}

// PC 0x0045FE60; bBoundingBoxIsInside__FPC8bVector3T0T0T0
int bBoundingBoxIsInside(const bVector3* bbox_min, const bVector3* bbox_max, const bVector3* bbox2_min, const bVector3* bbox2_max)
{
    return (bbox2_min->x >= bbox_min->x && bbox2_max->x <= bbox_max->x) &&
           (bbox2_min->y >= bbox_min->y && bbox2_max->y <= bbox_max->y) &&
           (bbox2_min->z >= bbox_min->z && bbox2_max->z <= bbox_max->z);
}

// PC 0x0045FED0; bBoundingBoxOverlapping__FPC8bVector3T0T0T0
int bBoundingBoxOverlapping(const bVector3* bbox_min, const bVector3* bbox_max, const bVector3* bbox2_min, const bVector3* bbox2_max)
{
    return (bbox2_min->x < bbox_max->x && bbox2_max->x > bbox_min->x) &&
           (bbox2_min->y < bbox_max->y && bbox2_max->y > bbox_min->y) &&
           (bbox2_min->z < bbox_max->z && bbox2_max->z > bbox_min->z);
}

// PC 0x0045FF40; bBoundingBoxDistOutside__FPC8bVector3T0T0
float bBoundingBoxDistOutside(const bVector3* bbox_min, const bVector3* bbox_max, const bVector3* point)
{
    const float x = point->x;
    const float y = point->y;
    const float z = point->z;
    float result = bbox_min->x - x;
    const float lower_y = bbox_min->y - y;
    result = result > lower_y ? result : lower_y;
    const float lower_z = bbox_min->z - z;
    result = result > lower_z ? result : lower_z;
    const float upper_x = x - bbox_max->x;
    result = result > upper_x ? result : upper_x;
    const float upper_y = y - bbox_max->y;
    result = result > upper_y ? result : upper_y;
    const float upper_z = z - bbox_max->z;
    result = result > upper_z ? result : upper_z;
    return result;
}

// Reuse existing PC0045F590 provider; no second normalization body.
bVector4* bNormalize(bVector4* destination,const bVector4* source)
{
    return PcNormalizeVector4XYZ(destination,source);
}

static inline float LengthSquared2(float y, float x) { return x * x + y * y; }

// PC 0x0045F3C0; bNormalize__FP8bVector2PC8bVector2
bVector2* bNormalize(bVector2* dest, const bVector2* v)
{
    const float length = static_cast<float>(sqrt(LengthSquared2(v->y, v->x)));
    if (length != 0.0f) {
        const float y = v->y;
        const float reciprocal = 1.0f / length;
        dest->x = static_cast<float>(reciprocal * v->x);
        dest->y = static_cast<float>(reciprocal * y);
    } else {
        dest->x = 1.0f;
        dest->y = 0.0f;
    }
    return dest;
}

// PC 0x0045F420; bNormalize__FP8bVector2PC8bVector2f
bVector2* bNormalize(bVector2* destination, const bVector2* source, float scale)
{
    const float length = static_cast<float>(sqrt(LengthSquared2(source->y, source->x)) / scale);
    if (length != 0.0f) {
        const float y = source->y;
        const float reciprocal = 1.0f / length;
        destination->x = static_cast<float>(reciprocal * source->x);
        destination->y = static_cast<float>(reciprocal * y);
    } else {
        destination->x = 1.0f;
        destination->y = 0.0f;
    }
    return destination;
}

// PC 0x0045F610; bScaleAdd__FP8bVector2PC8bVector2T1f
bVector2* bScaleAdd(bVector2* destination, const bVector2* first, const bVector2* second, float scale)
{
    const float y = scale * second->y + first->y;
    const float x = scale * second->x + first->x;
    destination->x = x;
    destination->y = y;
    return destination;
}

// PC 0x0045F6D0; bEqual__FPC8bVector2T0f
int bEqual(const bVector2* v1, const bVector2* v2, float epsilon)
{
    if (fabs(v1->x - v2->x) > epsilon) return 0;
    if (fabs(v1->y - v2->y) > epsilon) return 0;
    return 1;
}

// PC 0x0045F760; bEqual__FPC8bVector4T0f
int bEqual(const bVector4* v1, const bVector4* v2, float epsilon)
{
    if (fabs(v1->x - v2->x) > epsilon) return 0;
    if (fabs(v1->y - v2->y) > epsilon) return 0;
    if (fabs(v1->z - v2->z) > epsilon) return 0;
    if (fabs(v1->w - v2->w) > epsilon) return 0;
    return 1;
}

// PC 0x00460000; bDistToLine__FPC8bVector2T0T0
float bDistToLine(const bVector2* point, const bVector2* line_p1, const bVector2* line_p2)
{
    bVector2 p(point->x - line_p1->x, point->y - line_p1->y);
    bVector2 tangent(line_p2->x - line_p1->x, line_p2->y - line_p1->y);
    const float l = static_cast<float>(sqrt(tangent.y * tangent.y + tangent.x * tangent.x));
    bNormalize(&tangent, &tangent);
    float d = p.y * tangent.y + p.x * tangent.x;
    const float distance = -tangent.x * p.y + p.x * tangent.y;
    if (d < 0.0f)
        return static_cast<float>(sqrt(distance * distance + d * d));
    if (d > l) {
        d -= l;
        return static_cast<float>(sqrt(d * d + distance * distance));
    }
    return static_cast<float>(fabs(distance));
}

// PC 0x004600E0; bGetPolyArea__FPC8bVector2i
float bGetPolyArea(const bVector2* points, int num_points)
{
    float area = 0.0f;
    for (int i = 0; i < num_points; ++i) {
        const int next = (i + 1) % num_points;
        area += points[i].x * points[next].y - points[i].y * points[next].x;
    }
    return static_cast<float>(area * 0.5f);
}

// PC 0x004601B0; bIsPointInPoly__FPC8bVector2T0i
bool bIsPointInPoly(const bVector2* point, const bVector2* points, int num_points)
{
    const float x = point->x;
    const float y = point->y;
    bool inside = false;
    int previous = num_points - 1;
    for (int current = 0; current < num_points; ++current) {
        if ((points[current].y <= y && y < points[previous].y) ||
            (points[previous].y <= y && y < points[current].y)) {
            if ((points[previous].x - points[current].x) * (y - points[current].y) /
                (points[previous].y - points[current].y) + points[current].x > x)
                inside = !inside;
        }
        previous = current;
    }
    return inside;
}

// PC 0x00460460; bIsPointInPoly__FPC8bVector2PC8bVector3i
bool bIsPointInPoly(const bVector2* point, const bVector3* points, int num_points)
{
    const float x = point->x;
    const float y = point->y;
    bool inside = false;
    int previous = num_points - 1;
    for (int current = 0; current < num_points; ++current) {
        if ((points[current].y <= y && y < points[previous].y) ||
            (points[previous].y <= y && y < points[current].y)) {
            if ((points[previous].x - points[current].x) * (y - points[current].y) /
                (points[previous].y - points[current].y) + points[current].x > x)
                inside = !inside;
        }
        previous = current;
    }
    return inside;
}
