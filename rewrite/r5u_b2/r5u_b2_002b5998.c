/* GT PSP EBOOT 0x002b5998 - return first nonzero 0x0057317c slot 0x38 result */
#include "r5u_b2.h"

u32 r5u_b2_002b5998(u32 value1, u32 value2)
{
  R5uB2Node_0057317c *node;
  R5uB2Obj_0057317c *object;
  u32 result;
  for (node = GT_LOAD_P(R5uB2Node_0057317c, r5u_ptr_0057317c); node != 0; node = GT_LOAD_P(R5uB2Node_0057317c, node->f_0))
  {
    object = GT_LOAD_P(R5uB2Obj_0057317c, node->f_4);
    result = GT_LOAD_FN(GtFn_R5uB2Vt_0057317c_f_38, GT_LOAD_P(R5uB2Vt_0057317c, object->f_0)->f_38)(object, value1, value2);
    if (result != 0)
    {
      return result;
    }
  }
  return 0;
}
