/* GT PSP EBOOT 0x00183f4c - leaf helper */
#include "p2r9_b06_00.h"
void p2r9_p2r9_b06_00_00183f4c(Arg0Object_402260 *value, u32 value2)
{
  Frame_00183f4c frame;
  u8 result;
  s32 state;
  u8 *cursor;
  u32 offset;
  u32 delta;
  u32 *aux_ptr;
  u8 *temp_ptr;
  u32 *call_ptr;
  s32 status;
  s32 mode;
  FUN_00384f44(&frame.slot_38, ((void *) value) + 4);
  FUN_00381eb8(&frame.slot_3c, gen_str_0049f960, &frame.slot_3d);
  cursor = GT_LOAD_P(u8, frame.slot_38);
  delta = *((u32 *) (GT_LOAD_P(u8, frame.slot_38) + (-0xc)));
  frame.slot_34 = delta;
  offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)));
  frame.slot_30 = offset;
  aux_ptr = &frame.slot_30;
  if (delta <= offset)
  {
    aux_ptr = &frame.slot_34;
  }
  state = FUN_a961_00332170(GT_LOAD_P(u8, frame.slot_38), GT_LOAD_P(u8, frame.slot_3c), *aux_ptr);
  status = delta - offset;
  if (state != 0)
  {
    status = state;
  }
  if ((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0)
  {
    if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff) < 1)
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_3e);
      cursor = GT_LOAD_P(u8, frame.slot_38);
    }
    else
    {
      cursor = GT_LOAD_P(u8, frame.slot_38);
    }
  }
  if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((mode = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff), mode < 1)))
  {
    FUN_0038142c(cursor + (-0xc), &frame.slot_3f);
  }
  if (status == 0)
  {
    GT_STORE_P(frame.slot_2c[0] , (void *) gen_arru8_00570fdc);
    FUN_00183a74(value2, frame.slot_2c);
    cursor = FUN_dcd8_00183a74(value2, frame.slot_2c);
    if (cursor == ((void *) 0x101))
    {
      temp_ptr = GT_LOAD_P(void, value->voidptr_c);
      result = FUN_00181d38(GT_LOAD_P(u8, frame.slot_2c[0]));
      *temp_ptr = result;
    }
    FUN_0018282c(value2, 1);
    call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_2c[0]), gen_arru32_00570fd0))
    {
      FUN_0038142c(call_ptr, &frame.slot_40);
    }
  }
  return;
}
