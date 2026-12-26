/* GT PSP EBOOT 0x0020a8d0 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020a8d0(Arg0Object_ade6bd *object)
{
  FUN_00272acc(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2bd0);
  object->f32_18 = GenBitsF32((u32) 0x3f800000);
  object->u8_1d = 0;
  object->u32_14 = 0;
  object->u8_1c = 0;
  return;
}
