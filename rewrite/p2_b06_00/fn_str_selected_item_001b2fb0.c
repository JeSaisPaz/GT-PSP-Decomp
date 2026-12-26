/* GT PSP EBOOT 0x001b2fb0 - leaf helper */
#include "p2_b06_00.h"
u32 fn_str_selected_item_001b2fb0(Arg0Object_27bff1 *object, u32 value2)
{
  Frame_001b2fb0 frame;
  thunk_FUN_e187_00272aac(&frame.slot_44, gen_arrs32_004f2ed8);
  if ((((void *) object) + 0x12c) != (&frame.slot_44))
  {
    FUN_00257ad8(((void *) object) + 0x12c, frame.slot_44);
  }
  FUN_4202_002579ec(&frame.slot_44);
  thunk_FUN_e187_00272aac(&frame.slot_48, gen_arrs32_004f2ed8);
  if ((((void *) object) + 0x130) != (&frame.slot_48))
  {
    FUN_00257ad8(((void *) object) + 0x130, frame.slot_48);
  }
  FUN_4202_002579ec(&frame.slot_48);
  thunk_FUN_e187_00272aac(&frame.slot_4c, gen_arrs32_004f2ed8);
  if ((((void *) object) + 0x134) != (&frame.slot_4c))
  {
    FUN_00257ad8(((void *) object) + 0x134, frame.slot_4c);
  }
  FUN_4202_002579ec(&frame.slot_4c);
  FUN_de2c_001a7114(value2, 0);
  object->u8_159 = 0;
  object->u8_158 = 0;
  object->s32_120 = 0;
  object->s32_124 = 0;
  object->s32_128 = 0;
  FUN_00165160(frame.slot_40);
  FUN_00265b3c(frame.slot_50, gen_str_004a19bc);
  FUN_00277fd0(object, frame.slot_40, frame.slot_50);
  FUN_00265d68(frame.slot_50);
  if (frame.slot_40[0] != 0)
  {
    GT_LOAD_FN(Vcall_001b2fb0_1, GT_LOAD_P(Vtable_001b2fb0_object, object->ptr_0)->ptr_234)(object, value2, frame.slot_40[0]);
  }
  FUN_001fe244(object, value2);
  return FUN_4202_002579ec(frame.slot_40);
}
