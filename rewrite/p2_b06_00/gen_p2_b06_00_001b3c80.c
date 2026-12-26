/* GT PSP EBOOT 0x001b3c80 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b3c80(void *value, s32 value2, u32 value3)
{
  s32 state;
  state = FUN_9ed2_001b1bd8(value, value3);
  if ((-1) < state)
  {
    FUN_0031c7a4((void *) (((u8 *) value) + 0x138), state);
  }
  if (value2 == 0)
  {
    return;
  }
  fn_str_selected_item_98e5_001b3a08(value, value2);
  FUN_001b2e88(value, value2);
  return;
}
