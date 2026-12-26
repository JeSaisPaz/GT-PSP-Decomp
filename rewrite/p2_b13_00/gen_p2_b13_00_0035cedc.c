/* GT PSP EBOOT 0x0035cedc - leaf helper */
#include "p2_b13_00.h"
u32 gen_p2_b13_00_0035cedc(Arg0Object_7c3ddb *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004d7798);
  if (GT_LOAD_P(void, object->voidptr_8) != 0)
  {
    GT_LOAD_FN(Vcall_0035cedc_1, GT_LOAD_P(Vtable_0035cedc_obj1, ((LocalView_p2_b13_00_0035cedc_obj1 *) GT_LOAD_P(void, object->voidptr_8))->ptr_0)->ptr_4)(((LocalView_p2_b13_00_0035cedc_obj1 *) GT_LOAD_P(void, object->voidptr_8)));
  }
  return FUN_00358280(object);
}
