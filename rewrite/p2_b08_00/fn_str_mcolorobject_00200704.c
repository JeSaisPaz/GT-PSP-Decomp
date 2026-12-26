/* GT PSP EBOOT 0x00200704 - leaf helper */
#include "p2_b08_00.h"
u32 fn_str_mcolorobject_00200704(u32 *object, u32 value2, s32 value3, Arg3Object_d36071 *object4)
{
  Frame_00200704 frame;
  s32 state;
  u32 result;
  LocalView_p2_b08_00_00200704_ptr *object_ptr;
  (void) value2;
  FUN_1eba_001ffe58(&frame.slot_44, gt_ptr_from_u32(value2));
  if (value3 == 0)
  {
    if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200704_1, frame.slot_44) == 0)
    {
      FUN_00257b7c(gen_str_004a4d40);
      result = 0x3c11004e;
    }
    else
    {
      result = GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200704_1, frame.slot_44)->u32_30;
    }
    FUN_00281b1c(&frame.slot_48, result);
    if (object != (&frame.slot_48))
    {
      FUN_00257ad8(object, frame.slot_48);
    }
    FUN_002579ec(&frame.slot_48);
  }
  else
    if (value3 == 1)
  {
    if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200704_1, frame.slot_44) == 0)
    {
      FUN_00257b7c(gen_str_004a4d40);
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_00200704_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_00200704_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4d38);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00200704_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_00200704_1, GT_LOAD_P(Vtable_00200704_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_001f5ed4(&frame.slot_4c, result);
    FUN_002070cc(frame.slot_40, &frame.slot_4c);
    if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200704_1, frame.slot_44)) + 0x20)) != frame.slot_40)
    {
      FUN_001601c4((LocalView_p2_b08_00_NestedView_00200704_1 *) (((u8 *) GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200704_1, frame.slot_44)) + 0x20), frame.slot_40);
      GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200704_1, frame.slot_44)->u32_30 = frame.slot_30;
    }
    if (((GT_LOAD_P(u8, frame.slot_4c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_4c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_4c) + (-0xc), frame.slot_50);
    }
  }
  return FUN_002579ec(&frame.slot_44);
}
