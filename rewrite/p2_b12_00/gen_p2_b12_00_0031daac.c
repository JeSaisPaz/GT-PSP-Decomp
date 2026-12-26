/* GT PSP EBOOT 0x0031daac - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0031daac(Arg0Object_81304e *value)
{
  LocalView_p2_b12_00_0031daac_ptr *object_ptr;
  FUN_003304e0(((void *) value) + 4);
  for (object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0031daac_ptr, value->ptr_30); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0031daac_ptr, object_ptr->ptr_8))
  {
    GT_LOAD_FN(Vcall_0031daac_1, GT_LOAD_P(Vtable_0031daac_obj1, ((LocalView_p2_b12_00_0031daac_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0))->ptr_0)->ptr_14)(((LocalView_p2_b12_00_0031daac_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0)));
  }

  return FUN_0033057c(((void *) value) + 4);
}
