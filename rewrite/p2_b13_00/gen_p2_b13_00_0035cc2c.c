/* GT PSP EBOOT 0x0035cc2c - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_0035cc2c(Arg0Object_7c3ddb *object, u32 value2, u32 value3)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004d7838);
  if (GT_LOAD_P(void, object->voidptr_8) != 0)
  {
    GT_LOAD_FN(Vcall_0035cc2c_1, GT_LOAD_P(Vtable_0035cc2c_obj1, ((LocalView_p2_b13_00_0035cc2c_obj1 *) GT_LOAD_P(void, object->voidptr_8))->ptr_0)->ptr_4)(((LocalView_p2_b13_00_0035cc2c_obj1 *) GT_LOAD_P(void, object->voidptr_8)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  }
  FUN_00358280(object);
  FUN_00360654(object);
  return;
}
