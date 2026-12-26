/* GT PSP EBOOT 0x002b7204 - walk 0x00573184 list calling slot 0x6c */
#include "r5u_b2.h"

void r5u_b2_002b7204(void)
{
  R5uB2Node_00573184 *node;
  R5uB2Obj_00573184 *object;
  for (node = GT_LOAD_P(R5uB2Node_00573184, r5u_ptr_00573184); node != 0; node = GT_LOAD_P(R5uB2Node_00573184, node->f_0))
  {
    object = GT_LOAD_P(R5uB2Obj_00573184, node->f_4);
    GT_LOAD_FN(GtFn_R5uB2Vt_00573184_f_6c, GT_LOAD_P(R5uB2Vt_00573184, object->f_0)->f_6c)(object);
  }
}
