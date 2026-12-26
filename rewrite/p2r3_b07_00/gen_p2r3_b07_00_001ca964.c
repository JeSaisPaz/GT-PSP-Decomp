/* GT PSP EBOOT 0x001ca964 - leaf helper */
#include "p2r3_b07_00.h"
void gen_p2r3_b07_00_001ca964(u32 value, u32 value2, u32 value3_word)
{
  u16 value3 = (u16) value3_word;
  LocalView_p2r3_b07_00_001ca964_tmp *aux_ptr;
  LocalView_p2r3_b07_00_001ca964_tmp *state;
  state = (LocalView_p2r3_b07_00_001ca964_tmp *) FUN_35d9_001ca03c(value, value2);
  if (state != 0)
  {
    state = (LocalView_p2r3_b07_00_001ca964_tmp *) FUN_2dd3_001ca1f4(value, value2);
    state->u16_20 = value3;
  }
  return;
}
