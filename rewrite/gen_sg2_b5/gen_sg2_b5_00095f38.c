/* GT PSP EBOOT 0x00095f38 - leaf helper */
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

void gen_sg2_b5_00095f38(u32 *object, GenObj_sg2_b5_arg1_caeccc *value2)
{
  u32 result;
  result = gt_fpu_bits(GT_LOAD_FN(GenVfn_00095f38_1, GT_LOAD_P(GenVt_00095f38_obj1, ((GenObj_sg2_b5_00095f38_obj1 *) GT_LOAD_P(void, value2->f_b04))->f_0)->f_5c)(GT_LOAD_P(void, value2->f_b04), gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0xb04)))) + 0x0)))));
  *object = result;
  return;
}
