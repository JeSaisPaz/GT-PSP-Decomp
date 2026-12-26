/* GT PSP EBOOT 0x003626e8 - leaf helper */
#include "p2_b13_01.h"
u64 gen_p2_b13_01_003626e8(u32 value, u32 value2)
{
  Frame_003626e8 frame;
  s32 state;
  s32 status;
  s32 *aux_ptr;
  u32 *temp_ptr;
  u64 result;
  u64 call_result;
  result = FUN_00363e04(value, value2);
  status = gen_data_00492698;
  if ((gen_data_00492698 != (-1)) && ((state = FUN_0036a4fc(value, value2), state == 0)))
  {
    call_result = FUN_0036a268(value, value2);
    state = FUN_0036da90((s32) call_result, (s32) (((u64) call_result) >> 0x20), gen_data_004b25d8, gen_data_004b25dc);
    if (0 < state)
    {
      frame.slot_50 = 1;
      GT_STORE_P(frame.slot_4c , gen_arru8_004b1e30);
      frame.slot_30 = 0;
      frame.slot_38 = 0;
      frame.slot_34 = 0;
      frame.slot_48 = value;
      frame.slot_44 = value2;
      frame.slot_40 = value;
      frame.slot_3c = value2;
      if ((status == 2) || ((status = FUN_0036a524(&frame.slot_50), status == 0)))
      {
        temp_ptr = FUN_00373d40();
        *temp_ptr = 0x21;
      }
      if (frame.slot_30 != 0)
      {
        aux_ptr = FUN_00373d40();
        *aux_ptr = frame.slot_30;
      }
      return (((u64) frame.slot_34) << 32) | ((u32) frame.slot_38);
    }
  }
  return result;
}
