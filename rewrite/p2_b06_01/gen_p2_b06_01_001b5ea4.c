/* GT PSP EBOOT 0x001b5ea4 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b5ea4(Arg0Object_765fcb *object, u32 value2)
{
  FUN_001f9978(object);
  object->u32_1c = value2;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b8990);
  return;
}
