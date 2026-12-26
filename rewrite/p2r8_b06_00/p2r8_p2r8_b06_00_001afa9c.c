/* GT PSP EBOOT 0x001afa9c - leaf helper */
#include "p2r8_b06_00.h"
s32 p2r8_p2r8_b06_00_001afa9c(Arg0Object_31f1b8 *value, Arg1Object_ca5ef5 *object2)
{
  Frame_001afa9c frame;
  u32 result;
  s32 state;
  void *cursor;
  u32 offset;
  u32 *aux_ptr;
  u32 delta;
  s32 status;
  s32 mode;
  u32 *temp_ptr;
  s32 word;
  s32 flag;
  mode = value->s32_f4;
  word = 0;
  if (mode != 0)
  {
    do
    {
      result = FUN_00277db0(mode);
      FUN_d690_00381eb8(&frame.slot_3c, result, frame.slot_3f);
      cursor = GT_LOAD_P(u8, frame.slot_3c);
      delta = *((u32 *) (GT_LOAD_P(u8, object2->ptr_0) + (-0xc)));
      frame.slot_38 = delta;
      temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc));
      offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)));
      aux_ptr = &frame.slot_34;
      if (delta <= offset)
      {
        aux_ptr = &frame.slot_38;
      }
      frame.slot_34 = offset;
      state = FUN_a961_00332170(GT_LOAD_P(u8, object2->ptr_0), GT_LOAD_P(u8, frame.slot_3c), *aux_ptr);
      status = delta - offset;
      if (state != 0)
      {
        status = state;
      }
      if (status == 0)
      {
        word = mode;
      }
      if ((temp_ptr != gen_arru32_00570fd0) && ((flag = FUN_643a_0035c804(cursor + (-4), 0xffffffff), flag < 1)))
      {
        FUN_0038142c(temp_ptr, &frame.slot_40);
      }
      mode = FUN_00164a38(mode);
    }
    while (mode != 0);
  }
  return word;
}
