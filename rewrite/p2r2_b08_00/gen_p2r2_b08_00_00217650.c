/* GT PSP EBOOT 0x00217650 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00217650(Arg0Object_887f24 *object, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
  LocalView_p2r2_b08_00_00217650_ptr *object_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004ccc48);
  object_ptr = GT_LOAD_P(void, object->voidptr_18);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_00217650_1, GT_LOAD_P(Vtable_00217650_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_14, gt_ptr_from_u32(value3), fvalue4);
    object->u32_18 = 0;
    object->u32_14 = 0;
  }
  return FUN_1eba_002740b0(object);
}
