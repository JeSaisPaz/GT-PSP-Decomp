/* GT PSP EBOOT 0x000e83c4 - leaf helper */
#include "p3_alclean_03.h"
u32 p3al_p3_alclean_03_000e83c4(s32 value, u32 value2, void *value3)
{
  u32 result;
  LocalView_p3_alclean_03_000e83c4_tmp2 *object_ptr;
  (void) value2;
  object_ptr = (value * 4) + value3;
  result = thunk_FUN_f5f9_0030579c();
  FUN_00306340(result, (LocalView_p3_alclean_03_NestedView_000e83c4_1 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_03_NestedView_000e83c4_1, object_ptr->ptr_5a8)) + 0xb), GT_LOAD_P(LocalView_p3_alclean_03_NestedView_000e83c4_1, object_ptr->ptr_5a8)->u32_38);
  FUN_003304e0(value3 + 0xec);
  object_ptr->u32_598 = 0xffffffff;
  GT_STORE_P(object_ptr->ptr_5a8 , 0);
  return FUN_0033057c(value3 + 0xec);
}
