/* GT PSP EBOOT 0x002c4d20 - lock 0x0053c5a4 and walk 0x0053c59c list slot 0x14 */
#include "r5u_b1.h"

u32 r5u_b1_002c4d20(void)
{
  R5uB1Node_0053c59c *node;
  r5u_callee_003304e0(r5u_data_0053c5a4);
  for (node = GT_LOAD_P(R5uB1Node_0053c59c, r5u_ptr_0053c59c); node != 0; node = GT_LOAD_P(R5uB1Node_0053c59c, node->f_8))
  {
    GT_LOAD_FN(GtFn_R5uB1Vt_0053c59c_f_14, GT_LOAD_P(R5uB1Vt_0053c59c, GT_LOAD_P(R5uB1Obj_0053c59c, node->f_0)->f_0)->f_14)(GT_LOAD_P(R5uB1Obj_0053c59c, node->f_0));
  }
  return r5u_callee_0033057c(r5u_data_0053c5a4);
}
