/* GT PSP EBOOT 0x002b9f48 - walk 0x00573194 list calling slot 0x0c */
#include "r5u_b1.h"

void r5u_b1_002b9f48(void)
{
  R5uB1Node_00573194 *node;
  R5uB1Obj_00573194 *object;
  for (node = GT_LOAD_P(R5uB1Node_00573194, r5u_ptr_00573194); node != 0; node = GT_LOAD_P(R5uB1Node_00573194, node->f_0))
  {
    object = GT_LOAD_P(R5uB1Obj_00573194, node->f_4);
    GT_LOAD_FN(GtFn_R5uB1Vt_00573194_f_c, GT_LOAD_P(R5uB1Vt_00573194, object->f_0)->f_c)(object);
  }
}
