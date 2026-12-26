/* GT PSP EBOOT 0x00281320 - leaf helper */
#include "p2_b10_00.h"
u32 fn_str_hiterator_00281320(u32 *object, void *object2)
{
  Frame_00281320 frame;
  s32 state;
  FUN_00281048(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_p2_b10_00_NestedView_00281320_1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_004ad810);
  }
  state = GT_LOAD_FN(Vcall_00281320_1, GT_LOAD_P(Vtable_00281320_obj1, ((LocalView_p2_b10_00_00281320_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b10_00_NestedView_00281320_1, frame.slot_20)->voidptr_14))->ptr_0)->ptr_8)(((LocalView_p2_b10_00_00281320_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b10_00_NestedView_00281320_1, frame.slot_20)->voidptr_14)));
  if (state != 0)
  {
    GT_LOAD_FN(Vcall_00281320_2, GT_LOAD_P(Vtable_00281320_obj1, ((LocalView_p2_b10_00_00281320_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b10_00_NestedView_00281320_1, frame.slot_20)->voidptr_14))->ptr_0)->ptr_c)(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b10_00_NestedView_00281320_1, frame.slot_20)->voidptr_14), 0);
  }
  FUN_00293a6c(frame.slot_1c, state != 0);
  if (object != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_002579ec(&frame.slot_20);
}
