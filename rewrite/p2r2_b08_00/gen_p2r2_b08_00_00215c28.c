/* GT PSP EBOOT 0x00215c28 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00215c28(Arg0Object_6beabe *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc658);
  GT_STORE_P(object->ptr_4 , gen_arru8_00570fdc);
  object->u8_15 = 1;
  object->u8_16 = 1;
  object->u32_8 = 0x1e0;
  object->u32_c = 0x110;
  object->f32_18 = GenBitsF32((u32) 0x3f800000);
  object->u8_14 = 0;
  object->u8_17 = 0;
  object->u32_1c = 0;
  object->u32_20 = 0;
  FUN_00290ce8(((void *) object) + 0x24);
  object->u8_34 = 1;
  object->u32_28 = 0;
  object->u32_2c = 0;
  object->u32_30 = 0;
  FUN_00215688(object);
  return;
}
