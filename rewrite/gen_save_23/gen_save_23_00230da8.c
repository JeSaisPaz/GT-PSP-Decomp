/* GT PSP EBOOT 0x00230da8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00230da8(GenObj_save_23_arg0_e512aa *value, void *object2)
{
  gen_callee_41de50_00230d78(value->f_24, gt_fpu_from_bits(0), gt_fpu_from_bits(0x3f800000), gt_u32_from_ptr(value), gt_u32_from_ptr(object2));
  return;
}
