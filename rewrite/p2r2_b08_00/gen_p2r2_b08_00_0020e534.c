/* GT PSP EBOOT 0x0020e534 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020e534(Arg0Object_74f5b6 *object, u32 value2)
{
  FUN_001e0aec(object, value2);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc3e0);
  object->u8_24 = 0;
  object->u32_20 = 0;
  return;
}
