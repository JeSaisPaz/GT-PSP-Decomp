/* GT PSP EBOOT 0x001320c8 - leaf helper */
#include "p2r5_b04_00.h"
u8 *p2r5_p2r5_b04_00_001320c8(void *value)
{
  Frame_001320c8 frame;
  u32 result;
  u32 call_result;
  LocalView_p2r5_b04_00_001320c8_tmp3 *aux_ptr;
  u8 *temp_ptr;
  u32 out_value;
  LocalView_p2r5_b04_00_001320c8_tmp3 *state;
  result = FUN_f5f9_c0bf_001323fc();
  out_value = FUN_00132578(result, FUN_0012e558(value));
  call_result = FUN_f5f9_c0bf_001323fc();
  state = (LocalView_p2r5_b04_00_001320c8_tmp3 *) FUN_00132544(call_result, out_value, 0x27, frame.slot_20);
  temp_ptr = (void *) gen_arru8_00487264;
  if (state != 0)
  {
    state = (LocalView_p2r5_b04_00_001320c8_tmp3 *) FUN_d37f_001323fc();
    temp_ptr = FUN_00133d90(state->u32_1f0, frame.slot_1c);
  }
  return temp_ptr;
}
