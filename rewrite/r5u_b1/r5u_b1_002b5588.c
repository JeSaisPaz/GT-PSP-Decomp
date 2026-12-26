/* GT PSP EBOOT 0x002b5588 - run 0x002b6314 then walk 0x004fba18 list slot 0x14 */
#include "r5u_b1.h"

void r5u_b1_002b5588(void)
{
  R5uB1Node_004fba18 *node;
  r5u_callee_002b6314();
  for (node = GT_LOAD_P(R5uB1Node_004fba18, r5u_ptr_004fba18); node != 0; node = GT_LOAD_P(R5uB1Node_004fba18, node->f_4))
  {
    GT_LOAD_FN(GtFn_R5uB1Vt_004fba18_f_14, GT_LOAD_P(R5uB1Vt_004fba18, GT_LOAD_P(R5uB1Obj_004fba18, node->f_0)->f_0)->f_14)(GT_LOAD_P(R5uB1Obj_004fba18, node->f_0));
  }
}
