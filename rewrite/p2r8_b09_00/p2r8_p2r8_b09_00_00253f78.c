/* GT PSP EBOOT 0x00253f78 - leaf helper */
#include "p2r8_b09_00.h"
u32 p2r8_p2r8_b09_00_00253f78(Arg0Object_fe5bfa *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004ce100);
  if ((((GenCode ) GT_LOAD_FN(Vcall_00253f78_1, object->ptr_14)) != 0) && (object->u32_c != 0))
  {
    GT_LOAD_FN(Vcall_00253f78_1, object->ptr_14)(object->u32_c);
  }
  FUN_00257b5c(object);
  return thunk_FUN_2d65_00257c54(object, 0x18, 4);
}
