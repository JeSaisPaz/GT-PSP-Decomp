/* GT PSP EBOOT 0x002b788c - walk 0x00573188 list calling slot 0x0c */
#include "r5u_b2.h"

void r5u_b2_002b788c(void)
{
  R5uB2Node_00573188 *node;
  R5uB2Obj_00573188 *object;
  for (node = GT_LOAD_P(R5uB2Node_00573188, r5u_ptr_00573188); node != 0; node = GT_LOAD_P(R5uB2Node_00573188, node->f_0))
  {
    object = GT_LOAD_P(R5uB2Obj_00573188, node->f_4);
    GT_LOAD_FN(GtFn_R5uB2Vt_00573188_f_c, GT_LOAD_P(R5uB2Vt_00573188, object->f_0)->f_c)(object);
  }
}
