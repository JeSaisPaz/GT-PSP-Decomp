/* GT PSP EBOOT 0x0005b1f0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005b1f0(float value_float, GenObj_front_04_arg1_4b32dd *object2)
{
  u32 value = gt_fpu_bits(value_float);
  GenObj_front_04_0005b1f0_tmp *entry;
  GT_LOAD_P(GenObj_front_04_GenObjNest_0005b1f0_1, object2->f_0)->f_4630 = value;
  entry = gen_callee_7a0721_0005b0b8(object2);
  entry->f_8 = value;
  return gt_u32_from_ptr(entry);
}
