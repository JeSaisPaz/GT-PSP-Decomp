/* GT PSP EBOOT 0x001a8ca0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a82a8(float p0, float p1, u32 p2, void * p3, void * p4, u32 p5);

void r8u_fn_001a8ca0(float value, float value2, u32 value3, R8uV001a8ca0_0 * fourth, R8uV001a8ca0_0 * arg_ptr_4, R8uV001a8ca0_2 * arg_ptr_5, u32 value7)
{
    void * tmp = 0;
    void * tmp2 = 0;
    void * tmp3 = 0;
    s32 tmp4 = 0;
    void * tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float tmp9 = 0;
    float tmp10 = 0;
    void * tmp11 = 0;
    s32 tmp12 = 0;
    R8uV001a8ca0_0 * ptr = 0;
    s32 tmp13 = 0;
    s32 tmp14 = 0;
    s32 tmp15 = 0;
    s32 tmp16 = 0;
    s32 tmp17 = 0;

    (void)tmp8;

    tmp4 = 0;
    tmp13 = 0;
    tmp = GT_LOAD_P(void, arg_ptr_4->f_0);
    tmp5 = r8u_word_ptr(((u8 *)(GT_LOAD_P(void, fourth->f_4)) - (u8 *)(GT_LOAD_P(void, fourth->f_0))) >> 2);
    tmp12 =( (u8 *)(GT_LOAD_P(void, arg_ptr_4->f_4)) - (u8 *)(tmp)) >> 2;
    tmp11 = (void *)(((u8 *)tmp5)+ 1);
    tmp8 = 0.0f;
    ptr = arg_ptr_4;
    if (tmp12 < 1) {
        tmp10 = value2;
    }  else {
        while( 1 ) {
            tmp3 = tmp11;
            tmp7 = 0.0f;
            tmp10 = value2 * *(void *)(void *)((u8 *)(tmp) + ((tmp4 * 4)));
            if (tmp14 < 1) {
                tmp2 = 0;
            }  else {
                tmp2 = 0;
                tmp = r8u_word_ptr(tmp4 * tmp15 * 0x10);
                do {
                    tmp9 = value * *(void *)(void *)((u8 *)(GT_LOAD_P(void, fourth->f_0)) + ((tmp16 * 4)));
                    r8u_call_001a82a8(value,value2,value3,&tmp7,arg_ptr_5->f_0 + tmp,value7);
                    tmp16 = tmp16 + 1;
                    tmp17 = tmp17 + 0x10;
                    tmp7 = tmp9;
                }  while (tmp5 != tmp16);
            }
            tmp9 = value;
            r8u_call_001a82a8(value,value2,value3,&tmp7,arg_ptr_5->f_0 + ((void *)(((u8 *)tmp2)+ tmp4 * tmp3)) * 0x10, value7);
            tmp4 = tmp4 + 1;
            tmp8 = tmp10;
            if (tmp12 == tmp4) break;
            tmp = GT_LOAD_P(void, ptr->f_0);
        }
        tmp13 = tmp4 * tmp11;
        tmp10 = value2;
    }
    tmp = 0;
    tmp7 = 0.0f;
    tmp6 = tmp10;
    if (0 < tmp14) {
        tmp4 = tmp13 << 4;
        do {
            tmp9 = value * *(void *)(void *)((u8 *)(GT_LOAD_P(void, fourth->f_0)) + ((tmp17 * 4)));
            r8u_call_001a82a8(value,tmp6,value3,&tmp7,arg_ptr_5->f_0 + tmp4,value7);
            tmp17 = tmp17 + 1;
            tmp4 = tmp4 + 0x10;
            tmp7 = tmp9;
        }  while (tmp5 != tmp17);
    }
    tmp9 = value;
    r8u_call_001a82a8(value,tmp6,value3,&tmp7,arg_ptr_5->f_0 + ((void *)(((u8 *)tmp)+ tmp13)) * 0x10,value7);
    return;
}