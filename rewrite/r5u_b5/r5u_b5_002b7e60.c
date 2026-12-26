/* GT PSP EBOOT 0x002b7e60 - walk 0x0057318c list with four output args. */
#include "r5u_b5.h"

u32 r5u_b5_002b7e60(u8 *out, u32 value2, u32 value3, u32 value4)
{
 R5uB5Node_0057318c *node;
 for (node = GT_LOAD_P(R5uB5Node_0057318c, r5u_ptr_0057318c); node != 0; node = GT_LOAD_P(R5uB5Node_0057318c, node->f_0))
 {
  R5uB5Obj_0057318c *object;
  object = GT_LOAD_P(R5uB5Obj_0057318c, node->f_4);
  if (GT_LOAD_FN(GtFn_R5uB5Vt_0057318c_f_38, GT_LOAD_P(R5uB5Vt_0057318c, object->f_0)->f_38)(object, out, value2, value3, value4) != 0)
  {
   return 1;
  }
 }
 *out = 0;
 return 0;
}
