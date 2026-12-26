/* GT PSP EBOOT 0x001b0dd8 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b0dd8(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c7198);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c73d4);
  FUN_002579ec(((void *) object) + 0x22c);
  FUN_001de430(object);
  return thunk_FUN_2d65_00257c54(object, 0x240, 4);
}
