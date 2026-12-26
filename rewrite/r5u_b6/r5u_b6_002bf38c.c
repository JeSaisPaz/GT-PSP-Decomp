/* GT PSP EBOOT 0x002bf38c - replace state object and start it. */
#include "r5u_b6.h"

u32 r5u_b6_002bf38c(R5uB6Param_002bf38c *param, u32 value1, u32 value2, float f1, float f2)
{
 if (param->f_4 != 0)
 {
  R5uB6Obj_002bf38c *object;
  object = GT_LOAD_P(R5uB6Obj_002bf38c, param->f_0);
  if (param->f_8 != 0)
  {
   param->f_8 = 0;
   GT_LOAD_FN(GtFn_R5uB6Vt_002bf38c_f_30, GT_LOAD_P(R5uB6Vt_002bf38c, object->f_0)->f_30)(object, param->f_4, 0, 0.0f, f2);
   return (u8) (1);
  }
  GT_LOAD_FN(GtFn_R5uB6Vt_002bf38c_f_34, GT_LOAD_P(R5uB6Vt_002bf38c, object->f_0)->f_34)(object, param->f_4, 0, 0.0f, f2);
  object = GT_LOAD_P(R5uB6Obj_002bf38c, param->f_0);
  GT_LOAD_FN(GtFn_R5uB6Vt_002bf38c_f_38, GT_LOAD_P(R5uB6Vt_002bf38c, object->f_0)->f_38)(object, param->f_4);
  param->f_4 = 0;
 }
 {
  R5uB6Obj_002bf38c *object;
  s32 result;
  object = r5u_callee_002b5ef0(r5u_data_004b06f8);
  GT_STORE_P(param->f_0 , object);
  if (object == 0)
  {
   return (u8) (0);
  }
  result = GT_LOAD_FN(GtFn_R5uB6Vt_002bf38c_f_28, GT_LOAD_P(R5uB6Vt_002bf38c, object->f_0)->f_28)(object, value1, value2 & 0xff, 0, f1, f2);
  param->f_4 = result;
  return (u8) (result != 0);
 }
}
