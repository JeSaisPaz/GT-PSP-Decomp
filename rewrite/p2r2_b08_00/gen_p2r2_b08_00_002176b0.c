/* GT PSP EBOOT 0x002176b0 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_002176b0(Arg0Object_887f24 *object, u32 value2, u32 value3)
{
  (void) value2;
  LocalView_p2r2_b08_00_002176b0_ptr *object_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004ccc48);
  object_ptr = GT_LOAD_P(void, object->voidptr_18);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_002176b0_1, GT_LOAD_P(Vtable_002176b0_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_14, gt_ptr_from_u32(value3));
    object->u32_18 = 0;
    object->u32_14 = 0;
  }
  FUN_1eba_002740b0(object);
  return thunk_FUN_2d65_00257c54(object, 0x1c, 4);
}
