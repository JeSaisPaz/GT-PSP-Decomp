/* GT PSP EBOOT 0x00200354 - leaf helper */
#include "p2_b08_00.h"
void fn_str_mcolorobject_00200354(u8 *object, s32 value2, Arg2Object_715589 *value3)
{
  Frame_00200354 frame;
  s32 word;
  LocalView_p2_b08_00_00200354_ptr *object_ptr;
  float value_f;
  float scale_f;
  if (2 < value2)
  {
    FUN_6c6e_001ffe58(&frame.slot_5c, value3);
    FUN_6c6e_001ffe58(frame.slot_58, ((void *) value3) + 4);
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_00200354_ptr, value3->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4d38);
      word = 0;
    }
    else
    {
      (void) word;
    }
    value_f = (float) GT_LOAD_FN(Vcall_00200354_1, GT_LOAD_P(Vtable_00200354_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200354_1, frame.slot_5c) == 0)
    {
      FUN_00257b7c(gen_str_004a4d40);
    }
    if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200354_1, frame.slot_58[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a4d40);
    }
    scale_f = GenSubF(1.0f, value_f);
    frame.slot_50 = GenAddF(GenMulF(value_f, GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200354_1, frame.slot_5c)->f32_20), GenMulF(scale_f, GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200354_1, frame.slot_58[0])->f32_20));
    frame.slot_4c = GenAddF(GenMulF(value_f, GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200354_1, frame.slot_5c)->f32_24), GenMulF(scale_f, GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200354_1, frame.slot_58[0])->f32_24));
    frame.slot_44 = GenAddF(GenMulF(value_f, GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200354_1, frame.slot_5c)->f32_2c), GenMulF(scale_f, GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200354_1, frame.slot_58[0])->f32_2c));
    frame.slot_48 = GenAddF(GenMulF(value_f, GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200354_1, frame.slot_5c)->f32_28), GenMulF(scale_f, GT_LOAD_P(LocalView_p2_b08_00_NestedView_00200354_1, frame.slot_58[0])->f32_28));
    frame.slot_40 = 0xffffffff;
    FUN_6c6e_002002f4(&frame.slot_60, &frame.slot_50);
    if (((void *) object) != (&frame.slot_60))
    {
      FUN_00257ad8(object, frame.slot_60);
    }
    FUN_002579ec(&frame.slot_60);
    FUN_002579ec(frame.slot_58);
    FUN_002579ec(&frame.slot_5c);
  }
  return;
}
