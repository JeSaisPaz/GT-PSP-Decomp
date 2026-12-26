/* GT PSP EBOOT 0x00118920 - leaf helper */
#include "p2r8_b04_00.h"
void p2r8_p2r8_b04_00_00118920(Arg0Object_a55db6 *value, u32 value2, float *object3, u32 value4)
{
  Frame_00118920 frame;
  LocalView_p2r8_b04_00_00118920_tmp *object_ptr;
  u32 result;
  u32 word;
  u32 data_word;
  LocalView_p2r8_b04_00_00118920_ptr *item_ptr;
  LocalView_p2r8_b04_00_00118920_ptr *node_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_00118920_tmp, value->ptr_1fc);
  item_ptr = (void *) (&object_ptr->f32_10);
  node_ptr = ((void *) value) + 0x10;
  do
  {
    result = item_ptr->u32_4;
    word = item_ptr->u32_8;
    data_word = item_ptr->u32_c;
    node_ptr->u32_0 = item_ptr->u32_0;
    item_ptr = ((void *) item_ptr) + 0x10;
    node_ptr->u32_4 = result;
    node_ptr->u32_8 = word;
    node_ptr->u32_c = data_word;
    node_ptr = ((void *) node_ptr) + 0x10;
  }
  while (item_ptr != (((void *) object_ptr) + 0x1e0));
  frame.slot_24 = 0x3f800000;
  frame.slot_30 = 0;
  frame.slot_2c = 0;
  frame.slot_28 = 0;
  FUN_b23f_00346774(((void *) value) + 0x1e4, (Arg0Object_a55db6 *) (((u8 *) value) + 0x10), &frame.slot_30);
  object_ptr = FUN_000d65f4(value2, value4);
  if (object_ptr == 0)
  {
    if (GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_1f4)), *object3) < 5.0f)
    {
      return;
    }
    result = value->u32_1e0;
  }
  else
  {
    if ((gt_fpu_cvt_s_w((s32) gt_fpu_bits(object_ptr->f32_10))) != 0.0f)
    {
      return;
    }
    result = value->u32_1e0;
  }
  FUN_001241e4(result, 0);
  return;
}
