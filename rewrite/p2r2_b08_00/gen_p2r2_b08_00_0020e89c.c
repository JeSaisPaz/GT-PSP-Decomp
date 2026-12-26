/* GT PSP EBOOT 0x0020e89c - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020e89c(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc3e0);
  FUN_0020e56c(object);
  FUN_001e0c98(object);
  return thunk_FUN_2d65_00257c54(object, 0x28, 4);
}
