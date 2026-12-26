/* GT PSP EBOOT 0x001ca23c - leaf helper */
#include "p2r8_b07_00.h"
void *p2r8_p2r8_b07_00_001ca23c(Arg0Object_cb0be9 *value, u32 value2)
{
  Frame_001ca23c frame;
  LocalView_p2r8_b07_00_001ca23c_tmp *object_ptr;
  LocalView_p2r8_b07_00_001ca23c_tmp2 *item_ptr;
  float value_f;
  float scale_f;
  s32 state;
  if (((value->u32_14c & 0x10) == 0) || ((value_f = (float) FUN_001c919c(value), value_f <= 0.0f)))
  {
    scale_f = 0.0f;
    value_f = 1.0f;
  }
  else
  {
    value_f = (float) FUN_001c9978(value);
    scale_f = (float) FUN_001c919c(value);
    value_f = GenDivF(value_f, scale_f);
    scale_f = (float) FUN_001c9910(value);
    scale_f = GenAddF(GenMulF(scale_f, value->f32_140), value->f32_124);
  }
  state = FUN_001ca03c(value, value2);
  if (state != 0)
  {
    object_ptr = FUN_001ca1f4(value, value2);
    item_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001ca23c_tmp2, object_ptr->ptr_c);
    if ((item_ptr != 0) || ((item_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001ca23c_tmp2, value->ptr_154), item_ptr != 0)))
    {
      frame.slot_2c = GenMulF(value_f, object_ptr->f32_18);
      frame.slot_28 = GenAddF(GenMulF(value_f, object_ptr->f32_14), 0.0f);
      frame.slot_30 = GenMulF(value_f, object_ptr->f32_1c);
      frame.slot_24 = GenAddF(scale_f, GenMulF(value_f, GenSubF(object_ptr->f32_10, scale_f)));
      FUN_4c11_001669c4(item_ptr, &frame.slot_24, &frame.slot_28, &frame.slot_2c, &frame.slot_30);
      item_ptr->u32_e0 = (item_ptr->u32_e0 & 0xffffbfff) | (((u32) ((object_ptr->u32_20 & 0x30000) == 0x30000)) << 0xe);
      FUN_001647d8(item_ptr, (object_ptr->u32_20 & 0xfffff) >> 0x13);
      FUN_00164850(item_ptr, (object_ptr->u32_20 & 0x1fffff) >> 0x14);
      return item_ptr;
    }
  }
  return 0;
}
