/* GT PSP EBOOT 0x001bd674 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001bd674(Arg0Object_a31912 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004caff8);
  FUN_00257b5c(object);
  return thunk_FUN_2d65_00257c54(object, 0xc, 4);
}
