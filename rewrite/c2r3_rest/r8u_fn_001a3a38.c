/* GT PSP EBOOT 0x001a3a38 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_001a2ea4(void * p0);
extern void r8u_call_001a2ef0(void * p0, u32 p1);
extern void r8u_call_001a2f84(void * p0, u32 p1);
extern u32 r8u_call_001a2fcc(void * p0, void * p1);
extern void * r8u_call_001a317c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00272aa0(void * p0);
extern u8 r8u_data_004a0f34[];
extern u8 r8u_data_004a0fa4[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_001a3a38(R8uV001a3a38_3 * value, u32 value2)
{
    int tmp = 0;
    R8uV001a3a38_0 * tmp2 = 0;
    u32 * ptr = 0;
    R8uV001a3a38_1 * ptr2 = 0;
    u32 * ptr3 = 0;
    void * tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    R8uV001a3a38_1 * ptr4 = 0;
    u32 ptr5[3]; /* sp+0x14: one handle, then the two-handle argument array */

    tmp2 = r8u_call_001a317c(value);
    if ((tmp2 != 0) && (tmp2 = r8u_call_001a2ea4(value), tmp2 != 0)) {
        r8u_call_001a2fcc(&ptr4,value);
        if (ptr4 == 0) {
            tmp2 = (R8uV001a3a38_0 *)GT_LOAD_P(R8uV001a3a38_1, value->f_28);
        }  else {
            r8u_vcfn_001a3a38_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a3a38_2, ptr4->f_0)->f_1b8), ptr4);
            if (ptr4 == 0) {
                r8u_call_00257b7c(r8u_data_004a0fa4);
                tmp2 = GT_LOAD_P(void, r8u_scalar_00000000);
            }  else {
                tmp2 = (R8uV001a3a38_0 *)GT_LOAD_P(R8uV001a3a38_2, ptr4->f_0);
            }
            r8u_vcfn_001a3a38_2(GT_LOAD_P(void, tmp2->f_19c), ptr4);
            tmp2 = (R8uV001a3a38_0 *)GT_LOAD_P(R8uV001a3a38_1, value->f_28);
        }
        if (tmp2 != 0) {
            r8u_call_00272aa0(&ptr5[0]);
            ptr3 = &ptr5[1];
            do {
                ptr = ptr3 + 1;
                r8u_call_00272aa0(ptr3);
                ptr3 = ptr;
            }  while (&ptr5[3] != ptr);
            tmp5 = value2;
            r8u_call_00257ab8(&tmp6,&tmp5);
            if ((void *)&ptr5[1] != (void *)&tmp6) {
                r8u_call_00257ad8(&ptr5[1],tmp6);
            }
            r8u_call_002579ec(&tmp6);
            tmp3 = value;
            r8u_call_00257ab8(&tmp4,&tmp3);
            if ((void *)&ptr5[2] != (void *)&tmp4) {
                r8u_call_00257ad8(&ptr5[2],tmp4);
            }
            r8u_call_002579ec(&tmp4);
            ptr2 = GT_LOAD_P(R8uV001a3a38_1, value->f_28);
            if (ptr2 == 0) {
                r8u_call_00257b7c(r8u_data_004a0f34);
                tmp2 = GT_LOAD_P(void, r8u_scalar_00000000);
            }  else {
                tmp2 = (R8uV001a3a38_0 *)GT_LOAD_P(R8uV001a3a38_2, ptr2->f_0);
            }
            r8u_vcfn_001a3a38_3(GT_LOAD_P(void, tmp2->f_cc), ptr2, &ptr5[0], 2, &ptr5[1]);
            ptr3 = &ptr5[2];
            do {
                r8u_call_002579ec(ptr3);
                tmp = (&ptr5[1] != ptr3);
                ptr3 = (void *)(((u32 *)ptr3)+ -1);
            }  while (tmp);
            r8u_call_002579ec(&ptr5[0]);
        }
        r8u_call_001a2ef0(value,0);
        r8u_call_001a2f84(value,0);
        r8u_call_002579ec(&ptr4);
    }
    return;
}