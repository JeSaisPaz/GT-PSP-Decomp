/* GT PSP EBOOT 0x0012ca9c - leaf helper */
#include "p2r6_b04_00.h"
void p2r6_p2r6_b04_00_0012ca9c(u32 value, u32 value2, void *value3, u32 value4)
{
  Frame_0012ca9c frame;
  LocalView_p2r6_b04_00_0012ca9c_tmp *aux_ptr;
  void *temp_ptr;
  LocalView_p2r6_b04_00_0012ca9c_tmp *state;
  state = (LocalView_p2r6_b04_00_0012ca9c_tmp *) FUN_948d_0012ca28(value, value2, frame.slot_20);
  if (state != 0)
  {
    state = (LocalView_p2r6_b04_00_0012ca9c_tmp *) FUN_f5f9_001323fc();
    temp_ptr = FUN_00133d90(state->u32_1f0, frame.slot_18);
    FUN_440f_00378830(value3, temp_ptr, value4);
  }
  return;
}
