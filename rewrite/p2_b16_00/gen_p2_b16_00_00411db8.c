/* GT PSP EBOOT 0x00411db8 - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_00411db8(Arg0Object_6b3770 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc4b0);
  object->u32_14 = 0;
  thunk_FUN_003306b4(((void *) object) + 0xd8);
  thunk_FUN_003306b4(((void *) object) + 0xac);
  FUN_002169a0(((void *) object) + 0x18);
  FUN_002264b0(object);
  return thunk_FUN_2d65_00257c54(object, 0x1b0, 4);
}
