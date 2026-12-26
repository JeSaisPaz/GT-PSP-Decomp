/* GT PSP EBOOT 0x001820d4 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001820d4(Arg0Object_ed1027 *object, Arg1Object_ca5ef5 *object2, u32 value3)
{
  Frame_001820d4 frame;
  s32 state;
  u32 offset;
  u32 delta;
  u32 *aux_ptr;
  s32 status;
  s32 mode;
  FUN_00384f44(&frame.slot_2c, ((void *) object) + 0x30);
  delta = *((u32 *) (GT_LOAD_P(u8, object2->ptr_0) + (-0xc)));
  frame.slot_28 = delta;
  offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_2c) + (-0xc)));
  aux_ptr = &frame.slot_24;
  if (delta <= offset)
  {
    aux_ptr = &frame.slot_28;
  }
  frame.slot_24 = offset;
  state = FUN_a961_00332170(GT_LOAD_P(u8, object2->ptr_0), GT_LOAD_P(u8, frame.slot_2c), *aux_ptr);
  status = delta - offset;
  if (state != 0)
  {
    status = state;
  }
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((mode = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), mode < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
  }
  if (status == 0)
  {
    GT_LOAD_FN(Vcall_001820d4_1, GT_LOAD_P(Vtable_001820d4_object, object->ptr_0)->ptr_8)(object, value3);
  }
  return (u8) (status == 0);
}
