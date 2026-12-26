/* GT PSP EBOOT 0x001c04b0 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c04b0(float value_float, Arg1Object_f2531e *value2)
{
  LocalView_b07_proj_r2_00_001c04b0_ptr *object_ptr;
  LocalView_b07_proj_r2_00_001c04b0_ptr2 *item_ptr;
  if ((((u8) value2->s8_1b4) == '\0') && ((object_ptr = FUN_d37e_00173260(gt_u32_from_ptr(value2)), ((u8) object_ptr->s8_6e) != '\0')))
  {
    item_ptr = FUN_002f6a04();
    GT_LOAD_FN(Vcall_001c04b0_1, GT_LOAD_P(Vtable_001c04b0_ptr2, item_ptr->ptr_0)->ptr_18)(item_ptr);
    GT_LOAD_FN(Vcall_001c04b0_1, GT_LOAD_P(Vtable_001c04b0_ptr, object_ptr->ptr_0)->ptr_160)(object_ptr);
    GT_LOAD_FN(Vcall_001c04b0_2, GT_LOAD_P(Vtable_001c04b0_ptr, object_ptr->ptr_0)->ptr_16c)(value_float, object_ptr);
    GT_LOAD_FN(Vcall_001c04b0_1, GT_LOAD_P(Vtable_001c04b0_ptr, object_ptr->ptr_0)->ptr_164)(object_ptr);
    return;
  }
  return;
}
