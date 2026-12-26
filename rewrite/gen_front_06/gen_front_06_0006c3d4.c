/* GT PSP EBOOT 0x0006c3d4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006c3d4(GenObj_front_06_arg0_4692d2 *value)
{
  GenFrame_0006c3d4 frame;
  GenObj_front_06_0006c3d4_tmp *entry;
  entry = GT_LOAD_P(GenObj_front_06_0006c3d4_tmp, value->f_c);
  if (0.001f < GenAbsF(entry->f_84))
  {
    gen_callee_3edcba_0034b174(GenMulF(entry->f_84, 0.017453292f), frame.f_50);
    gen_callee_9e8e65_00349bc4(GT_LOAD_P(GenObj_front_06_0006c3d4_tmp, value->f_c), frame.f_50);
    entry = GT_LOAD_P(GenObj_front_06_0006c3d4_tmp, value->f_c);
  }
  entry->f_84_u32 = GenBitsF32((u32) 0);
  return;
}
