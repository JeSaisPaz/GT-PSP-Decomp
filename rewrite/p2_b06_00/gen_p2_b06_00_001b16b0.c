/* GT PSP EBOOT 0x001b16b0 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b16b0(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6e88);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c7068);
  FUN_1eba_001fbd5c(object);
  return thunk_FUN_2d65_00257c54(object, 0xa0, 4);
}
