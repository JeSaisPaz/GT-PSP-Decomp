/* GT PSP EBOOT 0x001a92f8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a4ea8(void * p0);

void r8u_fn_001a92f8(R8uV001a92f8_2 * self, R8uV001a92f8_4 * other)
{
    R8uV001a92f8_4 *dest = 0;
    R8uV001a92f8_4 *prev = 0;
    float x0;
    float x1;
    float x2;
    float x3;
    float p0;
    float p1;
    float p2;
    float p3;
    float l20;
    float l1c;
    float l18;
    float l14;
    float sum_prev_x;
    float sum_other_x;
    float sum_prev_y;
    float sum_other_y;

    if (r8u_call_001a4ea8(self) == 0) {
        return;
    }
    self->f_5c = self->f_5c + 1;
    if (self->f_5c < 1) {
        dest = GT_LOAD_P(R8uV001a92f8_4, self->f_58) + self->f_5c;
        if (dest == other) {
            r8u_vcfn_001a92f8_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a92f8_0, self->f_0)->f_13c), self);
        } else {
            x0 = other->f_0;
            x1 = other->f_4;
            x2 = other->f_8;
            x3 = other->f_c;
            dest->f_c = x3;
            dest->f_0 = x0;
            dest->f_4 = x1;
            dest->f_8 = x2;
            r8u_vcfn_001a92f8_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a92f8_0, self->f_0)->f_13c), self);
        }
    } else {
        dest = GT_LOAD_P(R8uV001a92f8_4, self->f_58) + self->f_5c;
        prev = dest - 1;
        x0 = other->f_0;
        x1 = other->f_4;
        x2 = other->f_8;
        x3 = other->f_c;
        p0 = prev->f_0;
        l20 = (p0 < x0) ? x0 : p0;
        p1 = prev->f_4;
        l1c = (p1 < x1) ? x1 : p1;
        p2 = prev->f_8;
        sum_prev_x = p0 + p2;
        sum_other_x = x0 + x2;
        l18 = (sum_prev_x < sum_other_x) ? sum_prev_x : sum_other_x;
        p3 = prev->f_c;
        sum_prev_y = p1 + p3;
        sum_other_y = x1 + x3;
        l18 = l18 - l20;
        l14 = (sum_prev_y < sum_other_y) ? sum_prev_y : sum_other_y;
        l14 = l14 - l1c;
        if ((l18 <= 0.0f) || (l14 <= 0.0f)) {
            l14 = 0.0f;
            l18 = 0.0f;
        }
        dest->f_c = l14;
        dest->f_0 = l20;
        dest->f_4 = l1c;
        dest->f_8 = l18;
    }
    dest = GT_LOAD_P(R8uV001a92f8_4, self->f_58) + self->f_5c;
    if ((0.0f < dest->f_8) && (0.0f < dest->f_c)) {
        r8u_vcfn_001a92f8_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a92f8_0, self->f_0)->f_144), self, dest); /* a1 = the rect just written */
    }
    return;
}
