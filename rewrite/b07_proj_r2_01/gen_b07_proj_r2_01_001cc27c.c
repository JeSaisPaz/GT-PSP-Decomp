/* GT PSP EBOOT 0x001cc27c - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001cc27c(u32 value, u32 value2)
{
  u32 result;
  result = FUN_001b9668(gt_ptr_from_u32(value));
  fn_str_mlistitem_9621_001cbe68(value, result, value2);
  return;
}
