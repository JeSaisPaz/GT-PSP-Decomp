/* GT PSP EBOOT 0x00161ce8 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00161ce8(Arg0Object_ce628e *object, u32 value2, u32 value3)
{
  s32 state;
  u32 word;
  state = GT_LOAD_FN(Vcall_00161ce8_1, GT_LOAD_P(Vtable_00161ce8_object, object->ptr_0)->ptr_194)(object, value2, value3);
  word = 1;
  if ((state == 0) || ((object->s32_e4 & 2U) == 0))
  {
    word = 0;
  }
  return word;
}
