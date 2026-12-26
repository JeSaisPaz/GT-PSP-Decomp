/* GT PSP EBOOT 0x000f546c - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f546c(Arg0Object_2e8086 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004bfec8);
  object->u32_2c = 0;
  FUN_000f49ac(object);
  return;
}
