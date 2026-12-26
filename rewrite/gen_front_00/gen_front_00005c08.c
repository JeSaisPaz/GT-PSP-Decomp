/* GT PSP EBOOT 0x00005c08 - leaf helper */
#include "gen_front_00.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00005c08(GenObj_front_arg0_63aece *value, u32 value2)
{
  GenObj_front_00005c08_ptr *entry;
  entry = GT_LOAD_P(GenObj_front_00005c08_ptr, value->f_118);
  if (entry->f_0 != 0)
  {
    gen_callee_0005a314(((float) entry->f_8) / gen_fdata_004da764, ((float) entry->f_c) / gen_fdata_004da760, ((float) entry->f_10) / gen_fdata_004da764, ((float) entry->f_14) / gen_fdata_004da760, gt_fpu_from_bits(entry->f_18), entry->f_0);
  }
  gen_callee_001a5ddc(value2, value);
  return;
}
