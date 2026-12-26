/* GT PSP EBOOT 0x00177364 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_00177364(Arg0Object_a9f0c4 *object, u32 value2)
{
  u8 *object_bytes = (u8 *) object;
  u16 word;
  u32 *aux_ptr;
  u32 value;
  u32 data_word;
  u32 field_value;
  LocalView_p2r2_b05_00_00177364_ptr3 *object_ptr;
  LocalView_p2r2_b05_00_00177364_ptr3 *item_ptr;
  u32 *temp_ptr;
  s32 offset;
  FUN_00272acc(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b7740);
  GT_STORE_P(object->ptr_18 , (void *) (&object->ptr_18));
  object->u32_14 = value2;
  GT_STORE_P(object->ptr_1c , (void *) (&object->ptr_18));
  thunk_FUN_003304b0(((void *) object) + 0x20);
  FUN_00324d34(((void *) object) + 0x48);
  object->u32_78 = 0;
  object->u32_74 = 0;
  object->u32_7c = 0;
  object->u32_80 = 0;
  object->u32_84 = 0;
  object->u8_88 = 0;
  object->u32_8c = 0;
  object->u32_90 = 0;
  temp_ptr = ((void *) object) + 0x94;
  aux_ptr = gen_arru32_00487eac;
  do
  {
    item_ptr = (void *) aux_ptr;
    object_ptr = (void *) temp_ptr;
    value = item_ptr->u32_4;
    data_word = item_ptr->u32_8;
    field_value = item_ptr->u32_c;
    object_ptr->u32_0 = item_ptr->u32_0;
    object_ptr->u32_4 = value;
    object_ptr->u32_8 = data_word;
    object_ptr->u32_c = field_value;
    value = 0;
    temp_ptr = (void *) (((u8 *) object_ptr) + 16);
    aux_ptr = (void *) (((u8 *) item_ptr) + 16);
  }
  while ((&item_ptr->u32_10) != (gen_arru32_00487eac + 20));
  object_ptr->u32_14 = item_ptr->u32_14;
  object_ptr->u32_10 = value;
  temp_ptr = gen_arru32_00487e54;
  aux_ptr = (void *) (object_bytes + 236);
  do
  {
    item_ptr = (void *) aux_ptr;
    object_ptr = (void *) temp_ptr;
    value = object_ptr->u32_4;
    data_word = object_ptr->u32_8;
    field_value = object_ptr->u32_c;
    item_ptr->u32_0 = object_ptr->u32_0;
    item_ptr->u32_4 = value;
    item_ptr->u32_8 = data_word;
    item_ptr->u32_c = field_value;
    field_value = 0;
    word = gen_u16_00487e50;
    data_word = gen_data_00487e4c;
    value = gen_data_00487e48;
    temp_ptr = (void *) (((u8 *) object_ptr) + 16);
    aux_ptr = (void *) (((u8 *) item_ptr) + 16);
  }
  while (((void *) (((u8 *) object_ptr) + 16)) != ((void *) (gen_arru32_00487e54 + 20)));
  item_ptr->u32_14 = object_ptr->u32_14;
  item_ptr->u32_10 = field_value;
  temp_ptr = (void *) (object_bytes + 412);
  object->u16_14a = word;
  word = gen_u16_00487e44;
  offset = 4;
  object->u32_14c = value;
  object->u16_154 = word;
  value = gen_data_00487e40;
  object->u32_168 = 10;
  object->u32_158 = value;
  object->u16_174 = 0x14;
  object->u32_16c = 300;
  object->u32_150 = data_word;
  object->f32_170 = GenBitsF32((u32) 0x3f800000);
  object->u16_176 = 6;
  object->u32_17c = 0xffffff;
  object->u32_144 = 0;
  object->u8_148 = 0;
  object->u8_149 = 0;
  object->u16_156 = 0;
  object->u32_15c = 0;
  object->u8_160 = 0;
  object->u32_164 = 0;
  object->u32_178 = 0;
  object->u32_180 = 0;
  GT_STORE_P(object->ptr_184 , (Arg0Object_a9f0c4 *) (object_bytes + 388));
  GT_STORE_P(object->ptr_188 , (Arg0Object_a9f0c4 *) (object_bytes + 388));
  GT_STORE_P(object->ptr_18c , (Arg0Object_a9f0c4 *) (object_bytes + 396));
  GT_STORE_P(object->ptr_190 , (Arg0Object_a9f0c4 *) (object_bytes + 396));
  object->u32_194 = 0;
  object->u8_198 = 0;
  do
  {
    offset = offset + (-1);
    FUN_00272aa0(temp_ptr);
    temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
  }
  while (offset != 0);
  object->f32_1d4 = GenBitsF32((u32) 0x3f800000);
  object->u32_1ac = 0;
  object->u32_1b0 = 0;
  object->u8_1b4 = 0;
  object->u8_1b5 = 0;
  object->u32_1b8 = 0;
  object->f32_1bc = GenBitsF32((u32) 0x3f800000);
  object->u32_1c0 = 0;
  object->f32_1c4 = GenBitsF32((u32) 0x3f800000);
  object->u32_1c8 = 0;
  object->u32_1cc = 0;
  object->f32_1d0 = GenBitsF32((u32) 0x3f800000);
  object->u32_1e0 = 0;
  object->u32_1f0 = 0xffffffff;
  object->u32_1e4 = 0;
  object->u32_1e8 = 0;
  object->u32_1ec = 0;
  object->u8_204 = 0;
  object->u8_200 = 0;
  object->u8_201 = 0;
  object->u8_202 = 0;
  object->u8_203 = 0;
  return;
}
