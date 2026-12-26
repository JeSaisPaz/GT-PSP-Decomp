/* GT PSP EBOOT 0x00230e98 - leaf helper */
#include "gen_save_23.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00230e98(GenObj_save_23_arg0_e512aa *value, u32 value2)
{
  gen_callee_dc4410_00230dbc((value->f_24), gt_fpu_from_bits(0), gt_fpu_from_bits(0x3f800000), value, value2);
  return;
}
