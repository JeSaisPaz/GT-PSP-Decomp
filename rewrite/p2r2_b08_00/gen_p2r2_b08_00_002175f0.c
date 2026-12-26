/* GT PSP EBOOT 0x002175f0 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_002175f0(Arg0Object_887f24 *object)
{
  LocalView_p2r2_b08_00_002175f0_ptr *object_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004ccc48);
  object_ptr = GT_LOAD_P(void, object->voidptr_18);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_002175f0_1, GT_LOAD_P(Vtable_002175f0_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_14);
    object->u32_18 = 0;
    object->u32_14 = 0;
  }
  return FUN_1eba_002740b0(object);
}
