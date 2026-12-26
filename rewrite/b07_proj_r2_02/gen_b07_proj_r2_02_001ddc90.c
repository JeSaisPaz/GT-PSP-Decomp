/* GT PSP EBOOT 0x001ddc90 - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001ddc90(Arg0Object_936d0e *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  Frame_001ddc90 frame;
  u32 result;
  u8 *cursor;
  u32 word;
  s32 *aux_ptr;
  s32 *temp_ptr;
  s32 *call_ptr;
  call_ptr = ((void *) value) + 0x20c;
  aux_ptr = ((void *) value) + 0x214;
  temp_ptr = ((void *) value) + 0x21c;
  thunk_FUN_00257a78(&frame.slot_48, call_ptr);
  thunk_FUN_00257a78(&frame.slot_44, aux_ptr);
  thunk_FUN_00257a78(frame.slot_40, temp_ptr);
  if (value2 == '\0')
  {
    if (frame.slot_48 == 0)
    {
      cursor = GT_LOAD_P(void, value->voidptr_1a4);
      goto label_1;
    }
    label_2:
    if (frame.slot_44 == 0)
    {
      cursor = GT_LOAD_P(void, value->voidptr_1a8);
      goto label_3;
    }

    label_4:
    if (frame.slot_40[0] != 0)
      goto label_5;

    cursor = GT_LOAD_P(void, value->voidptr_1ac);
  }
  else
  {
    cursor = GT_LOAD_P(void, value->voidptr_1a4);
    label_1:
    if ((*((s32 *) (cursor + (-0xc)))) == 0)
    {
      thunk_FUN_00257ab8(&frame.slot_50, gen_arrs32_004f2ed8);
      FUN_00257ad8(&frame.slot_48, frame.slot_50);
      FUN_002579ec(&frame.slot_50);
    }
    else
    {
      result = FUN_192f_001b94dc(value);
      word = value->u32_1b0;
      fn_str_colorbuffer_001a10a0(&frame.slot_4c, result, &value->s32_1a4, (word & 0xf) >> 3, (word & 7) >> 2, (word & 3) >> 1);
      FUN_00257ad8(&frame.slot_48, frame.slot_4c);
      FUN_002579ec(&frame.slot_4c);
    }

    if (value2 == '\0')
      goto label_2;
    cursor = GT_LOAD_P(void, value->voidptr_1a8);
    label_3:
    if ((*((s32 *) (cursor + (-0xc)))) == 0)
    {
      thunk_FUN_00257ab8(&frame.slot_58, gen_arrs32_004f2ed8);
      FUN_00257ad8(&frame.slot_44, frame.slot_58);
      FUN_002579ec(&frame.slot_58);
    }
    else
    {
      result = FUN_192f_001b94dc(value);
      word = value->u32_1b0;
      fn_str_colorbuffer_001a10a0(&frame.slot_54, result, &value->s32_1a8, (word & 0xf) >> 3, (word & 7) >> 2, (word & 3) >> 1);
      FUN_00257ad8(&frame.slot_44, frame.slot_54);
      FUN_002579ec(&frame.slot_54);
    }

    if (value2 == '\0')
      goto label_4;
    cursor = GT_LOAD_P(void, value->voidptr_1ac);
  }
  if ((*((s32 *) (cursor + (-0xc)))) == 0)
  {
    thunk_FUN_00257ab8(&frame.slot_60, gen_arrs32_004f2ed8);
    FUN_00257ad8(frame.slot_40, frame.slot_60);
    FUN_002579ec(&frame.slot_60);
  }
  else
  {
    result = FUN_192f_001b94dc(value);
    word = value->u32_1b0;
    fn_str_colorbuffer_001a10a0(&frame.slot_5c, result, &value->s32_1ac, (word & 0xf) >> 3, (word & 7) >> 2, (word & 3) >> 1);
    FUN_00257ad8(frame.slot_40, frame.slot_5c);
    FUN_002579ec(&frame.slot_5c);
  }
  label_5:
  FUN_73c9_003304e0(gen_arru8_004f15fc);

  if (call_ptr != (&frame.slot_48))
  {
    FUN_00257ad8(call_ptr, frame.slot_48);
  }
  if (aux_ptr != (&frame.slot_44))
  {
    FUN_00257ad8(aux_ptr, frame.slot_44);
  }
  if (temp_ptr != frame.slot_40)
  {
    FUN_f599_00257ad8(temp_ptr, frame.slot_40[0]);
  }
  value->u32_224 = 1;
  FUN_0033057c(gen_arru8_004f15fc);
  FUN_4202_002579ec(frame.slot_40);
  FUN_4202_002579ec(&frame.slot_44);
  return FUN_4202_002579ec(&frame.slot_48);
}
