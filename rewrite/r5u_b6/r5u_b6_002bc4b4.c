/* GT PSP EBOOT 0x002bc4b4 - create control object and configure it. */
#include "r5u_b6.h"

u32 r5u_b6_002bc4b4(R5uB6Arg_002bc4b4 *param, u32 value1, u32 value2, u8 flag, u32 value3)
{
 R5uB6Obj_002bc4b4 *object;
 param->f_c = 0;
 param->f_d = 0;
 object = r5u_callee_0030aa48(0, value2);
 GT_STORE_P(param->f_8 , object);
 if (object == 0)
 {
  return 0;
 }
 if (GT_LOAD_P(R5uB6Ctrl_002bc4b4, object->f_54) == 0)
 {
  r5u_callee_0030c29c(object);
  GT_STORE_P(param->f_8 , 0);
  return 0;
 }
 GT_LOAD_P(R5uB6Ctrl_002bc4b4, object->f_54)->f_14 = flag;
 object->f_68 = 1;
 object->f_7c = value1;
 r5u_callee_00309e84(object, value3);
 GT_LOAD_FN(GtFn_R5uB6Vt_002bc4b4_f_8, GT_LOAD_P(R5uB6Vt_002bc4b4, param->f_0)->f_8)(param, 1);
 param->f_e = 1;
 return 1;
}
