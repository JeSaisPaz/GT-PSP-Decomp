/* GT PSP EBOOT 0x001b64d8 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b64d8(Arg0Object_fa0730 *object, Arg1Object_4f7bbb *value2)
{
  s32 state;
  if (value2 != 0)
  {
    GT_LOAD_FN(Vcall_001b64d8_1, GT_LOAD_P(Vtable_001b64d8_object, object->ptr_0)->ptr_164)(object, gt_u32_from_ptr(value2));
    if ((GT_LOAD_P(LocalView_p2_b06_01_NestedView_001b64d8_1, value2->ptr_14) != 0) && ((state = GT_LOAD_P(LocalView_p2_b06_01_NestedView_001b64d8_1, value2->ptr_14)->s32_14, state != 0)))
    {
      GT_LOAD_FN(Vcall_001b64d8_2, GT_LOAD_P(Vtable_001b64d8_object, object->ptr_0)->ptr_154)(object, state);
      return;
    }
  }
  return;
}
