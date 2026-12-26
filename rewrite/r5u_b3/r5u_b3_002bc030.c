/* GT PSP EBOOT 0x002bc030 - lazy-init guarded workarea */
#include "r5u_b3.h"

u32 r5u_b3_002bc030(R5uB3Obj_002bc030 *object)
{
  r5u_callee_00330888(object->f_4);
  if (object->f_5c == 0)
  {
    object->f_5c = 1;
    object->f_5d = 0;
    GT_LOAD_FN(GtFn_R5uB3Vt_002bc030_f_4, GT_LOAD_P(R5uB3Vt_002bc030, object->f_0)->f_4)(object);
  }
  return r5u_callee_00330b24(object->f_4);
}
