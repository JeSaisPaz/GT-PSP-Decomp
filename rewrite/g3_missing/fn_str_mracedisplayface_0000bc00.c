/* GT PSP EBOOT 0x0000bc00 - leaf helper */
#include "g3_missing.h"
void fn_str_mracedisplayface_0000bc00(u32 value, u32 value2, s32 value3, Arg3Object_4eefff *object4)
{
  Frame_0000bc00 frame;
  s32 state;
  LocalView_g3_missing_0000bc00_ptr *object_ptr;
  u32 result;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_0000b0c0(frame.slot_18, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(LocalView_g3_missing_NestedView_0000bc00_1, frame.slot_18[0]) == 0)
    {
      FUN_00257b7c(gen_str_004946f4);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_0000bc00_ptr, object4->ptr_0);
    result = GT_LOAD_P(LocalView_g3_missing_NestedView_0000bc00_1, frame.slot_18[0])->u32_e8;
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004946dc);
    }
    GT_LOAD_FN(Vcall_0000bc00_1, GT_LOAD_P(Vtable_0000bc00_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_1c, object_ptr);
    FUN_00009e48(result, GT_LOAD_P(u8, frame.slot_1c));
    if (((GT_LOAD_P(u8, frame.slot_1c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c) + (-0xc), frame.slot_20);
    }
    FUN_002579ec(frame.slot_18);
  }
  return;
}
