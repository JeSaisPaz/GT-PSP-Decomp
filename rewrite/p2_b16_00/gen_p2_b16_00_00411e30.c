/* GT PSP EBOOT 0x00411e30 - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_00411e30(Arg0Object_6b3770 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc4b0);
  object->u32_14 = 0;
  thunk_FUN_003306b4(((void *) object) + 0xd8);
  thunk_FUN_003306b4(((void *) object) + 0xac);
  FUN_002169a0(((void *) object) + 0x18);
  return FUN_002264b0(object);
}
