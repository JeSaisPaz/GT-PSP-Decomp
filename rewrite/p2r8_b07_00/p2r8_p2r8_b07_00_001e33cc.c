/* GT PSP EBOOT 0x001e33cc - leaf helper */
#include "p2r8_b07_00.h"
void p2r8_p2r8_b07_00_001e33cc(u32 value, s32 value2, u32 value3)
{
  LocalView_p2r8_b07_00_001e33cc_tmp *object_ptr;
  s32 state;
  FUN_003304e0(gen_arru8_004f175c);
  if (((-1) < value2) && ((state = FUN_001e2b00(value), value2 < state)))
  {
    object_ptr = FUN_001e1814(value, value2);
    object_ptr->u32_20 = (object_ptr->u32_20 & 0xfffdffff) | ((value3 & 1) << 0x11);
  }
  FUN_0033057c(gen_arru8_004f175c);
  return;
}
