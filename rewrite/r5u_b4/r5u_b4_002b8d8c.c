/* GT PSP EBOOT 0x002b8d8c - run 0x002b72e4 then walk 0x00573190 slot 0x0c */
#include "r5u_b4.h"

void r5u_b4_002b8d8c(void)
{
  R5uB4Node_00573190 *node;
  R5uB4Obj_00573190 *object;
  r5u_callee_002b72e4();
  for (node = GT_LOAD_P(R5uB4Node_00573190, r5u_ptr_00573190); node != 0; node = GT_LOAD_P(R5uB4Node_00573190, node->f_0))
  {
    object = GT_LOAD_P(R5uB4Obj_00573190, node->f_4);
    GT_LOAD_FN(GtFn_R5uB4Vt_00573190_f_c, GT_LOAD_P(R5uB4Vt_00573190, object->f_0)->f_c)(object);
  }
}
