/* GT PSP EBOOT 0x000f069c - leaf helper */
#include "p2_b03_00.h"
void fn_str_smoke_light_000f069c(Arg0Object_221eaa *value, Arg1Object_0fccdf *object2)
{
  Frame_000f069c frame;
  u8 word;
  s32 offset;
  LocalView_p2_b03_00_000f069c_ptr *object_ptr;
  s32 state;
  LocalView_p2_b03_00_000f069c_ptr2 *item_ptr;
  s32 index;
  GT_PTR32(u8) *aux_ptr;
  float value_f;
  u32 data_word;
  if ((object2 != 0) && (value->u8_194 == '\0'))
  {
    value->f32_2c = GenBitsF32((u32) 0x43c80000);
    value->f32_30 = GenBitsF32((u32) 0x3dcccccd);
    GT_STORE_P(frame.slot_5c , 0);
    data_word = 0;
    offset = GT_LOAD_FN(Vcall_000f069c_2, GT_LOAD_P(Vtable_000f069c_object2, object2->ptr_0)->ptr_c)(object2, &frame.slot_5c, gen_str_0049cc18);
    if (offset != 0)
    {
      object_ptr = FUN_0039cd34(&frame.slot_5c);
      data_word = object_ptr->u32_0;
    }
    if (GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c) != 0)
    {
      GT_LOAD_FN(Vcall_000f069c_1, GT_LOAD_P(Vtable_000f069c_obj1, ((LocalView_p2_b03_00_000f069c_obj1 *) GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c))->ptr_0)->ptr_4)(((LocalView_p2_b03_00_000f069c_obj1 *) GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c)));
    }
    if (offset != 0)
    {
      value->f32_2c = GenBitsF32((u32) data_word);
    }
    GT_STORE_P(frame.slot_5c , 0);
    offset = GT_LOAD_FN(Vcall_000f069c_2, GT_LOAD_P(Vtable_000f069c_object2, object2->ptr_0)->ptr_c)(object2, &frame.slot_5c, gen_str_0049cc20);
    if (offset != 0)
    {
      object_ptr = FUN_0039cd34(&frame.slot_5c);
      data_word = object_ptr->u32_0;
    }
    if (GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c) != 0)
    {
      GT_LOAD_FN(Vcall_000f069c_1, GT_LOAD_P(Vtable_000f069c_obj1, ((LocalView_p2_b03_00_000f069c_obj1 *) GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c))->ptr_0)->ptr_4)(((LocalView_p2_b03_00_000f069c_obj1 *) GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c)));
    }
    if (offset != 0)
    {
      value->f32_30 = GenBitsF32((u32) data_word);
    }
    FUN_003b61dc(&frame.slot_60);
    GT_STORE_P(frame.slot_5c , 0);
    offset = GT_LOAD_FN(Vcall_000f069c_2, GT_LOAD_P(Vtable_000f069c_object2, object2->ptr_0)->ptr_c)(object2, &frame.slot_5c, gen_str_0049cc30);
    if (offset != 0)
    {
      object_ptr = FUN_003b5c24(&frame.slot_5c);
      frame.slot_60 = object_ptr->u32_0;
    }
    if (GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c) != 0)
    {
      GT_LOAD_FN(Vcall_000f069c_1, GT_LOAD_P(Vtable_000f069c_obj1, ((LocalView_p2_b03_00_000f069c_obj1 *) GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c))->ptr_0)->ptr_4)(((LocalView_p2_b03_00_000f069c_obj1 *) GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c)));
    }
    if (offset != 0)
    {
      value->f32_34 = GenBitsF32((u32) frame.slot_60);
    }
    aux_ptr = gen_tbl_00486408;
    offset = 0;
    object_ptr = (void *) (&value->f32_40);
    do
    {
      index = offset;
      if ((value->u8_195 != '\0') && ((index = 6, offset != 4)))
      {
        index = offset;
      }
      if ((value->u8_196 != '\0') && (offset == 5))
      {
        index = 7;
      }
      index = index * 8;
      FUN_003b6094(&frame.slot_58);
      GT_STORE_P(frame.slot_5c , 0);
      state = GT_LOAD_FN(Vcall_000f069c_2, GT_LOAD_P(Vtable_000f069c_object2, object2->ptr_0)->ptr_c)(object2, &frame.slot_5c, GT_LOAD_P(u8, *aux_ptr));
      if (state != 0)
      {
        item_ptr = FUN_003b5e4c(&frame.slot_5c);
        frame.slot_4c = (float) item_ptr->f32_c;
        frame.slot_58 = item_ptr->u32_0;
        frame.slot_54 = item_ptr->u32_4;
        frame.slot_50 = item_ptr->u32_8;
      }
      if (GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c) != 0)
      {
        GT_LOAD_FN(Vcall_000f069c_1, GT_LOAD_P(Vtable_000f069c_obj1, ((LocalView_p2_b03_00_000f069c_obj1 *) GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c))->ptr_0)->ptr_4)(((LocalView_p2_b03_00_000f069c_obj1 *) GT_LOAD_P(LocalView_p2_b03_00_000f069c_ptr2, frame.slot_5c)));
      }
      if (state != 0)
      {
        object_ptr->u32_4 = frame.slot_54;
        object_ptr->u32_0 = frame.slot_58;
        object_ptr->u32_8 = frame.slot_50;
        value_f = frame.slot_4c;
        if (!((0.01f) <= (frame.slot_4c)))
        {
          value_f = 1.0f;
        }
        object_ptr->f32_c = value_f;
        word = gen_arru8_00486320[index];
      }
      else
      {
        word = gen_arru8_00486320[index];
      }
      offset = offset + 1;
      aux_ptr = (GT_PTR32(u8) *) (((u8 *) aux_ptr) + 4);
      object_ptr->f32_10 = GenMulF((float) word, 0.01f);
      object_ptr->f32_14 = GenMulF((float) ((u8) gen_arru8_00486321[index]), 0.1f);
      object_ptr->f32_18 = GenMulF((float) ((u8) gen_arru8_00486322[index]), 0.01f);
      object_ptr->f32_1c = (float) ((u8) gen_arru8_00486323[index]);
      object_ptr->f32_20 = GenMulF((float) ((u8) gen_arru8_00486324[index]), 0.01f);
      object_ptr->f32_2c = GenMulF((float) ((u8) gen_arru8_00486325[index]), 0.01f);
      object_ptr->f32_30 = GenMulF((float) ((u8) gen_arru8_00486326[index]), 0.01f);
      object_ptr->u32_34 = (u32) ((u8) gen_arru8_00486327[index]);
      object_ptr = ((void *) object_ptr) + 0x38;
    }
    while (offset != 6);
    value->u8_194 = 1;
    value->u32_3c = 0x44;
    value->u8_38 = 0;
  }
  return;
}
