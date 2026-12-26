/* GT PSP EBOOT 0x002cfa8c - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002cfa8c(u32 value, u32 value2, u32 value3)
{
  GenObj_2c_a_002cfa8c_tmp *entry;
  u32 result;
  (void) value2;
  entry = gen_callee_002cf9e4(gt_ptr_from_u32(value), value2);
  if (((entry == 0) || (((s32) value3) < 0)) || (entry->f_10 <= value3))
  {
    return 0;
  }
  result = gen_callee_002cf93c(value, *((u32 *) ((((void *) entry) + (value3 * 4)) + 0x14)));
  return result;
}
