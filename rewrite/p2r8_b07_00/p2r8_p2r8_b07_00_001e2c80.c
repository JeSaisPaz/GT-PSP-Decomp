/* GT PSP EBOOT 0x001e2c80 - leaf helper */
#include "p2r8_b07_00.h"
u32 p2r8_p2r8_b07_00_001e2c80(u32 value, s32 value2)
{
  LocalView_p2r8_b07_00_001e2c80_tmp *object_ptr;
  u32 word;
  s32 state;
  FUN_003304e0(gen_arru8_004f175c);
  if (((-1) < value2) && ((state = FUN_001e2b00(value), value2 < state)))
  {
    word = 1;
    object_ptr = FUN_001e1a1c(value, value2);
    if ((object_ptr->u32_20 & 0x100000) != 0)
      goto label_1;
  }
  word = 0;
  label_1:
  FUN_73c9_0033057c(gen_arru8_004f175c);

  return word;
}
