/* GT PSP EBOOT 0x002b63ac - walk 0x004fba28 list calling slot 0x14 */
#include "r5u_b1.h"

void r5u_b1_002b63ac(void)
{
  R5uB1Node_004fba28 *node;
  for (node = GT_LOAD_P(R5uB1Node_004fba28, r5u_ptr_004fba28); node != 0; node = GT_LOAD_P(R5uB1Node_004fba28, node->f_4))
  {
    GT_LOAD_FN(GtFn_R5uB1Vt_004fba28_f_14, GT_LOAD_P(R5uB1Vt_004fba28, GT_LOAD_P(R5uB1Obj_004fba28, node->f_0)->f_0)->f_14)(GT_LOAD_P(R5uB1Obj_004fba28, node->f_0));
  }
}
