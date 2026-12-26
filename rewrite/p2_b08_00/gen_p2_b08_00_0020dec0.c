/* GT PSP EBOOT 0x0020dec0 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020dec0(Arg0Object_87212f *object)
{
  FUN_00272acc(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c8510);
  object->u8_1d = 1;
  object->u32_20 = 0;
  object->u32_14 = 0;
  object->u32_18 = 0;
  object->u8_1c = 0;
  object->u8_1e = 0;
  return;
}
