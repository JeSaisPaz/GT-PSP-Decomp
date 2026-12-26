/* GT PSP EBOOT 0x001614e8 - leaf helper */
#include "b05_ui_r2_00.h"
s32 gen_b05_ui_r2_00_001614e8(Arg0Object_90407a *object)
{
  s32 state;
  state = FUN_0016145c(object, object->s32_1c);
  if (state == 2)
  {
    GT_LOAD_FN(Vcall_001614e8_1, GT_LOAD_P(Vtable_001614e8_object, object->ptr_0)->ptr_120)(object);
  }
  return state;
}
