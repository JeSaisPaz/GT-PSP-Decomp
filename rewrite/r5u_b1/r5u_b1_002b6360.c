/* GT PSP EBOOT 0x002b6360 - walk 0x004fba24 list calling slot 0x10 */
#include "r5u_b1.h"

void r5u_b1_002b6360(void)
{
  R5uB1Node_004fba24 *node;
  for (node = GT_LOAD_P(R5uB1Node_004fba24, r5u_ptr_004fba24); node != 0; node = GT_LOAD_P(R5uB1Node_004fba24, node->f_8))
  {
    GT_LOAD_FN(GtFn_R5uB1Vt_004fba24_f_10, GT_LOAD_P(R5uB1Vt_004fba24, GT_LOAD_P(R5uB1Obj_004fba24, node->f_0)->f_0)->f_10)(GT_LOAD_P(R5uB1Obj_004fba24, node->f_0));
  }
}
