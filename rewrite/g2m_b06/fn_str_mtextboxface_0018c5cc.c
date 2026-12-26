/* GT PSP EBOOT 0x0018c5cc - leaf helper */
#include "g2m_b06.h"
void fn_str_mtextboxface_0018c5cc(u32 *object, u32 value2, s32 value3, Arg3Object_c7aa2b *object4)
{
  Frame_0018c5cc frame;
  s32 state;
  LocalView_g2m_b06_0018c5cc_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_0018a170(&frame.slot_34, value2);
    if (frame.slot_34 == 0)
    {
      FUN_00257b7c(gen_str_0049fcb8);
    }
    FUN_002692d4(frame.slot_30, frame.slot_34 + 0x160);
    if (object != frame.slot_30)
    {
      FUN_00257ad8(object, frame.slot_30[0]);
    }
    FUN_002579ec(frame.slot_30);
    FUN_4202_002579ec(&frame.slot_34);
  }
  else
    if (value3 == 1)
  {
    FUN_0018a170(&frame.slot_38, value2);
    if (GT_LOAD_P(LocalView_g2m_b06_NestedView_0018c5cc_1, frame.slot_38) == 0)
    {
      FUN_00257b7c(gen_str_0049fcb8);
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b06_0018c5cc_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b06_0018c5cc_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049fc7c);
      state = gen_data_00000000;
    }
    else
    {
      state = object_ptr->s32_0;
    }
    GT_LOAD_FN(Vcall_0018c5cc_1, GT_LOAD_P(Vtable_0018c5cc_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_3c, object_ptr);
    FUN_003815e0((LocalView_g2m_b06_NestedView_0018c5cc_1 *) (((u8 *) GT_LOAD_P(LocalView_g2m_b06_NestedView_0018c5cc_1, frame.slot_38)) + 0x160), &frame.slot_3c);
    GT_LOAD_P(LocalView_g2m_b06_NestedView_0018c5cc_1, frame.slot_38)->u8_1f4 = 1;
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), frame.slot_40);
    }
    FUN_002579ec(&frame.slot_38);
  }
  return;
}
