/* GT PSP EBOOT 0x00419b44 - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_00419b44(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cdf48);
  FUN_002579ec(((void *) object) + 0xc);
  FUN_00257b5c(object);
  return thunk_FUN_2d65_00257c54(object, 0x18, 4);
}
