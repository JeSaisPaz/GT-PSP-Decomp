/* GT PSP EBOOT 0x00205274 - leaf helper */
#include "g2m_b08.h"
void fn_str_mcolorface_00205274(u32 *object, u32 value2, s32 value3, Arg3Object_aabac8 *object4)
{
  Frame_00205274 frame;
  s32 state;
  LocalView_g2m_b08_00205274_ptr *object_ptr;
  s32 *aux_ptr;
  (void) value2;
  if (value3 == 0)
  {
    aux_ptr = &frame.slot_34;
    FUN_00204228(&frame.slot_34, value2);
    if (frame.slot_34 == 0)
    {
      FUN_00257b7c(gen_str_004a50c0);
    }
    FUN_00204384(&frame.slot_30, frame.slot_34);
    FUN_002692d4(frame.slot_2c, &frame.slot_30);
    if (object != frame.slot_2c)
    {
      FUN_00257ad8(object, frame.slot_2c[0]);
    }
    FUN_002579ec(frame.slot_2c);
    if (((GT_LOAD_P(u8, frame.slot_30) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_30) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_30) + (-0xc), frame.slot_3f);
    }
  }
  else
  {
    if (value3 != 1)
    {
      return;
    }
    aux_ptr = &frame.slot_38;
    FUN_00204228(&frame.slot_38, value2);
    if (frame.slot_38 == 0)
    {
      FUN_00257b7c(gen_str_004a50c0);
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00205274_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00205274_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a50b8);
      state = gen_data_00000000;
    }
    else
    {
      state = object_ptr->s32_0;
    }
    GT_LOAD_FN(Vcall_00205274_1, GT_LOAD_P(Vtable_00205274_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_3c, object_ptr);
    FUN_00203468(frame.slot_38, &frame.slot_3c);
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_40);
    }
  }
  FUN_4202_002579ec(aux_ptr);
  return;
}
