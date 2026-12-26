/* GT PSP EBOOT 0x002b86e8 - walk 0x0057318c list calling slot 0x14 */
#include "r5u_b4.h"

void r5u_b4_002b86e8(void)
{
  R5uB4Node_0057318c *node;
  R5uB4Obj_0057318c *object;
  for (node = GT_LOAD_P(R5uB4Node_0057318c, r5u_ptr_0057318c); node != 0; node = GT_LOAD_P(R5uB4Node_0057318c, node->f_0))
  {
    object = GT_LOAD_P(R5uB4Obj_0057318c, node->f_4);
    GT_LOAD_FN(GtFn_R5uB4Vt_0057318c_f_14, GT_LOAD_P(R5uB4Vt_0057318c, object->f_0)->f_14)(object);
  }
}
