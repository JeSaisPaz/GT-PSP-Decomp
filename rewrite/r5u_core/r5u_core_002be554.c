/* GT PSP EBOOT 0x002be554 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002be554(R5uObj_002be554_object *object, void *value2)
{
  R5uFrame_002be554 frame;
  s32 state;
  u32 result;
  state = r5u_callee_002be690(value2);
  if (state == 0x45584954)
  {
    GT_LOAD_FN(R5uVfn_002be554_1, GT_LOAD_P(R5uVt_002be554_object, object->f_0)->f_24)(object, gt_ptr_from_u32(state));
    result = 1;
  }
  else
  {
    result = 0;
    if (state == 0x4a4d5046)
    {
      r5u_callee_002be730(frame.f_20, value2, 0);
      result = r5u_callee_002be8b8(frame.f_20);
      r5u_callee_002be6dc(frame.f_20);
      GT_LOAD_FN(R5uVfn_002be554_2, GT_LOAD_P(R5uVt_002be554_object, object->f_0)->f_18)(object, result);
      result = 1;
    }
  }
  return result;
}
