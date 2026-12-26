/* GT PSP EBOOT 0x0017fa18 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017fa18(Arg0Object_2c9c33 *value, u32 value2, Arg2Object_d4070e *object3)
{
  u32 result;
  LocalView_p2r2_b05_00_0017fa18_ptr *object_ptr;
  u32 *aux_ptr;
  LocalView_p2r2_b05_00_0017fa18_tmp2 *item_ptr;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  u32 op_result;
  (void) value2;
  object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017fa18_ptr, object3->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_0049f83c);
  }
  result = GT_LOAD_FN(Vcall_0017fa18_1, GT_LOAD_P(Vtable_0017fa18_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
  value->u32_e0 = result;
  object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017fa18_ptr, object3->ptr_4);
  aux_ptr = (void *) GT_LOAD_P(LocalView_p2r2_b05_00_0017fa18_tmp2, value->ptr_e4);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_0049f83c);
  }
  call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_0017fa18_1_f, GT_LOAD_P(Vtable_0017fa18_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  *aux_ptr = call_result;
  object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017fa18_ptr, object3->ptr_8);
  item_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017fa18_tmp2, value->ptr_e4);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_0049f83c);
  }
  out_value = gt_fpu_bits(GT_LOAD_FN(Vcall_0017fa18_1_f, GT_LOAD_P(Vtable_0017fa18_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  item_ptr->u32_4 = out_value;
  object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017fa18_ptr, object3->ptr_c);
  item_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017fa18_tmp2, value->ptr_e4);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_0049f83c);
  }
  status_value = gt_fpu_bits(GT_LOAD_FN(Vcall_0017fa18_1_f, GT_LOAD_P(Vtable_0017fa18_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  item_ptr->u32_8 = status_value;
  object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017fa18_ptr, object3->ptr_10);
  item_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017fa18_tmp2, value->ptr_e4);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_0049f83c);
  }
  op_result = gt_fpu_bits(GT_LOAD_FN(Vcall_0017fa18_1_f, GT_LOAD_P(Vtable_0017fa18_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  item_ptr->u32_c = op_result;
  return;
}
