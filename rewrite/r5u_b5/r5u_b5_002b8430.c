/* GT PSP EBOOT 0x002b8430 - walk 0x0057318c list with output pair. */
#include "r5u_b5.h"

u32 r5u_b5_002b8430(u32 value, u32 *out1, u32 *out2)
{
 R5uB5Node_0057318c *node;
 for (node = GT_LOAD_P(R5uB5Node_0057318c, r5u_ptr_0057318c); node != 0; node = GT_LOAD_P(R5uB5Node_0057318c, node->f_0))
 {
  R5uB5Obj_0057318c *object;
  object = GT_LOAD_P(R5uB5Obj_0057318c, node->f_4);
  if (GT_LOAD_FN(GtFn_R5uB5Vt_0057318c_f_34, GT_LOAD_P(R5uB5Vt_0057318c, object->f_0)->f_34)(object, value, out1, out2) != 0)
  {
   return 1;
  }
 }
 *out1 = 0;
 *out2 = 0xffffffff;
 return 0;
}
