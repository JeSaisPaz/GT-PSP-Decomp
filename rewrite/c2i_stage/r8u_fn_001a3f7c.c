/* GT PSP EBOOT 0x001a3f7c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a2ea4(void * p0);
extern void r8u_call_001a2ef0(void * p0, u32 p1);
extern void r8u_call_001a2f84(void * p0, u32 p1);
extern u32 r8u_call_001a3024(void * p0, void * p1);
extern u32 r8u_call_001a317c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00272aa0(void * p0);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a0f34[];
extern u8 r8u_data_004a0fa4[];

void r8u_fn_001a3f7c(R8uV001a3f7c_3 * value, u32 value2)
{
    int tmp = 0;
    R8uV001a3f7c_0 * tmp2 = 0;
    u32 * ptr = 0;
    R8uV001a3f7c_1 * ptr2 = 0;
    u32 * ptr3 = 0;
    void * tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    R8uV001a3f7c_1 * ptr4 = 0;
    u8 ptr5[4];
    void * tmp7 = 0;
    u32 tmp8 = 0;
    s32 tmp9 = 0;

    tmp9 = r8u_call_001a317c(value);
    if (tmp9 != 0) {
        tmp9 = r8u_call_001a2ea4(value);
        if (tmp9 != 2) {
            r8u_call_001a3024(&ptr4,value);
            if (ptr4 == 0) {
                tmp2 = (R8uV001a3f7c_0 *)GT_LOAD_P(R8uV001a3f7c_1, value->f_30);
            }  else {
                r8u_vcfn_001a3f7c_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a3f7c_2, ptr4->f_0)->f_1b8), ptr4);
                if (ptr4 == 0) {
                    r8u_call_00257b7c(r8u_data_004a0fa4);
                    tmp9 = r8u_scalar_00000000;
                }  else {
                    tmp2 = (R8uV001a3f7c_0 *)GT_LOAD_P(R8uV001a3f7c_2, ptr4->f_0);
                }
                r8u_vcfn_001a3f7c_2(GT_LOAD_P(void, tmp2->f_19c), ptr4);
                tmp2 = (R8uV001a3f7c_0 *)GT_LOAD_P(R8uV001a3f7c_1, value->f_30);
            }
            if (tmp9 != 0) {
                r8u_call_00272aa0(ptr5);
                ptr3 = (u32 *)&tmp7;
                do {
                    ptr = (void *)(((u32 *)ptr3)+ 1);
                    r8u_call_00272aa0(ptr3);
                    ptr3 = ptr;
                }  while ((void *)(ptr5 + 0xc) != ptr);
                tmp5 = value2;
                r8u_call_00257ab8(&tmp6,&tmp5);
                if ((void *)&tmp7 != (void *)&tmp6) {
                    r8u_call_00257ad8(&tmp7,tmp6);
                }
                r8u_call_002579ec(&tmp6);
                tmp3 = value;
                r8u_call_00257ab8(&tmp4,&tmp3);
                if ((void *)&tmp8 != (void *)&tmp4) {
                    r8u_call_00257ad8(&tmp8,tmp4);
                }
                r8u_call_002579ec(&tmp4);
                ptr2 = GT_LOAD_P(R8uV001a3f7c_1, value->f_30);
                if (ptr2 == 0) {
                    r8u_call_00257b7c(r8u_data_004a0f34);
                    tmp9 = r8u_scalar_00000000;
                }  else {
                    tmp2 = (R8uV001a3f7c_0 *)GT_LOAD_P(R8uV001a3f7c_2, ptr2->f_0);
                }
                r8u_vcfn_001a3f7c_3(GT_LOAD_P(void, tmp2->f_cc), ptr2, ptr5, 2, &tmp7);
                ptr3 = &tmp8;
                do {
                    r8u_call_002579ec(ptr3);
                    tmp = r8u_ptr_word((void *)&tmp7 != ptr3);
                    ptr3 = (void *)(((u32 *)ptr3)+ -1);
                }  while (tmp);
                r8u_call_002579ec(ptr5);
            }
            r8u_call_001a2ef0(value,2);
            r8u_call_001a2f84(value,0);
            r8u_call_002579ec(&ptr4);
        }
    }
    return;
}