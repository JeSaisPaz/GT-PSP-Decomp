/* GT PSP EBOOT 0x002b7c64 - walk 0x00573188 list calling slot 0x14 */
#include "r5u_b3.h"

void r5u_b3_002b7c64(void)
{
  R5uB3Node_00573188 *node;
  R5uB3Obj_00573188 *object;
  for (node = GT_LOAD_P(R5uB3Node_00573188, r5u_ptr_00573188); node != 0; node = GT_LOAD_P(R5uB3Node_00573188, node->f_0))
  {
    object = GT_LOAD_P(R5uB3Obj_00573188, node->f_4);
    GT_LOAD_FN(GtFn_R5uB3Vt_00573188_f_14, GT_LOAD_P(R5uB3Vt_00573188, object->f_0)->f_14)(object);
  }
}
