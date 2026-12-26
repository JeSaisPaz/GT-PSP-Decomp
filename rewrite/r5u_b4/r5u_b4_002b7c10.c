/* GT PSP EBOOT 0x002b7c10 - walk 0x00573188 slot 0x0c then finish 0x004fba94 */
#include "r5u_b4.h"

void r5u_b4_002b7c10(void)
{
  R5uB4Node_00573188 *node;
  R5uB4Obj_00573188 *object;
  for (node = GT_LOAD_P(R5uB4Node_00573188, r5u_ptr_00573188); node != 0; node = GT_LOAD_P(R5uB4Node_00573188, node->f_0))
  {
    object = GT_LOAD_P(R5uB4Obj_00573188, node->f_4);
    GT_LOAD_FN(GtFn_R5uB4Vt_00573188_f_c, GT_LOAD_P(R5uB4Vt_00573188, object->f_0)->f_c)(object);
  }
  r5u_callee_002b5c28(r5u_data_004fba94);
}
