/* GT PSP EBOOT 0x0031e630 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0031e630(Arg0Object_f1aefc *value)
{
  LocalView_p2_b12_00_0031e630_ptr *object_ptr;
  FUN_003304e0(((void *) value) + 4);
  for (object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0031e630_ptr, value->ptr_30); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0031e630_ptr, object_ptr->ptr_8))
  {
    GT_LOAD_FN(Vcall_0031e630_1, GT_LOAD_P(Vtable_0031e630_obj1, ((LocalView_p2_b12_00_0031e630_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0))->ptr_0)->ptr_c)(((LocalView_p2_b12_00_0031e630_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0)));
  }

  return FUN_0033057c(((void *) value) + 4);
}
