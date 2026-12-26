/* GT PSP EBOOT 0x0018f6c4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001633f4(void * p0);
extern void r8u_call_001647d8(void * p0, u32 p1);
extern void * r8u_call_00164a38(void * p0);
extern void * r8u_call_0018f668(void * p0);
extern u32 r8u_call_001fc448(void * p0, void * p1);
extern void r8u_call_001fdc30(void * p0, u32 p1);
extern void r8u_call_00212ea4(void * p0);
extern void r8u_call_00212eb8(void * p0, void * p1);
extern void r8u_call_00213104(void * p0, void * p1);
extern void r8u_call_00213c48(void * p0, void * p1);
extern void r8u_call_00214010(void * p0, void * p1, void * p2, u32 p3, void * p4, u32 p5);
extern void r8u_call_002140cc(void * p0, void * p1);
extern void r8u_call_00214270(void * p0, void * p1, void * p2, u32 p3, void * p4, u32 p5);
extern void r8u_call_00214494(void * p0, void * p1);

void r8u_fn_0018f6c4(R8uV0018f6c4_1 * value, u32 value2)
{
    int tmp = 0;
    R8uV0018f6c4_0 * tmp2 = 0;
    void * tmp3 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    u8 ptr[16];
    u8 ptr2[24];
    s32 tmp8 = 0;
    s32 tmp9 = 0;

    tmp8 = r8u_call_001633f4(value);
    if (tmp8 != 0) {
        r8u_call_00213c48(ptr2,(void *)(((u8 *)value)+ 0x120));
        r8u_call_00212ea4(ptr);
        r8u_call_002140cc(ptr2,value);
        r8u_call_00212eb8(ptr,value);
        for (tmp2 = GT_LOAD_P(R8uV0018f6c4_0, value->f_f4);
        tmp2 != 0;
        tmp2 = r8u_call_00164a38(tmp2)) {
            tmp9 = r8u_call_001fc448(value,tmp2);
            if (tmp9 != 0) {
                if (tmp2 == GT_LOAD_P(void, value->f_138)) {
                    r8u_call_00214494(ptr2,tmp2);
                    r8u_call_00214010(ptr2,GT_LOAD_P(void, value->f_138),(void *)(((u8 *)value)+ 0x148),0,(void *)(((u8 *)value)+ 0x14c ),0);
                }  else if ((tmp2 == GT_LOAD_P(void, value->f_13c)) || (tmp2 == GT_LOAD_P(void, value->f_140))) {
                    r8u_call_00214494(ptr2,tmp2);
                }  else {
                    r8u_call_00213104(ptr,tmp2);
                }
            }
        }
    }
    tmp2 = r8u_call_0018f668(value);
    if (tmp2 != 0) {
        if (GT_LOAD_P(void, value->f_140) == 0) {
            tmp3 = GT_LOAD_P(void, value->f_13c);
        }  else {
            r8u_call_001647d8(GT_LOAD_P(void, value->f_140),tmp2->f_1d);
            tmp3 = GT_LOAD_P(void, value->f_13c);
        }
        if (tmp3 == 0) {
            tmp3 = GT_LOAD_P(void, value->f_134);
        }  else {
            r8u_call_001647d8(tmp3,tmp2->f_1c);
            tmp3 = GT_LOAD_P(void, value->f_134);
        }
        tmp5 = tmp2->f_18;
        tmp4 = tmp2->f_14;
        tmp = tmp3 == 0;
        if ((GT_LOAD_P(void, value->f_134) == (void *)1) && (tmp = 1, !((tmp5) < (1.0f)))) {
            tmp = 0;
        }
        if (GT_LOAD_P(void, value->f_138) != 0) {
            r8u_call_00213c48(ptr2,(void *)(((u8 *)value)+ 0x120));
            tmp7 = tmp5 * value->f_14c;
            tmp6 = value->f_148 + tmp4 * value->f_14c;
            r8u_call_00214270(ptr2,GT_LOAD_P(void, value->f_138),&tmp6,0,&tmp7,0);
        }
        if (tmp) {
            r8u_call_001fdc30(value,value2);
        }
    }
    return;
}