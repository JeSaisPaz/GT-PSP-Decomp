/* GT PSP EBOOT 0x001a7bb0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00165b98(void * p0, void * p1, void * p2, void * p3, void * p4);
extern float r8u_call_001a4b38(void * p0);
extern float r8u_call_001a4b50(void * p0);
extern float r8u_call_001a4b68(void * p0);
extern float r8u_call_001a4b80(void * p0);

void r8u_fn_001a7bb0(R8uV001a7bb0_1 * self)
{
    int tmp = 0;
    R8uV001a7bb0_0 * tmp2 = 0;
    R8uV001a7bb0_3 * ptr = 0;
    R8uV001a7bb0_3 * ptr2 = 0;
    float tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float tmp10 = 0;
    float tmp11 = 0;
    float tmp12 = 0;
    float tmp13 = 0;
    float tmp14 = 0;
    float tmp15 = 0;

    (void)tmp9;
    (void)tmp10;
    (void)tmp11;

    ptr = (void *)GT_LOAD_P(void, self->f_12c);
    if (ptr != (void *)GT_LOAD_P(void, self->f_130)) {
        tmp3 = (float)r8u_call_001a4b50(self);
        tmp4 = (float)r8u_call_001a4b68(self);
        tmp5 = (float)r8u_call_001a4b80(self);
        tmp6 = (float)r8u_call_001a4b38(self);
        ptr2 = (void *)GT_LOAD_P(void, self->f_130);
        tmp7 = tmp5 + tmp3;
        tmp12 = 0.0f;
        tmp13 = 0.0f;
        tmp14 = 0.0f;
        tmp15 = 0.0f;
        if (ptr != ptr2) {
            tmp = 0;
            tmp8 = tmp6;
            tmp9 = tmp3;
            tmp10 = tmp4;
            tmp11 = tmp5;
            do {
                if (GT_LOAD_P(R8uV001a7bb0_0, ptr->f_0) != 0) {
                    r8u_call_00165b98(GT_LOAD_P(R8uV001a7bb0_0, ptr->f_0),&tmp12,&tmp13,&tmp14,&tmp15);
                    if (tmp6 <= tmp12 + tmp14) {
                        if (tmp12 <= tmp6 + tmp4) {
                            tmp2 = GT_LOAD_P(R8uV001a7bb0_0, ptr->f_0);
                            if ((tmp3 <= tmp13 + tmp15) && (tmp13 <= tmp7)) {
                                tmp = 1;
                                tmp2->f_e4 = tmp2->f_e4 | 0x100;
                                goto label_001a7d00;
                            }
                        }  else {
                            tmp2 = GT_LOAD_P(R8uV001a7bb0_0, ptr->f_0);
                        }
                    }  else {
                        tmp2 = GT_LOAD_P(R8uV001a7bb0_0, ptr->f_0);
                    }
                    tmp2->f_e4 =( tmp2->f_e4) & 0xfffffeff;
                }
                label_001a7d00: ptr = (void *)(((s32 *)ptr)+ 1);
            }  while (ptr2 != ptr);
            if (tmp) {
                r8u_vcfn_001a7bb0_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a7bb0_2, self->f_0)->f_118), self, &tmp8, 0);
                ptr = (void *)GT_LOAD_P(void, self->f_12c);
                ptr2 = (void *)GT_LOAD_P(void, self->f_130);
                if (ptr != ptr2) {
                    do {
                        tmp2 = GT_LOAD_P(R8uV001a7bb0_0, ptr->f_0);
                        ptr = (void *)(((s32 *)ptr)+ 1);
                        if (tmp2 != 0) {
                            if (((tmp2->f_e4) & 0x100) != 0) {
                                r8u_call_00165b98(tmp2,&tmp12,&tmp13,&tmp14,&tmp15);
                                r8u_vcfn_001a7bb0_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a7bb0_2, self->f_0)->f_118), self, &tmp12, 1);
                            }
                        }
                    }  while (ptr2 != ptr);
                }
            }
        }
    }
    return;
}