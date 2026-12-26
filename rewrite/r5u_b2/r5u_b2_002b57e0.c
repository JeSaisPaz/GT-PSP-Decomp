/* GT PSP EBOOT 0x002b57e0 - return true if any 0x0057317c slot 0x24 succeeds */
#include "r5u_b2.h"

u32 r5u_b2_002b57e0(void)
{
  R5uB2Node_0057317c *node;
  R5uB2Obj_0057317c *object;
  for (node = GT_LOAD_P(R5uB2Node_0057317c, r5u_ptr_0057317c); node != 0; node = GT_LOAD_P(R5uB2Node_0057317c, node->f_0))
  {
    object = GT_LOAD_P(R5uB2Obj_0057317c, node->f_4);
    if (GT_LOAD_FN(GtFn_R5uB2Vt_0057317c_f_24, GT_LOAD_P(R5uB2Vt_0057317c, object->f_0)->f_24)(object) != 0)
    {
      return 1;
    }
  }
  return 0;
}
