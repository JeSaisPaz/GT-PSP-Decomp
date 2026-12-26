/* GT PSP EBOOT 0x00269b54 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_00269b54(Arg0Object_ccd31d *value, u32 *object2, u32 value3, Arg3Object_bbcfd4 *object4)
{
  Frame_00269b54 frame;
  u32 state;
  s32 status;
  u32 *aux_ptr;
  LocalView_p2_b09_00_00269b54_ptr2 *object_ptr;
  u32 offset;
  u32 delta;
  (void) value3;
  object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00269b54_ptr2, object4->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ac6b8);
  }
  GT_LOAD_FN(Vcall_00269b54_1, GT_LOAD_P(Vtable_00269b54_ptr2, object_ptr->ptr_0)->ptr_c)(&frame.slot_3c, object_ptr);
  offset = *((u32 *) (GT_LOAD_P(u8, value->ptr_14) + (-0xc)));
  frame.slot_34 = offset;
  delta = *((u32 *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc)));
  aux_ptr = frame.slot_30;
  if (offset <= delta)
  {
    aux_ptr = &frame.slot_34;
  }
  frame.slot_30[0] = delta;
  state = FUN_a961_00332170(GT_LOAD_P(u8, value->ptr_14), GT_LOAD_P(u8, frame.slot_3c), *aux_ptr);
  offset = offset - delta;
  if (state != 0)
  {
    offset = state;
  }
  FUN_00293a6c(&frame.slot_38, (~offset) >> 0x1f);
  if (object2 != (&frame.slot_38))
  {
    FUN_00257ad8(object2, frame.slot_38);
  }
  FUN_002579ec(&frame.slot_38);
  if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), status < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), frame.slot_40);
  }
  return;
}
