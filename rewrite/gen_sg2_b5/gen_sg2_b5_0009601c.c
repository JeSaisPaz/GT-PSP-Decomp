/* GT PSP EBOOT 0x0009601c - leaf helper */
#include "gen_sg2_b5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b5_0009601c(u32 *object, GenObj_sg2_b5_arg1_caeccc *value2)
{
  u32 result;
  result = gt_fpu_bits(GT_LOAD_FN(GenVfn_0009601c_1, GT_LOAD_P(GenVt_0009601c_obj1, ((GenObj_sg2_b5_0009601c_obj1 *) GT_LOAD_P(void, value2->f_b04))->f_0)->f_6c)(GT_LOAD_P(void, value2->f_b04), gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0xb04)))) + 0x0)))));
  *object = result;
  return;
}
