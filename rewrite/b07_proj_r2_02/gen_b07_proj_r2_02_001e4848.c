/* GT PSP EBOOT 0x001e4848 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e4848(u32 value, u32 value2, u32 value3)
{
  u32 result;
  result = FUN_001b9668(gt_ptr_from_u32(value));
  fn_str_mlistitem_4c6d_001e4408(value, result, value2, value3);
  return;
}
