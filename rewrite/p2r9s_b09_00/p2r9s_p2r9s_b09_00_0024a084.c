/* GT PSP EBOOT 0x0024a084 - leaf helper */
#include "p2r9s_b09_00.h"
s32 p2r9s_p2r9s_b09_00_0024a084(Arg0Object_34645f *value, u32 value2, s32 value3)
{
  Frame_0024a084 frame;
  s32 offset;
  s32 state;
  s32 status;
  void *aux_ptr;
  u64 result;
  if (value3 < 1)
  {
    offset = 0;
  }
  else
  {
    frame.slot_50 = value2;
    state = FUN_00249f6c(&frame.slot_50, &frame.slot_4c);
    offset = frame.slot_4c;
    if (state != 0)
    {
      do
      {
        status = FUN_00249f6c(&frame.slot_50, &frame.slot_48);
        GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a084_1, value->ptr_20)->s32_70 = status;
        offset = offset + frame.slot_48;
        aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a084_1, value->ptr_20);
        result = FUN_0024b5c0(state);
        GenStoreLE(&frame.slot_44, 0, 6, (u64) result);
        GenStoreLE(&frame.slot_30, 0, 6, (u64) result);
        state = FUN_0024b3cc(aux_ptr, frame.slot_44, value->u8_24);
        if (state != 0)
        {
          offset = -1;
          goto label_1;
        }
        frame.slot_4c = frame.slot_48;
        state = status;
      }
      while (status != 0);
    }
    GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a084_1, value->ptr_20)->s32_70 = 0;
  }
  label_1:
  return offset;

}
