/* GT PSP EBOOT 0x00474130 - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern u32 r8u_call_0035d534(void * p0);
extern void * r8u_call_0035d674(void * p0);
extern void r8u_call_00472afc(void * p0);
extern u32 r8u_call_00472b7c(void * p0);

void * r8u_fn_00474130(R8uV00474130_1 * value)
{
    s32 tmp;
    u32 tmp2;
    void * tmp3;

    tmp = r8u_call_0035d534((void *)(((u8 *)value)+ 0x24));
    if (tmp != 0) {
        tmp = r8u_call_00472b7c(value);
        value->f_2c = 0;
        value->f_8c = 0;
        r8u_call_00472afc(value);
        tmp2 = value->f_78;
        value->f_c = tmp2;
        value->f_60 = value->f_30;
        value->f_64 = value->f_34;
        value->f_68 = value->f_38;
        value->f_6c = value->f_3c;
        value->f_70 = value->f_40;
        value->f_74 = value->f_44;
        value->f_81 = 0;
        value->f_82 = 0;
        value->f_4 = tmp2;
        value->f_8 = tmp2;
        value->f_14 = 0;
        value->f_10 = 0;
        value->f_18 = 0;
        value->f_48 = value->f_30;
        value->f_4c = value->f_34;
        value->f_50 = value->f_38;
        value->f_54 = value->f_3c;
        value->f_58 = value->f_40;
        value->f_5c = value->f_44;
        tmp3 = r8u_call_0035d674((void *)(((u8 *)value)+ 0x24));
        if ((tmp3 != 0) && (tmp != 0)) {
            return value;
        }
    }
    return 0;
}