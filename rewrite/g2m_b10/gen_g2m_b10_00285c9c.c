/* GT PSP EBOOT 0x00285c9c - leaf helper */
#include "g2m_b10.h"
void gen_g2m_b10_00285c9c(u32 *object, Arg1Object_43a6d2 *object2)
{
  Frame_00285c9c frame;
  s32 state;
  LocalView_g2m_b10_00285c9c_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b10_00285c9c_ptr, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004adad4);
  }
  GT_LOAD_FN(Vcall_00285c9c_1, GT_LOAD_P(Vtable_00285c9c_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
  FUN_002692d4(frame.slot_28, &frame.slot_2c);
  if (object != frame.slot_28)
  {
    FUN_00257ad8(object, frame.slot_28[0]);
  }
  FUN_002579ec(frame.slot_28);
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
  }
  return;
}
