/* GT PSP EBOOT 0x00176d70 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mmanager_00176d70(u32 *object, u32 value2, s32 value3, Arg3Object_b7efe3 *object4)
{
  Frame_00176d70 frame;
  s32 state;
  void *aux_ptr;
  LocalView_p2r2_b05_00_00176d70_ptr *object_ptr;
  (void) value2;
  if (0 < value3)
  {
    FUN_001c5c34(&frame.slot_34);
    if (frame.slot_34 == 0)
    {
      FUN_00257b7c(gen_str_0049f268);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176d70_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176d70_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00176d70_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_00176d70_1, GT_LOAD_P(Vtable_00176d70_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_38, object_ptr);
    FUN_001c1700(frame.slot_30, frame.slot_34, &frame.slot_38);
    if (((GT_LOAD_P(u8, frame.slot_38) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_38) + (-0xc), frame.slot_3f);
    }
    FUN_4202_002579ec(&frame.slot_34);
    if ((*((s32 *) (GT_LOAD_P(u8, frame.slot_30[0]) + (-0xc)))) != 0)
    {
      aux_ptr = FUN_003275e0(*((s32 *) (GT_LOAD_P(u8, frame.slot_30[0]) + (-0xc))));
      FUN_8369_00375a88(aux_ptr, GT_LOAD_P(u8, frame.slot_30[0]), *((u32 *) (GT_LOAD_P(u8, frame.slot_30[0]) + (-0xc))));
      FUN_00240d9c(&frame.slot_3c, aux_ptr, *((u32 *) (GT_LOAD_P(u8, frame.slot_30[0]) + (-0xc))), 1);
      if (object != (&frame.slot_3c))
      {
        FUN_00257ad8(object, frame.slot_3c);
      }
      FUN_002579ec(&frame.slot_3c);
    }
    if (((GT_LOAD_P(u8, frame.slot_30[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_30[0]) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_30[0]) + (-0xc), &frame.slot_40);
    }
  }
  return;
}
