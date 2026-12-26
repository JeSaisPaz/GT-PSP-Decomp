/* GT PSP EBOOT 0x002f7f8c - triple product of three float vectors. */
#include "r6_scene.h"

float r6_scene_triple_product(const R6SceneVec3F *a, const R6SceneVec3F *b, const R6SceneVec3F *c)
{
    float a0 = a->field_00, a1 = a->field_04, a2 = a->field_08;
    float b0 = b->field_00, b1 = b->field_04, b2 = b->field_08;
    float c0 = c->field_00, c1 = c->field_04, c2 = c->field_08;
    float x, y, z;
    float p0, p1, p2;

    x = a1 * b2;
    y = a2 * b1;
    z = x - y;
    p0 = z * c0;
    x = a2 * b0;
    y = b2 * a0;
    z = x - y;
    p1 = z * c1;
    x = b1 * a0;
    y = a1 * b0;
    z = x - y;
    p2 = z * c2;
    x = p0 + p1;
    return x + p2;
}
