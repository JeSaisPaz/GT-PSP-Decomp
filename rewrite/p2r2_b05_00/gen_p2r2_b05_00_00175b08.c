/* GT PSP EBOOT 0x00175b08 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_00175b08(Arg0Object_a4d7aa *value)
{
  LocalView_p2r2_b05_00_00175b08_ptr *object_ptr;
  s32 offset;
  LocalView_p2r2_b05_00_00175b08_tmp2 *item_ptr;
  item_ptr = (void *) (&value->ptr_18);
  FUN_003304e0(((void *) value) + 0x20);
  FUN_003e9d64(item_ptr);
  GT_STORE_P(value->ptr_1c , item_ptr);
  GT_STORE_P(value->ptr_18 , item_ptr);
  FUN_0033057c(((void *) value) + 0x20);
  offset = 0;
  value->u32_80 = value->u32_78;
  value->u32_7c = value->u32_74;
  value->u32_90 = 0x1000000;
  value->u8_88 = 0;
  value->u32_8c = 0;
  item_ptr = (void *) value;
  do
  {
    offset = offset + 1;
    item_ptr->u32_94 = 0;
    item_ptr->u32_ec = 0;
    item_ptr = ((void *) item_ptr) + 4;
  }
  while (offset != 0x16);
  value->u32_168 = 10;
  value->u16_174 = 0x14;
  value->u32_16c = 300;
  value->u8_155 = 0xff;
  value->f32_170 = GenBitsF32((u32) 0x3f800000);
  value->u8_149 = 0xff;
  value->u8_154 = 0xff;
  value->u16_176 = 6;
  value->u32_17c = 0xffffff;
  value->u32_144 = 0;
  value->u8_148 = 0;
  value->u8_14a = 0;
  value->u8_14b = 0;
  value->u32_14c = 0;
  value->u32_150 = 0;
  value->u16_156 = 0;
  value->u8_158 = 0;
  value->u8_159 = 0;
  value->u8_15a = 0;
  value->u8_15b = 0;
  value->u32_15c = 0;
  value->u8_160 = 0;
  value->u32_164 = 0;
  value->u32_178 = 0;
  object_ptr = FUN_00173260(value);
  GT_LOAD_FN(Vcall_00175b08_1, GT_LOAD_P(Vtable_00175b08_ptr, object_ptr->ptr_0)->ptr_194)(object_ptr);
  FUN_0017451c(value);
  FUN_1eba_0017599c(value);
  value->u8_198 = 1;
  value->u32_1ac = 0;
  return;
}
