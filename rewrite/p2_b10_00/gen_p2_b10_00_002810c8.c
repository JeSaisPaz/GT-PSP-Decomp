/* GT PSP EBOOT 0x002810c8 - leaf helper */
#include "p2_b10_00.h"
u32 gen_p2_b10_00_002810c8(Arg0Object_955c6b *object, s32 *object2)
{
  Frame_002810c8 frame;
  s32 state;
  FUN_00272aa0(frame.slot_20);
  state = GT_LOAD_FN(Vcall_002810c8_1, GT_LOAD_P(Vtable_002810c8_obj1, ((LocalView_p2_b10_00_002810c8_obj1 *) GT_LOAD_P(void, object->voidptr_14))->ptr_0)->ptr_8)(((LocalView_p2_b10_00_002810c8_obj1 *) GT_LOAD_P(void, object->voidptr_14)));
  if (state == 0)
  {
    state = *object2;
  }
  else
  {
    GT_LOAD_FN(Vcall_002810c8_2, GT_LOAD_P(Vtable_002810c8_obj1, ((LocalView_p2_b10_00_002810c8_obj1 *) GT_LOAD_P(void, object->voidptr_14))->ptr_0)->ptr_c)(((LocalView_p2_b10_00_002810c8_obj1 *) GT_LOAD_P(void, object->voidptr_14)));
    GT_LOAD_FN(Vcall_002810c8_3, GT_LOAD_P(Vtable_002810c8_object, object->ptr_0)->ptr_c0)(object, frame.slot_20);
    state = *object2;
  }
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004ad808);
  }
  FUN_3d38_0025d584(state, frame.slot_20);
  return FUN_002579ec(frame.slot_20);
}
