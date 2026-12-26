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
    float self_rect[4] = { 0 };
    float rect[4] = { 0 };


    ptr = (void *)GT_LOAD_P(void, self->f_12c);
    if (ptr != (void *)GT_LOAD_P(void, self->f_130)) {
        tmp3 = (float)r8u_call_001a4b50(self);
        tmp4 = (float)r8u_call_001a4b68(self);
        tmp5 = (float)r8u_call_001a4b80(self);
        tmp6 = (float)r8u_call_001a4b38(self);
        ptr2 = (void *)GT_LOAD_P(void, self->f_130);
        tmp7 = tmp5 + tmp3;
        rect[0] = 0.0f;
        rect[1] = 0.0f;
        rect[2] = 0.0f;
        rect[3] = 0.0f;
        if (ptr != ptr2) {
            tmp = 0;
            self_rect[0] = tmp6;
            self_rect[1] = tmp3;
            self_rect[2] = tmp4;
            self_rect[3] = tmp5;
            do {
                if (GT_LOAD_P(R8uV001a7bb0_0, ptr->f_0) != 0) {
                    r8u_call_00165b98(GT_LOAD_P(R8uV001a7bb0_0, ptr->f_0),rect,&rect[1],&rect[2],&rect[3]);
                    if (tmp6 <= rect[0] + rect[2]) {
                        if (rect[0] <= tmp6 + tmp4) {
                            tmp2 = GT_LOAD_P(R8uV001a7bb0_0, ptr->f_0);
                            if ((tmp3 <= rect[1] + rect[3]) && (rect[1] <= tmp7)) {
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
                r8u_vcfn_001a7bb0_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a7bb0_2, self->f_0)->f_118), self, self_rect, 0);
                ptr = (void *)GT_LOAD_P(void, self->f_12c);
                ptr2 = (void *)GT_LOAD_P(void, self->f_130);
                if (ptr != ptr2) {
                    do {
                        tmp2 = GT_LOAD_P(R8uV001a7bb0_0, ptr->f_0);
                        ptr = (void *)(((s32 *)ptr)+ 1);
                        if (tmp2 != 0) {
                            if (((tmp2->f_e4) & 0x100) != 0) {
                                r8u_call_00165b98(tmp2,rect,&rect[1],&rect[2],&rect[3]);
                                r8u_vcfn_001a7bb0_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a7bb0_2, self->f_0)->f_118), self, rect, 1);
                            }
                        }
                    }  while (ptr2 != ptr);
                }
            }
        }
    }
    return;
}