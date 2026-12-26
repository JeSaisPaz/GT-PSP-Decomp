/* GT PSP EBOOT 0x002bec50 - forward to 0x004fbca0 slot 0x60 */
#include "r5u_b1.h"

void r5u_b1_002bec50(void)
{
  R5uB1Obj_004fbca0 *object;
  object = GT_LOAD_P(R5uB1Obj_004fbca0, r5u_ptr_004fbca0);
  if (object != 0)
  {
    GT_LOAD_FN(GtFn_R5uB1Vt_004fbca0_f_60, GT_LOAD_P(R5uB1Vt_004fbca0, object->f_0)->f_60)(object);
  }
}
