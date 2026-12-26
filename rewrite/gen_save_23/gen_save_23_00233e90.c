/* GT PSP EBOOT 0x00233e90 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00233e90(void *value)
{
  GenFrame_00233e90 frame;
  frame.f_20[0] = gen_callee_c8ccdb_00233dd0(0);
  gen_callee_e7f6ce_00272ab4(value, frame.f_20);
  return;
}
