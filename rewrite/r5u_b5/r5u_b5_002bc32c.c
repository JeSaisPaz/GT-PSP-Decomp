/* GT PSP EBOOT 0x002bc32c - initialize callback object from two parameters. */
#include "r5u_b5.h"

u32 r5u_b5_002bc32c(R5uB5Obj_002bc32c *object, u32 value, u32 value2, u32 value3)
{
 R5uB5Local_002bc32c local;
 object->f_c = 0;
 object->f_d = 0;
 local.f_0 = value2;
 local.f_4 = value3;
 object->f_8 = r5u_callee_00311f40(value, &local);
 GT_LOAD_FN(GtFn_R5uB5Vt_002bc32c_f_8, GT_LOAD_P(R5uB5Vt_002bc32c, object->f_0)->f_8)(object, 1);
 return (u8) (object->f_8 != 0);
}
