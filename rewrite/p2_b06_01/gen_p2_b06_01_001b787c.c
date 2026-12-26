/* GT PSP EBOOT 0x001b787c - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b787c(Arg0Object_c09e83 *object)
{
  FUN_0027a88c(object, gen_arru8_004f2fdc);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b4f58);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b50f4);
  object->u32_3c = 0;
  object->u32_40 = 0;
  object->u32_44 = 0;
  object->u32_48 = 0;
  object->u32_4c = 0;
  object->u32_50 = 0;
  object->u32_54 = 0;
  FUN_002656e4(((void *) object) + 0x58);
  object->u32_5c = 0;
  object->u32_60 = object->u32_60 & 0xfffffc00;
  return;
}
