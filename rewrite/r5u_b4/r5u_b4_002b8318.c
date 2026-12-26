/* GT PSP EBOOT 0x002b8318 - return first nonzero 0x0057318c slot 0x24 result */
#include "r5u_b4.h"

u32 r5u_b4_002b8318(u32 value1, u32 value2)
{
  R5uB4Node_0057318c *node;
  R5uB4Obj_0057318c *object;
  u32 result;
  for (node = GT_LOAD_P(R5uB4Node_0057318c, r5u_ptr_0057318c); node != 0; node = GT_LOAD_P(R5uB4Node_0057318c, node->f_0))
  {
    object = GT_LOAD_P(R5uB4Obj_0057318c, node->f_4);
    result = GT_LOAD_FN(GtFn_R5uB4Vt_0057318c_f_24, GT_LOAD_P(R5uB4Vt_0057318c, object->f_0)->f_24)(object, value1, value2 & 0xff);
    if (result != 0)
    {
      return result;
    }
  }
  return 0;
}
