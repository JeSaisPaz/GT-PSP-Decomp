/* GT PSP EBOOT 0x002990d4 - leaf helper */
#include "p3_alclean_04.h"
void *fn_str_basic_string_substr_002990d4(void *value, u32 value2, Arg2Object_9eba0d *object3, u32 value4)
{
  Frame_002990d4 frame;
  u32 offset;
  s32 state;
  u8 *cursor;
  u32 delta;
  u32 *aux_ptr;
  s32 status;
  frame.slot_40 = value4;
  thunk_FUN_236e_00257ab8(frame.slot_4c, gen_arrs32_004f2ed8);
  offset = *((u32 *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + (-0xc)));
  if (3 < ((s32) offset))
  {
    if (offset < (offset - 4))
    {
      FUN_00356edc(gen_str_004ae680);
    }
    fn_str_basic_string_basic_string_0038996c(&frame.slot_50, object3, offset - 4, 4);
    FUN_00381eb8(&frame.slot_5c, gen_arru8_004ae698, frame.slot_5e);
    cursor = GT_LOAD_P(u8, frame.slot_50);
    delta = *((u32 *) (GT_LOAD_P(u8, frame.slot_50) + (-0xc)));
    frame.slot_48 = delta;
    offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_5c) + (-0xc)));
    frame.slot_44 = offset;
    aux_ptr = &frame.slot_44;
    if (delta <= offset)
    {
      aux_ptr = &frame.slot_48;
    }
    state = FUN_a961_00332170(GT_LOAD_P(u8, frame.slot_50), GT_LOAD_P(u8, frame.slot_5c), *aux_ptr);
    status = delta - offset;
    if (state != 0)
    {
      status = state;
    }
    if ((GT_LOAD_P(u8, frame.slot_5c) + (-0xc)) != gen_arru8_00570fd0)
    {
      if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_5c) + (-4), 0xffffffff) < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_5c) + (-0xc), &frame.slot_5f);
        cursor = GT_LOAD_P(u8, frame.slot_50);
      }
      else
      {
        cursor = GT_LOAD_P(u8, frame.slot_50);
      }
    }
    if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(cursor + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(cursor + (-0xc), &frame.slot_60);
    }
    if (status == 0)
    {
      fn_str_hfilestream_002987b8(&frame.slot_54, value2, object3);
      FUN_70d5_00257ad8(frame.slot_4c, frame.slot_54);
      FUN_002579ec(&frame.slot_54);
    }
  }
  FUN_00272aa0(frame.slot_58);
  FUN_fix2835c6_002981c0(value, value2, frame.slot_4c, frame.slot_40, frame.slot_58, 0, 0);
  FUN_002579ec(frame.slot_58);
  FUN_002579ec(frame.slot_4c);
  return value;
}
