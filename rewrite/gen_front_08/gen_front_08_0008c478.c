/* GT PSP EBOOT 0x0008c478 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008c478(u32 value, void *value2)
{
  GenObj_front_08_0008c478_tmp *entry;
  u32 word;
  (void) value;
  entry = gen_callee_a3b244_0008b550(gt_ptr_from_u32(value));
  word = entry->f_a0;
  gen_callee_47844c_000d17a0(value2, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
  return;
}
