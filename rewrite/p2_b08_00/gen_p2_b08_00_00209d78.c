/* GT PSP EBOOT 0x00209d78 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_00209d78(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004b6830);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b6a88);
  FUN_001fe98c(object);
  return thunk_FUN_2d65_00257c54(object, 0x120, 4);
}
