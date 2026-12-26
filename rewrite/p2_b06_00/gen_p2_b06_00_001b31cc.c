/* GT PSP EBOOT 0x001b31cc - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b31cc(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6c10);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c6e6c);
  FUN_002579ec(((void *) object) + 0x134);
  FUN_002579ec(((void *) object) + 0x130);
  FUN_002579ec(((void *) object) + 0x12c);
  FUN_0019e9e4(object);
  return thunk_FUN_2d65_00257c54(object, 0x180, 4);
}
