/* GT PSP EBOOT 0x00236330 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00236330(float value_float, GenObj_save_23_arg1_156289 *value2)
{
  u32 value = gt_fpu_bits(value_float);
  value2->f_20 = value;
  return;
}
