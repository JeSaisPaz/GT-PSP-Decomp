/* GT PSP EBOOT 0x00069b78 - leaf helper */
#include "p2r9s_b01_00.h"
void fn_str_eview_car_00069b78(Arg0Object_dc22f0 *object)
{
  u32 word;
  u32 value;
  LocalView_p2r9s_b01_00_00069b78_tmp3 *object_ptr;
  u32 *aux_ptr;
  LocalView_p2r9s_b01_00_00069b78_tmp4 *item_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb748);
  object_ptr = (void *) FUN_0035e344(0x338);
  FUN_0038fa70(object_ptr);
  object_ptr->u32_c = 0;
  object_ptr->u32_28 = 0;
  object_ptr->u32_2c = 0;
  object_ptr->u8_30 = 0;
  object_ptr->u32_34 = 0;
  FUN_00079080(((void *) object_ptr) + 0x38);
  object_ptr->u32_44 = 0;
  FUN_001072f4(((void *) object_ptr) + 0x60);
  object_ptr->u8_68 = 0;
  object_ptr->u32_6c = 0;
  object_ptr->u32_70 = 0;
  object_ptr->u32_74 = 0;
  object_ptr->u32_78 = 0;
  object_ptr->u32_7c = 0;
  object_ptr->u32_80 = 0;
  object_ptr->u32_84 = 0;
  FUN_00079e44(((void *) object_ptr) + 0x88, object);
  GT_STORE_P(object_ptr->ptr_f8 , (void *) gen_tbl_004c2838);
  object_ptr->u32_ec = 0;
  object_ptr->u32_f0 = 0;
  object_ptr->u32_f4 = 0;
  object_ptr->u32_fc = 0;
  object_ptr->u32_100 = 0;
  object_ptr->u32_104 = 0;
  object_ptr->u32_108 = 0;
  thunk_FUN_003304b0(((void *) object_ptr) + 0x110);
  object_ptr->u32_150 = 0;
  aux_ptr = ((void *) object_ptr) + 0x184;
  GT_STORE_P(object_ptr->ptr_f8 , (void *) gen_tbl_004c2850);
  item_ptr = 0;
  object_ptr->u32_138 = 0;
  object_ptr->u32_13c = 0;
  object_ptr->u32_144 = 0;
  object_ptr->u32_148 = 0x3f800000;
  object_ptr->u8_14c = 0;
  object_ptr->u32_154 = 0;
  object_ptr->u32_158 = 0;
  object_ptr->u32_15c = 0;
  object_ptr->u32_164 = 0x3f800000;
  object_ptr->u32_168 = 0;
  object_ptr->u32_17c = object_ptr->u32_17c & 0xfffffff8;
  object_ptr->u32_16c = object_ptr->u32_164;
  object_ptr->u32_170 = object_ptr->u32_168;
  object_ptr->u32_160 = 0x3f800000;
  object_ptr->u32_174 = object_ptr->u32_164;
  object_ptr->u32_178 = object_ptr->u32_168;
  object_ptr->u32_180 = 0;
  do
  {
    item_ptr = ((void *) item_ptr) + 1;
    *aux_ptr = 0;
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
  }
  while (item_ptr != ((void *) ((__INTPTR_TYPE__) 0x10)));
  object_ptr->u32_1d8 = 0;
  GT_STORE_P(object_ptr->ptr_1d4 , (LocalView_p2r9s_b01_00_00069b78_tmp3 *) (((u8 *) object_ptr) + 0x1c8));
  GT_STORE_P(object_ptr->ptr_1d0 , (LocalView_p2r9s_b01_00_00069b78_tmp3 *) (((u8 *) object_ptr) + 0x1c8));
  GT_STORE_P(object_ptr->ptr_1ec , (LocalView_p2r9s_b01_00_00069b78_tmp3 *) (((u8 *) object_ptr) + 0x1e0));
  GT_STORE_P(object_ptr->ptr_1e8 , (LocalView_p2r9s_b01_00_00069b78_tmp3 *) (((u8 *) object_ptr) + 0x1e0));
  object_ptr->u32_1c8 = 0;
  object_ptr->u32_1cc = 0;
  object_ptr->u32_1e0 = 0;
  object_ptr->u32_1f0 = 0;
  object_ptr->u32_1e4 = 0;
  GT_STORE_P(object_ptr->ptr_204 , (LocalView_p2r9s_b01_00_00069b78_tmp3 *) (((u8 *) object_ptr) + 0x1f8));
  object_ptr->u32_1f8 = 0;
  object_ptr->u32_208 = 0;
  object_ptr->u32_1fc = 0;
  GT_STORE_P(object_ptr->ptr_200 , (LocalView_p2r9s_b01_00_00069b78_tmp3 *) (((u8 *) object_ptr) + 0x1f8));
  object_ptr->u32_32c = 0;
  FUN_00332018((LocalView_p2r9s_b01_00_00069b78_tmp3 *) (((u8 *) object_ptr) + 0x20c), 0, 0x100);
  FUN_00332018((LocalView_p2r9s_b01_00_00069b78_tmp3 *) (((u8 *) object_ptr) + 0x30c), 0, 0x20);
  value = (u32) GenLoadLE(gen_str_0049b754, 8, 4);
  word = (u32) GenLoadLE(gen_str_0049b754, 4, 4);
  offset = 0;
  object_ptr->u32_30c = (u32) GenLoadLE(gen_str_0049b754, 0, 4);
  object_ptr->u32_310 = word;
  object_ptr->u32_314 = value;
  object_ptr->s8_318 = gen_str_0049b754[0xc];
  object_ptr->s8_319 = gen_str_0049b754[0xd];
  item_ptr = (void *) object_ptr;
  do
  {
    offset = offset + 1;
    item_ptr->u32_10 = 0;
    item_ptr->u32_1c = 0;
    item_ptr = (LocalView_p2r9s_b01_00_00069b78_tmp4 *) (((u8 *) item_ptr) + 4);
  }
  while (offset != 3);
  offset = 0;
  item_ptr = (void *) object_ptr;
  do
  {
    offset = offset + 1;
    item_ptr->u32_48 = 0;
    item_ptr->u32_50 = 0;
    GT_STORE_P(item_ptr->ptr_58 , (LocalView_p2r9s_b01_00_00069b78_tmp3 *) (((u8 *) object_ptr) + 0x60));
    item_ptr = (LocalView_p2r9s_b01_00_00069b78_tmp4 *) (((u8 *) item_ptr) + 4);
  }
  while (offset != 2);
  object_ptr->u16_330 = 0;
  object_ptr->u16_334 = 0;
  object_ptr->u16_332 = 0;
  GT_STORE_P(object->ptr_4 , (void *) object_ptr);
  return;
}
