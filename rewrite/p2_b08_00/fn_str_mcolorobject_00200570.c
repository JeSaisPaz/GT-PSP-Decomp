/* GT PSP EBOOT 0x00200570 - leaf helper */
#include "p2_b08_00.h"
u32 fn_str_mcolorobject_00200570(u32 *object, u32 value2, s32 value3, Arg3Object_f577fd *object4)
{
  Frame_00200570 frame;
  s32 state;
  LocalView_p2_b08_00_00200570_ptr *object_ptr;
  (void) value2;
  FUN_1eba_001ffe58(frame.slot_50, gt_ptr_from_u32(value2));
  if (value3 == 0)
  {
    if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200570_1, frame.slot_50[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a4d40);
    }
    FUN_00206d70(&frame.slot_58, (LocalView_p2_b08_00_NestedView_00200570_1 *) (((u8 *) GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200570_1, frame.slot_50[0])) + 0x20));
    FUN_002692d4(&frame.slot_54, &frame.slot_58);
    if (object != (&frame.slot_54))
    {
      FUN_00257ad8(object, frame.slot_54);
    }
    FUN_002579ec(&frame.slot_54);
    if (((GT_LOAD_P(u8, frame.slot_58) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_58) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_58) + (-0xc), frame.slot_5f);
    }
  }
  else
    if (value3 == 1)
  {
    if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200570_1, frame.slot_50[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a4d40);
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_00200570_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_00200570_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4d38);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00200570_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_00200570_1, GT_LOAD_P(Vtable_00200570_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_5c, object_ptr);
    FUN_002070cc(frame.slot_40, &frame.slot_5c);
    if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200570_1, frame.slot_50[0])) + 0x20)) != frame.slot_40)
    {
      FUN_001601c4((LocalView_p2_b08_00_NestedView_00200570_1 *) (((u8 *) GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200570_1, frame.slot_50[0])) + 0x20), frame.slot_40);
      GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200570_1, frame.slot_50[0])->u32_30 = frame.slot_30;
    }
    if (((GT_LOAD_P(u8, frame.slot_5c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_5c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_5c) + (-0xc), &frame.slot_60);
    }
  }
  return FUN_002579ec(frame.slot_50);
}
