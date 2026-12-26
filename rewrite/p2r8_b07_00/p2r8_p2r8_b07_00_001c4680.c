/* GT PSP EBOOT 0x001c4680 - leaf helper */
#include "p2r8_b07_00.h"
void p2r8_p2r8_b07_00_001c4680(Arg0Object_004137 *value, u32 value2, void *value3)
{
  Frame_001c4680 frame;
  LocalView_p2r8_b07_00_001c4680_tmp *object_ptr;
  void *aux_ptr;
  u32 *temp_ptr;
  void *call_ptr;
  void *cursor;
  cursor = GT_LOAD_P(void, value->voidptr_2c);
  call_ptr = cursor + 0x18;
  frame.slot_30[0] = value2;
  object_ptr = FUN_003fc9cc(call_ptr, frame.slot_30);
  if (((cursor + 0x1c) == object_ptr) || (frame.slot_30[0] < object_ptr->u32_10))
  {
    GT_STORE_P(frame.slot_3c , (void *) gen_arru8_00570fdc);
    frame.slot_38 = frame.slot_30[0];
    FUN_00384f44(&frame.slot_34, &frame.slot_3c);
    object_ptr = FUN_003fd54c(call_ptr, object_ptr, &frame.slot_38);
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_34), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_34) + (-0xc), frame.slot_3f);
    }
    temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_3c), gen_arru32_00570fd0))
    {
      FUN_0038142c(temp_ptr, &frame.slot_40);
    }
  }
  FUN_003815e0(((void *) object_ptr) + 0x14, value3);
  return;
}
