/* GT PSP EBOOT 0x0026e4b4 - leaf helper */
#include "g2m_b09.h"
u32 gen_g2m_b09_0026e4b4(u32 *object, void *object2)
{
  Frame_0026e4b4 frame;
  s32 state;
  FUN_1eba_0026de70(&frame.slot_2c, object2);
  if (GT_LOAD_P(LocalView_g2m_b09_0026e4b4_obj1, frame.slot_2c) == 0)
  {
    FUN_00257b7c(gen_str_004aca94);
  }
  GT_LOAD_FN(Vcall_0026e4b4_1, GT_LOAD_P(Vtable_0026e4b4_obj1, GT_LOAD_P(LocalView_g2m_b09_0026e4b4_obj1, frame.slot_2c)->ptr_0)->ptr_108)(&frame.slot_28, GT_LOAD_P(LocalView_g2m_b09_0026e4b4_obj1, frame.slot_2c));
  FUN_002692d4(&frame.slot_24, &frame.slot_28);
  if (object != (&frame.slot_24))
  {
    FUN_70d5_00257ad8(object, frame.slot_24);
  }
  FUN_002579ec(&frame.slot_24);
  if (((GT_LOAD_P(u8, frame.slot_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), frame.slot_30);
  }
  return FUN_002579ec(&frame.slot_2c);
}
