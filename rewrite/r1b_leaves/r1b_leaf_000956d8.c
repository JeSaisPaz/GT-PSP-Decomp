/* GT PSP EBOOT 0x000956d8 - vec3 cross product */
#include "r1b_leaves.h"

float r1b_vec3_cross_000956d8(R1bVec3 *out, const R1bVec3 *a, const R1bVec3 *b)
{
    u32 m1;
    u32 m2;
    float z;
    m1 = r1b_fmul(r1b_b(a->y), r1b_b(b->z));
    m2 = r1b_fmul(r1b_b(a->z), r1b_b(b->y));
    out->x = r1b_f(r1b_fsub(m1, m2));
    m1 = r1b_fmul(r1b_b(a->z), r1b_b(b->x));
    m2 = r1b_fmul(r1b_b(a->x), r1b_b(b->z));
    out->y = r1b_f(r1b_fsub(m1, m2));
    m1 = r1b_fmul(r1b_b(a->x), r1b_b(b->y));
    m2 = r1b_fmul(r1b_b(a->y), r1b_b(b->x));
    z = r1b_f(r1b_fsub(m1, m2));
    out->z = z;
    return z;
}
