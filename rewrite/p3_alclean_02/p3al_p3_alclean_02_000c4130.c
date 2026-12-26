/* GT PSP EBOOT 0x000c4130 - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_000c4130(void *value, u32 value2)
{
  Frame_000c4130 frame;
  LocalView_p3_alclean_02_000c4130_ptr *object_ptr;
  LocalView_p3_alclean_02_000c4130_ptr2 *item_ptr;
  void *aux_ptr;
  s32 offset;
  s32 delta;
  u32 *temp_ptr;
  u32 word;
  float value_f;
  u32 state;
  void *call_ptr;
  object_ptr = FUN_002ee6f0(value2);
  frame.slot_70 = object_ptr->u32_0;
  frame.slot_6c = object_ptr->u32_4;
  frame.slot_68 = object_ptr->u32_8;
  frame.slot_64 = 0x3f800000;
  frame.slot_3c = 0xffffffff;
  frame.slot_40 = 0;
  FUN_00352a00(0);
  GT_STORE_P(frame.slot_38 , FUN_003510e0(0x280));
  FUN_00352a00(0);
  temp_ptr = GT_LOAD_P(u32, frame.slot_38);
  do
  {
    value_f = 0.0f;
    if (frame.slot_3c < 0x12)
    {
      value_f = 127.5f;
    }
    state = (u32) gt_fpu_trunc_w(value_f);
    if (2.1474836e+09f <= value_f)
    {
      state = gt_fpu_trunc_w(GenSubF(value_f, 2.1474836e+09f)) | 0x80000000;
    }
    word = 0xffffffff;
    if (state < 0x100)
    {
      word = (state << 0x18) | 0xffffff;
    }
    offset = 0;
    call_ptr = value + 0x8e4;
    item_ptr = (void *) temp_ptr;
    delta = frame.slot_40;
    do
    {
      FUN_000c3920(call_ptr, frame.slot_60);
      FUN_000c4070(&frame.slot_70, frame.slot_60);
      FUN_6c6e_003567f0(&frame.slot_50, frame.slot_60);
      item_ptr->u32_0 = word;
      offset = offset + 1;
      delta = delta + 1;
      call_ptr = ((u8 *) call_ptr) + 0xc;
      item_ptr->u32_4 = frame.slot_50;
      item_ptr->u32_8 = frame.slot_4c;
      item_ptr->u32_c = frame.slot_48;
      item_ptr = ((void *) item_ptr) + 0x10;
    }
    while (offset != 2);
    temp_ptr = (u32 *) (((u8 *) temp_ptr) + 32);
    frame.slot_3c = frame.slot_3c + 1;
    frame.slot_40 = frame.slot_40 + 2;
    value = value + 0x18;
  }
  while (frame.slot_3c != 0x13);
  FUN_003529a0();
  FUN_00352510();
  FUN_003515f8(GT_LOAD_P(u32, frame.slot_38));
  FUN_003516a0(0, 0, 0x103, 0, 3, 0);
  FUN_00351588(4, delta);
  FUN_00352940();
  return;
}
