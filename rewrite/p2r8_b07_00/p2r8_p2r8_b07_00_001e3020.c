/* GT PSP EBOOT 0x001e3020 - leaf helper */
#include "p2r8_b07_00.h"
void p2r8_p2r8_b07_00_001e3020(u32 value, s32 value2, u32 value3_word)
{
  u16 value3 = (u16) value3_word;
  LocalView_p2r8_b07_00_001e3020_tmp *object_ptr;
  s32 state;
  FUN_003304e0(gen_arru8_004f175c);
  if (((-1) < value2) && ((state = FUN_001e2b00(value), value2 < state)))
  {
    object_ptr = FUN_001e1814(value, value2);
    object_ptr->u16_20 = value3;
  }
  FUN_0033057c(gen_arru8_004f175c);
  return;
}
