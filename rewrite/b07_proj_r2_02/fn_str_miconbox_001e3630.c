/* GT PSP EBOOT 0x001e3630 - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_miconbox_001e3630(u32 value, u32 value2, s32 value3, Arg3Object_65ade5 *object4)
{
  Frame_001e3630 frame;
  u32 result;
  u32 call_result;
  LocalView_b07_proj_r2_02_001e3630_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    FUN_001e1e50(frame.slot_30, gt_ptr_from_u32(value2));
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_004a3a10);
    }
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001e3630_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a38d8);
    }
    result = GT_LOAD_FN(Vcall_001e3630_1, GT_LOAD_P(Vtable_001e3630_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001e3630_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a38d8);
    }
    call_result = GT_LOAD_FN(Vcall_001e3630_1, GT_LOAD_P(Vtable_001e3630_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr);
    FUN_001e35ac(frame.slot_30[0], result, call_result);
    FUN_4202_002579ec(frame.slot_30);
  }
  return;
}
