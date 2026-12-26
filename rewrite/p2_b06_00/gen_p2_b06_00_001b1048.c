/* GT PSP EBOOT 0x001b1048 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b1048(Arg0Object_931cf7 *object)
{
  FUN_001fb16c(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6e88);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c7068);
  object->u32_9c = 0;
  return;
}
