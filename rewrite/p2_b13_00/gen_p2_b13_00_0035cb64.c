/* GT PSP EBOOT 0x0035cb64 - leaf helper */
#include "p2_b13_00.h"
u32 gen_p2_b13_00_0035cb64(Arg0Object_7c3ddb *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004d7838);
  if (GT_LOAD_P(void, object->voidptr_8) != 0)
  {
    GT_LOAD_FN(Vcall_0035cb64_1, GT_LOAD_P(Vtable_0035cb64_obj1, ((LocalView_p2_b13_00_0035cb64_obj1 *) GT_LOAD_P(void, object->voidptr_8))->ptr_0)->ptr_4)(((LocalView_p2_b13_00_0035cb64_obj1 *) GT_LOAD_P(void, object->voidptr_8)));
  }
  return FUN_00358280(object);
}
