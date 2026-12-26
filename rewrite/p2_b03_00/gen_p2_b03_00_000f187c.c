/* GT PSP EBOOT 0x000f187c - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f187c(Arg0Object_5fb632 *object, Arg1Object_cc192f *value2, u32 value3)
{
  u32 *aux_ptr;
  u16 result;
  s32 offset;
  LocalView_p2_b03_00_000f187c_fval *object_ptr;
  LocalView_p2_b03_00_000f187c_tmp2 *temp_ptr;
  LocalView_p2_b03_00_000f187c_ptr2 *item_ptr;
  u32 word;
  s32 value;
  LocalView_p2_b03_00_000f187c_tmp5 *node_ptr;
  u32 data_word;
  float value_f;
  float scale_f;
  LocalView_p2_b03_00_000f187c_tmp2 *record_ptr;
  node_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f187c_tmp5, value2->ptr_8);
  if (((u8) node_ptr->s8_2) == '\0')
  {
    scale_f = 0.0f;
    offset = FUN_00145a08(gt_ptr_from_u32(value2->u32_c));
    object_ptr = FUN_00151300(value2, value3);
    record_ptr = FUN_00138780(value2, value3);
    if (object_ptr->s8_10c != '\0')
    {
      if (object_ptr->u8_e9 < 0x17)
      {
        word = 1 << (object_ptr->u8_e9 & 0x1f);
        value = 1;
        if (((word & 0x703c) == 0) && ((value = 2, (word & 0x700040) == 0)))
        {
          value = 0;
        }
      }
      else
      {
        value = 0;
      }
      scale_f = object_ptr->f32_104;
      if (offset != 0)
      {
        scale_f = GenMulF(scale_f, 0.8f);
      }
      scale_f = (float) FUN_001427ac(scale_f, gen_arru8_004e5ca8 + (value * 0x84));
      value_f = (float) FUN_001427ac(object_ptr->f32_100, gen_arru8_004e5cf4 + (value * 0x84));
      scale_f = (float) FUN_00345d7c(GenAddF(GenMulF(value_f, value_f), GenMulF(scale_f, scale_f)));
      if (0.0f < GenSubF(object_ptr->f32_4c, ((float *) (void *) gen_arru8_004e5d04)[value * 0x21]))
      {
        scale_f = GenAddF(scale_f, GenMulF(GenSubF(object_ptr->f32_4c, ((float *) (void *) gen_arru8_004e5d04)[value * 0x21]), ((float *) (void *) gen_arru8_004e5d08)[value * 0x21]));
      }
      if (object_ptr->s8_e9 == '\b')
      {
        scale_f = 0.0f;
      }
      else
      {
        if (scale_f != 0.0f)
        {
          scale_f = GenAddF(scale_f, ((float *) (void *) gen_arru8_004e5d00)[value * 0x21]);
        }
        if (1.0f < scale_f)
        {
          scale_f = 1.0f;
        }
      }
    }
    result = FUN_001512f4(value2);
    object->u16_0 = result;
    object->u16_2 = (s16) value3;
    offset = 0;
    object->u32_4 = (u32) object_ptr->u8_e9;
    data_word = record_ptr->u32_10;
    object->f32_2c = scale_f;
    object->f32_18 = GenBitsF32((u32) data_word);
    object->f32_14 = GenAddF(node_ptr->f32_704, object_ptr->f32_10);
    object->f32_8 = GenAddF(node_ptr->f32_10, object_ptr->f32_0);
    object->f32_c = object_ptr->f32_bc;
    object->f32_10 = GenNegF(GenAddF(node_ptr->f32_14, object_ptr->f32_4));
    item_ptr = (void *) object;
    do
    {
      aux_ptr = ((void *) record_ptr) + 0x18;
      offset = offset + 1;
      record_ptr = ((void *) record_ptr) + 4;
      item_ptr->u32_1c = *aux_ptr;
      item_ptr = ((void *) item_ptr) + 4;
    }
    while (offset != 4);
    object->f32_28 = GenAddF(object->f32_28, GenMulF(object->f32_20, -0.05f));
    object->f32_30 = object_ptr->f32_3c;
    object->f32_34 = object_ptr->f32_30;
    object->f32_38 = object_ptr->f32_34;
  }
  return;
}
