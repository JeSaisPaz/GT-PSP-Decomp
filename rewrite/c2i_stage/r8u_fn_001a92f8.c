/* GT PSP EBOOT 0x001a92f8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a4ea8(void * p0);

void r8u_fn_001a92f8(R8uV001a92f8_2 * self, R8uV001a92f8_4 * other)
{
    R8uV001a92f8_0 * tmp = 0;
    R8uV001a92f8_4 * ptr = 0;
    R8uV001a92f8_1 * tmp2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    s32 tmp10 = 0;
    s32 tmp11 = 0;

    tmp10 = r8u_call_001a4ea8(self);
    if (tmp10 != 0) {
        tmp10 = r8u_ptr_word(GT_LOAD_P(void, self->f_5c) + 1);
        GT_STORE_P(self->f_5c , (void *)r8u_word_ptr(tmp10));
        if (tmp10 < 1) {
            ptr = (void *)(GT_LOAD_P(R8uV001a92f8_1, self->f_58) + tmp10 * 0x10);
            if (ptr == other) {
                tmp = (R8uV001a92f8_0 *)GT_LOAD_P(R8uV001a92f8_3, self->f_0);
            }  else {
                tmp3 = other->f_0;
                tmp5 = other->f_4;
                tmp4 = other->f_8;
                ptr->f_c = other->f_c;
                ptr->f_0 = tmp3;
                ptr->f_4 = tmp5;
                ptr->f_8 = tmp4;
                tmp = (R8uV001a92f8_0 *)GT_LOAD_P(R8uV001a92f8_3, self->f_0);
            }
            r8u_vcfn_001a92f8_1(GT_LOAD_P(void, tmp->f_13c), self);
            tmp = GT_LOAD_P(void, self->f_5c);
            tmp2 = GT_LOAD_P(R8uV001a92f8_1, self->f_58);
        }  else {
            tmp2 = GT_LOAD_P(R8uV001a92f8_1, self->f_58);
            tmp3 = other->f_0;
            ptr = (void *)((void *)(((u8 *)tmp2)+ tmp10 * 0x10));
            tmp4 = ((void *)ptr)[-4];
            tmp6 = tmp3;
            if (tmp3 <= tmp4) {
                tmp6 = tmp4;
            }
            tmp5 = other->f_4;
            tmp9 = ((void *)ptr)[-3];
            tmp7 = tmp5;
            if (tmp5 <= tmp9) {
                tmp7 = tmp9;
            }
            tmp8 = tmp4 + ((void *)ptr)[-2];
            if (tmp3 + other->f_8 <= tmp4 + ((void *)ptr)[-2]) {
                tmp8 = tmp3 + other->f_8;
            }
            tmp9 = tmp9 + ((void *)ptr)[-1];
            tmp8 = tmp8 - tmp6;
            if (tmp5 + other->f_c <= tmp9) {
                tmp9 = tmp5 + other->f_c;
            }
            tmp9 = tmp9 - tmp7;
            if ((tmp8 <= 0.0f) || (tmp9 <= 0.0f)) {
                tmp9 = 0.0f;
                tmp8 = 0.0f;
            }
            if (ptr != (void *)&tmp6) {
                ptr->f_c = tmp9;
                ptr->f_0 = tmp6;
                ptr->f_4 = tmp7;
                ptr->f_8 = tmp8;
                tmp = GT_LOAD_P(void, self->f_5c);
                tmp2 = GT_LOAD_P(R8uV001a92f8_1, self->f_58);
            }
        }
        tmp11 = tmp11 + tmp10 * 0x10;
        if ((0.0f < tmp2->f_8) && (0.0f < tmp2->f_c)) {
            r8u_vcfn_001a92f8_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a92f8_3, self->f_0)->f_144), self);
        }
    }
    return;
}