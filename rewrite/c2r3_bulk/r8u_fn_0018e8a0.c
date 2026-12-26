/* GT PSP EBOOT 0x0018e8a0 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_00164a38(u32 p0);
extern u32 r8u_call_001727ac(void);
extern void r8u_call_0018f480(u32 p0, u32 p1);
extern u32 r8u_call_00190488(void);
extern void r8u_call_00190574(u32 p0, u32 p1);
extern void r8u_call_00190c00(u32 p0, u32 p1);
extern u32 r8u_call_001e8f9c(void);
extern void r8u_call_0020ae4c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern u32 r8u_call_00272f20(u32 p0, u32 p1);

void r8u_fn_0018e8a0(R8uV0018e8a0_0 * value, s32 value2)
{
    s32 tmp = 0;
    u32 tmp2 = 0;
    s32 tmp3 = 0;
    u32 ptr[4];

    tmp3 = value->f_f4;
    value->f_120 = 0;
    value->f_124 = 0;
    value->f_128 = 0;
    do {
        if (tmp3 == 0) {
            if (value->f_120 != 0) {
                if (value->f_124 == 0) {
                    tmp3 = value->f_128;
                }  else {
                    r8u_call_0020ae4c(ptr);
                    r8u_call_00190c00(value->f_120,ptr[0]);
                    r8u_call_0018f480(value->f_124,ptr[0]);
                    r8u_call_002579ec(ptr);
                    tmp3 = value->f_128;
                }
                if (tmp3 != 0) {
                    r8u_call_0020ae4c(ptr);
                    r8u_call_00190574(value->f_120,ptr[0]);
                    r8u_call_0018f480(value->f_128,ptr[0]);
                    r8u_call_002579ec(ptr);
                }
            }
            return;
        }
        if (tmp3 != value2) {
            if (value->f_120 == 0) {
                tmp2 = r8u_call_00190488();
                tmp = r8u_call_00272f20(tmp3,tmp2);
                if (tmp != 0) {
                    value->f_120 = tmp3;
                    goto label_0018e950;
                }
                tmp = value->f_124;
            }  else {
                tmp = value->f_124;
            }
            if (tmp == 0) {
                tmp2 = r8u_call_001e8f9c();
                tmp = r8u_call_00272f20(tmp3,tmp2);
                if (tmp != 0) {
                    value->f_124 = tmp3;
                    goto label_0018e950;
                }
                tmp = value->f_128;
            }  else {
                tmp = value->f_128;
            }
            if (tmp == 0) {
                tmp2 = r8u_call_001727ac();
                tmp = r8u_call_00272f20(tmp3,tmp2);
                if (tmp != 0) {
                    value->f_128 = tmp3;
                }
            }
        }
        label_0018e950: tmp3 = r8u_call_00164a38(tmp3);
    }  while( 1 );
}