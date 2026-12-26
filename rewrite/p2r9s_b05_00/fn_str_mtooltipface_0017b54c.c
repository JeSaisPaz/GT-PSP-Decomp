/* GT PSP EBOOT 0x0017b54c - leaf helper */
#include "p2r9s_b05_00.h"
u32 fn_str_mtooltipface_0017b54c(u32 value, u32 value2, u32 value3, Arg3Object_d26575 *object4)
{
  Frame_0017b54c frame;
  s32 state;
  u32 *aux_ptr;
  (void) value;
  (void) value2;
  (void) value3;
  if (object4->s32_0 == 0)
  {
    FUN_0670_0017a844(frame.slot_30, value2);
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
    }
    GT_STORE_P(frame.slot_34 , (void *) gen_arru8_00570fdc);
    FUN_0017b1d8(frame.slot_30[0], &frame.slot_34);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_34) + (-0xc));
    if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_34) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(aux_ptr, frame.slot_3f);
    }
    return FUN_4202_002579ec(frame.slot_30);
  }
  else
  {
    FUN_0670_0017a844(&frame.slot_38, value2);
    if (frame.slot_38 == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      object4 = (void *) GT_LOAD_P(void, object4->voidptr_0);
    }
    else
    {
      object4 = (void *) GT_LOAD_P(void, object4->voidptr_0);
    }
    if (object4 == 0)
    {
      FUN_00257b7c(gen_str_0049f390);
      state = 0;
    }
    else
    {
      state = object4->s32_0;
    }
    GT_LOAD_FN(Vcall_0017b54c_1, GT_LOAD_P(Vtable_0017b54c_object4, object4->ptr_0)->ptr_c)(&frame.slot_3c, object4);
    FUN_650c_0017b1d8(frame.slot_38, &frame.slot_3c);
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_40);
    }
    return FUN_4202_002579ec(&frame.slot_38);
  }
}
