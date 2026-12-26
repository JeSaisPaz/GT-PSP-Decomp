/* GT PSP EBOOT 0x001d1c90 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d1c90(Arg0Object_61f7fe *value)
{
  u32 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  call_result = value->u32_1c;
  result = FUN_001d1b30();
  FUN_001a530c(gt_ptr_from_u32(call_result), result);
  out_value = value->u32_1c;
  status_value = FUN_00208918();
  return FUN_001a530c(gt_ptr_from_u32(out_value), status_value);
}
