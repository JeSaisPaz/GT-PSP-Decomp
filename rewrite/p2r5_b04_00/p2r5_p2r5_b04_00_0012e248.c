/* GT PSP EBOOT 0x0012e248 - leaf helper */
#include "p2r5_b04_00.h"
u32 p2r5_p2r5_b04_00_0012e248(u32 value1)
{
  Frame_0012e248 frame;
  u32 result;
  u32 call_result;
  LocalView_p2r5_b04_00_0012e248_tmp3 *aux_ptr;
  LocalView_p2r5_b04_00_0012e248_tmp3 *state;
  result = FUN_f5f9_c0bf_001323fc();
  result = FUN_00132578(result, ((u64) *((u32 *) gt_ptr_from_u32(value1 + 0x14)) << 32) | *((u32 *) gt_ptr_from_u32(value1 + 0x10)));
  call_result = FUN_f5f9_c0bf_001323fc();
  state = (LocalView_p2r5_b04_00_0012e248_tmp3 *) FUN_00132544(call_result, result, 0x22, frame.slot_30);
  result = 0;
  if (state != 0)
  {
    state = (LocalView_p2r5_b04_00_0012e248_tmp3 *) FUN_d37f_001323fc();
    result = FUN_02d4_00133d90(state->u32_1ec, frame.slot_2c);
  }
  return result;
}
