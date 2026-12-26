/* GT PSP EBOOT 0x00216878 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00216878(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc678);
  FUN_002579ec(((void *) object) + 0xc);
  FUN_00257b5c(object);
  return thunk_FUN_2d65_00257c54(object, 0x24, 4);
}
