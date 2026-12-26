/* GT PSP EBOOT 0x001b3124 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b3124(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6c10);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c6e6c);
  FUN_002579ec(((void *) object) + 0x134);
  FUN_002579ec(((void *) object) + 0x130);
  FUN_002579ec(((void *) object) + 0x12c);
  return FUN_0019e9e4(object);
}
