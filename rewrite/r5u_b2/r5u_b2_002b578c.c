/* GT PSP EBOOT 0x002b578c - walk 0x0057317c list calling slot 0x20 with float */
#include "r5u_b2.h"

void r5u_b2_002b578c(float fvalue)
{
  R5uB2Node_0057317c *node;
  R5uB2Obj_0057317c *object;
  for (node = GT_LOAD_P(R5uB2Node_0057317c, r5u_ptr_0057317c); node != 0; node = GT_LOAD_P(R5uB2Node_0057317c, node->f_0))
  {
    object = GT_LOAD_P(R5uB2Obj_0057317c, node->f_4);
    GT_LOAD_FN(GtFn_R5uB2Vt_0057317c_f_20, GT_LOAD_P(R5uB2Vt_0057317c, object->f_0)->f_20)(object, fvalue);
  }
}
