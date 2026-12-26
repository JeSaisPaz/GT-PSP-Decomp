/* GT PSP EBOOT 0x001a82a8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0016018c(void * p0, u32 p1);
extern void r8u_call_001a500c(float p0, float p1, void * p2, u32 p3);
extern void r8u_call_001a5064(float p0, float p1, void * p2, void * p3);
extern u32 r8u_call_001f5b54(u32 p0, u32 p1);
extern u32 r8u_call_001f68a0(u32 p0);
extern u32 r8u_scalar_00488c10;
extern u32 r8u_scalar_00488c14;

void r8u_fn_001a82a8(float value, float value2, R8uV001a82a8_0 * third, R8uV001a82a8_2 * fourth, u32 value5, s32 value6)
{
    int tmp = 0;
    s32 tmp2 = 0;
    R8uV001a82a8_5 * ptr = 0;
    u32 tmp3 = 0;
    R8uV001a82a8_4 * ptr2 = 0;
    s32 tmp4 = 0;
    u8 * ptr3 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float ptr4[12];
    float ptr5[12];
    u8 corners[64]; /* sp+0x60: the four corner colours 0x1a5064 blends as one block */
    u32 ptr10[24];

    ptr2 = (R8uV001a82a8_4 *)ptr4;
    if ((0.0f < value) && (0.0f < value2)) {
        tmp2 = r8u_call_001f68a0(value5);
        if (tmp2 == 4) {
            tmp3 = r8u_call_001f5b54(value5,0);
            r8u_call_0016018c(corners,tmp3);
            tmp3 = r8u_call_001f5b54(value5,1);
            r8u_call_0016018c((corners + 0x10),tmp3);
            tmp3 = r8u_call_001f5b54(value5,2);
            r8u_call_0016018c((corners + 0x20),tmp3);
            tmp3 = r8u_call_001f5b54(value5,3);
            r8u_call_0016018c((corners + 0x30),tmp3);
            ptr4[10] = fourth->f_0;
            ptr4[0xb] = fourth->f_4;
            ptr4[6] = fourth->f_8;
            ptr4[9] = fourth->f_c;
            tmp6 = ptr4[6] - ptr4[10];
            tmp5 = ptr4[9] - ptr4[0xb];
            ptr4[0] = ptr4[10] + tmp6 * 0.5f;
            ptr4[1] = ptr4[0xb] + tmp5 * 0.5f;
            ptr4[2] = ptr4[10];
            ptr4[3] = ptr4[0xb];
            ptr4[4] = ptr4[6];
            ptr4[5] = ptr4[0xb];
            ptr4[7] = ptr4[9];
            ptr4[8] = ptr4[10];
            tmp2 = 4;
            do {
                tmp = tmp2 != -1;
                tmp2 = tmp2 + -1;
            }  while (tmp);
            ptr10[3] = 0x3f800000;
            ptr = (R8uV001a82a8_5 *)ptr10;
            while( 1 ) {
                ptr->f_8 = 0x3f800000;
                ptr->f_4 = 0x3f800000;
                ptr->f_0 = 0x3f800000;
                if ((void *)(((u32 *)ptr)+ 4 )== (void *)(ptr10 + 0x18)) break;
                ptr->f_1c = 0x3f800000;
                ptr = (void *)(((u32 *)ptr)+ 4);
            }
            tmp2 = 0;
            if (value6 != 0) {
                tmp4 = 0;
                do {
                    tmp2 = tmp2 + 1;
                    r8u_call_001a500c(*(float *)(void *)((u8 *)(ptr4) + ((tmp4))) / value, *(float *)(void *)((u8 *)(ptr4) + ((tmp4) + (4))) / value2,((u8 *)ptr5) + tmp4, value6);
                    tmp4 = tmp2 * 8;
                }  while (tmp2 != 6);
            }
            tmp2 = 0;
            ptr = (R8uV001a82a8_5 *)ptr10;
            do {
                tmp2 = tmp2 + 1;
                if ((0.0f < tmp6) && (0.0f < tmp5)) {
                    r8u_call_001a5064((ptr2->f_0 - fourth->f_0) / tmp6,(ptr2->f_4 - fourth->f_4) / tmp5,ptr, corners);
                }
                ptr2 = (void *)(((float *)ptr2)+ 2);
                ptr = (void *)(((u32 *)ptr)+ 4);
            }  while (tmp2 != 6);
            ptr2 = (R8uV001a82a8_4 *)ptr5;
            if (value6 == 0) {
                ptr2 = 0;
            }
            r8u_vcfn_001a82a8_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a82a8_1, third->f_0)->f_10c), third, r8u_scalar_00488c10, 6, ptr4, ptr2, ptr10);
        }  else {
            ptr5[3] = fourth->f_4;
            ptr5[4] = fourth->f_0;
            ptr5[6] = fourth->f_8;
            ptr5[7] = fourth->f_c;
            ptr5[0] = fourth->f_0;
            ptr5[1] = fourth->f_4;
            ptr5[2] = fourth->f_8;
            ptr5[5] = fourth->f_c;
            tmp2 = 2;
            do {
                tmp = tmp2 != -1;
                tmp2 = tmp2 + -1;
            }  while (tmp);
            if (value6 != 0) {
                tmp4 = 0;
                tmp2 = 0;
                while( 1 ) {
                    tmp4 = tmp4 + 1;
                    r8u_call_001a500c(*(float *)(void *)((u8 *)(ptr5) + ((tmp2))) / value, *(float *)(void *)((u8 *)(ptr5) + ((tmp2) + (4))) / value2,((u8 *)ptr4) + tmp2, value6);
                    if (tmp4 == 4) break;
                    tmp2 = tmp4 * 8;
                }
            }
            ptr3 = GT_LOAD_P(void, GT_LOAD_P(R8uV001a82a8_1, third->f_0)->f_108);
            tmp3 = r8u_call_001f5b54(value5,0);
            r8u_vcfn_001a82a8_3(ptr3, third, tmp3);
            ptr2 = (void *)0;
            if (value6 != 0) {
                ptr2 = (R8uV001a82a8_4 *)ptr4;
            }
            r8u_vcfn_001a82a8_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a82a8_1, third->f_0)->f_10c), third, r8u_scalar_00488c14, 4, ptr5, ptr2, 0);
        }
    }
    return;
}