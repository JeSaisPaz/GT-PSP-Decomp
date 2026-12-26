/* GT PSP EBOOT 0x0010d79c - leaf helper */
#include "p2r3_b04_00.h"
u32 fn_str_carsound_0010d79c(void)
{
  Frame_0010d79c frame;
  s8 state;
  u32 word;
  s8 *aux_ptr;
  u8 value;
  s32 offset;
  u8 data_word;
  LocalView_p2r3_b04_00_0010d79c_ptr2 *object_ptr;
  LocalView_p2r3_b04_00_0010d79c_ptr3 *item_ptr;
  s32 delta;
  u32 *cursor;
  s32 distance;
  s32 stride;
  u32 result;
  u64 call_result;
  FUN_0010c6a4(0);
  FUN_00111714();
  FUN_0029ba9c(&frame.slot_48, gen_str_0049d940);
  thunk_FUN_00257ab8(&frame.slot_44, gen_arrs32_004f2ed8);
  if (frame.slot_48 != 0)
  {
    FUN_002783a4(&frame.slot_4c, &frame.slot_48);
    FUN_56a5_00257ad8(&frame.slot_44, frame.slot_4c);
    distance = frame.slot_44;
    FUN_002579ec(&frame.slot_4c);
    if (distance != 0)
    {
      FUN_00272aa0(&frame.slot_40);
      if (frame.slot_44 == 0)
      {
        FUN_00257b7c(gen_str_0049d94c);
      }
      FUN_00265b3c(frame.slot_50, gen_str_0049d954);
      FUN_fix50d0ed_00277fd0(gt_ptr_from_u32(frame.slot_44), &frame.slot_40, frame.slot_50);
      FUN_00265d68(frame.slot_50);
      if (frame.slot_40 != 0)
      {
        FUN_6c6e_00294674(&frame.slot_3c, &frame.slot_40);
        cursor = gen_arru32_004edb14;
        distance = 0;
        do
        {
          FUN_00294674(frame.slot_38, GT_LOAD_P(LocalView_p2r3_b04_00_NestedView_0010d79c_1, frame.slot_3c)->s32_14 + distance);
          distance = distance + 4;
          object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r3_b04_00_NestedView_0010d79c_4, GT_LOAD_P(LocalView_p2r3_b04_00_0010d79c_ptr2, frame.slot_38[0])->ptr_14)->voidptr_0);
          if (object_ptr == 0)
          {
            FUN_00257b7c(gen_str_0049d92c);
          }
          result = gt_fpu_bits(GT_LOAD_FN(Vcall_0010d79c_1, GT_LOAD_P(Vtable_0010d79c_ptr2, object_ptr->ptr_0)->ptr_54)(object_ptr));
          cursor[-1] = result;
          object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r3_b04_00_NestedView_0010d79c_4, GT_LOAD_P(LocalView_p2r3_b04_00_0010d79c_ptr2, frame.slot_38[0])->ptr_14)->voidptr_4);
          if (object_ptr == 0)
          {
            FUN_00257b7c(gen_str_0049d92c);
          }
          result = gt_fpu_bits(GT_LOAD_FN(Vcall_0010d79c_1, GT_LOAD_P(Vtable_0010d79c_ptr2, object_ptr->ptr_0)->ptr_54)(object_ptr));
          *cursor = result;
          FUN_002579ec(frame.slot_38);
          cursor = (u32 *) (((u8 *) cursor) + 8);
        }
        while (distance != 0x10);
        FUN_002579ec(&frame.slot_3c);
      }
      FUN_4202_002579ec(&frame.slot_40);
    }
  }
  stride = 0;
  distance = 0;
  do
  {
    delta = 0;
    item_ptr = (LocalView_p2r3_b04_00_0010d79c_ptr3 *) (gen_arru8_004e6190 + distance);
    do
    {
      call_result = FUN_00318e38(item_ptr);
      data_word = 0;
      offset = 0;
      item_ptr->u64_10 = call_result;
      aux_ptr = ((void *) item_ptr) + 0x69;
      do
      {
        state = *aux_ptr;
        word = 7 - offset;
        offset = offset + 1;
        aux_ptr = (void *) (((u8 *) aux_ptr) + 0x4c);
        value = 0;
        if (state != '\0')
        {
          value = (u8) (1 << (word & 0x1f));
        }
        data_word = value | data_word;
      }
      while (offset != 8);
      delta = delta + 1;
      item_ptr->u8_281 = data_word;
      item_ptr = ((void *) item_ptr) + 0x288;
    }
    while (delta != 3);
    stride = stride + 1;
    distance = distance + 0x798;
  }
  while (stride != 0x10);
  gen_u8_004edba1 = 1;
  FUN_4202_002579ec(&frame.slot_44);
  return FUN_4202_002579ec(&frame.slot_48);
}
