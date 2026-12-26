/* GT PSP EBOOT 0x00295cb0 - leaf helper */
#include "p2r4_b10_00.h"
s32 gen_p2r4_b10_00_00295cb0(Arg0Object_e6c0eb *value, void *value2, s32 value3, s32 value4)
{
  Frame_00295cb0 frame;
  u8 word;
  s32 *aux_ptr;
  s32 state;
  s32 status;
  u8 *temp_ptr;
  s32 offset;
  Vtable_00295cb0_tmp *object_ptr;
  status = value4 + value3;
  if (value4 < 0)
  {
    status = (value->s32_18 - value->s32_14) >> 2;
  }
  if (value3 < status)
  {
    offset = value3 << 2;
    do
    {
      FUN_00272aa0(&frame.slot_40);
      thunk_FUN_422e_00272abc(frame.slot_3c, value2);
      thunk_FUN_422e_00272abc(frame.slot_38, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_14)) + offset));
      FUN_0027458c(&frame.slot_40, gen_arrs32_004f2fc0, 2, frame.slot_3c);
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r4_b10_00_00295cb0_obj1, frame.slot_40);
      if (GT_LOAD_P(LocalView_p2r4_b10_00_00295cb0_obj1, frame.slot_40) == 0)
      {
        FUN_00257b7c(gen_str_004ae328);
      }
      object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r4_b10_00_00295cb0_obj1, frame.slot_40)))[0]);
      state = GT_LOAD_FN(Vcall_00295cb0_1, object_ptr->ptr_30)(aux_ptr);
      if (state != 0)
      {
        temp_ptr = frame.slot_38;
        do
        {
          FUN_002579ec(temp_ptr);
          word = temp_ptr != frame.slot_3c;
          temp_ptr = temp_ptr + (-4);
        }
        while (word);
        FUN_002579ec(&frame.slot_40);
        return value3;
      }
      for (temp_ptr = frame.slot_38; FUN_73c9_002579ec(temp_ptr), temp_ptr != frame.slot_3c; temp_ptr = temp_ptr + (-4))
      {
      }

      value3 = value3 + 1;
      FUN_002579ec(&frame.slot_40);
      offset = offset + 4;
    }
    while (value3 != status);
  }
  return -1;
}
