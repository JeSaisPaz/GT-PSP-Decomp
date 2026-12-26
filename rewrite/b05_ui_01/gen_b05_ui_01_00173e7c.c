/* GT PSP EBOOT 0x00173e7c - leaf helper */
#include "b05_ui_01.h"
u32 gen_b05_ui_01_00173e7c(Arg0Object_8352db *value, u32 value2)
{
  void *aux_ptr;
  aux_ptr = &value->voidptr_18;
  GT_LOAD_FN(Vcall_00173e7c_1, GT_LOAD_P(Vtable_00173e7c_obj1, ((LocalView_b05_ui_01_00173e7c_obj1 *) GT_LOAD_P(s32, value->ptr_180))->ptr_0)->ptr_190)(((LocalView_b05_ui_01_00173e7c_obj1 *) GT_LOAD_P(s32, value->ptr_180)), gt_ptr_from_u32(value2));
  FUN_00257970(GT_LOAD_P(s32, value->ptr_180));
  FUN_003304e0(((void *) value) + 0x20);
  FUN_003e9d64(aux_ptr);
  GT_STORE_P(value->ptr_18 , aux_ptr);
  GT_STORE_P(value->ptr_1c , aux_ptr);
  return FUN_0033057c(((void *) value) + 0x20);
}
