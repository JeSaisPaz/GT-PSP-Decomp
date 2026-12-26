/* GT PSP EBOOT 0x001d7fc8 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d7fc8(u32 value)
{
  Frame_001d7fc8 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  LocalView_b07_proj_r2_01_001d7fc8_ptr *object_ptr;
  s32 state;
  u32 result;
  u32 *aux_ptr;
  u64 call_result;
  FUN_5ca4_00167f44(value);
  object_ptr = FUN_00402438(0);
  call_result = (((u64) frame.slot_2c) << 32) | ((u32) frame.slot_48);
  if (object_ptr != 0)
  {
    result = object_ptr->u32_0;
    while (1)
    {
      frame.slot_2c = (u32) (((u64) call_result) >> 0x20);
      frame.slot_48 = (u32) call_result;
      FUN_d690_00381eb8(&frame.slot_4c, result, frame.slot_4e);
      FUN_00384f44(&frame.slot_40, &frame.slot_4c);
      GT_STORE_P(frame.slot_3c , object_ptr);
      call_result = FUN_003e5d90(value, &frame.slot_40);
      frame.slot_48 = (u32) call_result;
      aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_40) + (-0xc));
      frame.slot_2c = (((u32) frame.slot_2c) & 4294967040u) | ((((u32) ((u8) (((u64) call_result) >> 0x20))) & 255) << 0);
      frame.slot_44 = (u8) frame.slot_2c;
      frame.slot_30 = frame.slot_48;
      if (aux_ptr != gen_arru32_00570fd0)
      {
        frame.slot_2c = (s32) (((u64) call_result) >> 0x20);
        state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_40) + (-4), 0xffffffff);
        call_result = (((u64) frame.slot_2c) << 32) | ((u32) frame.slot_48);
        if (state < 1)
        {
          FUN_0038142c(aux_ptr, &frame.slot_4f);
          call_result = (((u64) frame.slot_2c) << 32) | ((u32) frame.slot_48);
        }
      }
      frame.slot_2c = (u32) (((u64) call_result) >> 0x20);
      frame.slot_48 = (u32) call_result;
      aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_4c) + (-0xc));
      if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_4c) + (-4), 0xffffffff), call_result = (((u64) frame.slot_2c) << 32) | ((u32) frame.slot_48), state < 1)))
      {
        FUN_0038142c(aux_ptr, &frame.slot_50);
        call_result = (((u64) frame.slot_2c) << 32) | ((u32) frame.slot_48);
      }
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d7fc8_ptr, object_ptr->ptr_c);
      if (object_ptr == 0)
        break;
      result = object_ptr->u32_0;
    }

  }
  return;
}
