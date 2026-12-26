/* GT PSP EBOOT 0x00192cbc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_00192a18(float p0, void * p1, void * p2);
extern float r8u_call_00346708(void * p0);
extern void r8u_call_00346c30(void * p0, void * p1, void * p2);

void r8u_fn_00192cbc(R8uV00192cbc_0 * value)
{
    s32 tmp;
    float tmp2;
    float tmp3;
    float tmp4;
    float vec_prev[2];
    float vec_cur[2];
    float vec_out[2];

    tmp = 7;
    tmp3 = 0.0f;
    value->f_20 = 0.0f;
    r8u_call_00192a18(0.0f, vec_prev, value);
    do {
        tmp3 = tmp3 + 0.125f;
        tmp = tmp + -1;
        r8u_call_00192a18(tmp3, vec_cur, value);
        vec_out[0] = vec_cur[0];
        vec_out[1] = vec_cur[1];
        tmp4 = value->f_20;
        r8u_call_00346c30(vec_out, vec_out, vec_prev);
        tmp2 = (float)r8u_call_00346708(vec_out);
        vec_prev[0] = vec_cur[0];
        vec_prev[1] = vec_cur[1];
        tmp4 = tmp4 + r8u_sqrt(tmp2);
        value->f_20 = tmp4;
    } while (tmp != 0);
    r8u_call_00192a18(1.0f, vec_cur, value);
    vec_out[0] = vec_cur[0];
    vec_out[1] = vec_cur[1];
    r8u_call_00346c30(vec_out, vec_out, vec_prev);
    tmp3 = r8u_call_00346708(vec_out);
    value->f_20 = tmp4 + r8u_sqrt(tmp3);
    return;
}
