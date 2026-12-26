/* GT PSP EBOOT 0x000f1afc - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f1afc(Arg0Object_dce5b4 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004bfe50);
  object->u32_170 = 0x12345678;
  object->u32_1c = 0xffffffff;
  object->u32_4 = 0;
  object->u32_8 = 0;
  object->u32_c = 0;
  object->u32_10 = 0;
  object->u8_14 = 0;
  object->u32_18 = 0;
  FUN_000f2518(gen_arru32_004e5e9c);
  object->u32_170 = 0x54321098;
  return;
}
