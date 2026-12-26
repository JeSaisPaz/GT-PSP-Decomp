/* GT PSP EBOOT 0x001b1694 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b1694(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_38 , gen_tbl_004c7068);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6e88);
  return FUN_001fbd5c(object);
}
