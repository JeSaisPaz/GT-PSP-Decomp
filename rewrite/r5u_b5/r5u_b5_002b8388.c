/* GT PSP EBOOT 0x002b8388 - walk 0x0057318c list with matcher. */
#include "r5u_b5.h"

s32 r5u_b5_002b8388(u32 value1, u32 value2)
{
 R5uB5Node_0057318c *node;
 s32 result;
 result = 0;
 for (node = GT_LOAD_P(R5uB5Node_0057318c, r5u_ptr_0057318c); node != 0; node = GT_LOAD_P(R5uB5Node_0057318c, node->f_0))
 {
  R5uB5Obj_0057318c *object;
  u32 key;
  object = GT_LOAD_P(R5uB5Obj_0057318c, node->f_4);
  key = GT_LOAD_FN(GtFn_R5uB5Vt_0057318c_f_8, GT_LOAD_P(R5uB5Vt_0057318c, object->f_0)->f_8)(object);
  if (r5u_callee_00331fd8(key, value1) == 0)
  {
   result = GT_LOAD_FN(GtFn_R5uB5Vt_0057318c_f_28, GT_LOAD_P(R5uB5Vt_0057318c, object->f_0)->f_28)(object, value2);
   if (result != 0)
   {
    break;
   }
  }
 }
 return result;
}
