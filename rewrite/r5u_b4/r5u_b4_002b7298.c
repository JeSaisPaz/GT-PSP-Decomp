/* GT PSP EBOOT 0x002b7298 - walk 0x00573184 slot 0x64 then 0x002b6360 */
#include "r5u_b4.h"

void r5u_b4_002b7298(void)
{
  R5uB4Node_00573184 *node;
  R5uB4Obj_00573184 *object;
  for (node = GT_LOAD_P(R5uB4Node_00573184, r5u_ptr_00573184); node != 0; node = GT_LOAD_P(R5uB4Node_00573184, node->f_0))
  {
    object = GT_LOAD_P(R5uB4Obj_00573184, node->f_4);
    GT_LOAD_FN(GtFn_R5uB4Vt_00573184_f_64, GT_LOAD_P(R5uB4Vt_00573184, object->f_0)->f_64)(object);
  }
  r5u_callee_002b6360();
}
