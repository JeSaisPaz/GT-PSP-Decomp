/* GT PSP EBOOT 0x001c26f4 - leaf helper */
#include "b07_proj_r2_00.h"
void *gen_b07_proj_r2_00_001c26f4(void *value, u32 value2, void *value3)
{
  Frame_001c26f4 frame;
  s32 state;
  state = fn_str_mgpbdata_001c2610(value2, value3, frame.slot_20, frame.slot_1c);
  if (state == 0)
  {
    thunk_FUN_5384_00257ab8(value, gen_arrs32_004f2ed8);
  }
  else
  {
    FUN_8505_00240d9c(value, state, frame.slot_1c[0], frame.slot_20[0]);
  }
  return value;
}
