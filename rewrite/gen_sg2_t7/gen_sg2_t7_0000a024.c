/* GT PSP EBOOT 0x0000a024 - leaf helper */
#include "gen_sg2_t7.h"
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

float gen_sg2_t7_0000a024(float value, float value2, GenObj_sg2_t7_arg2_f366fe *object3, u32 value4, u32 value5, s32 value6)
{
  GenObj_sg2_t7_0000a024_ptr *entry;
  entry = (GenObj_sg2_t7_0000a024_ptr *) (((u8 *) GT_LOAD_P(GenObj_sg2_t7_0000a024_ptr, object3->f_0)) + (((value6 - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_t7_0000a024_ptr, object3->f_0)->f_8) + (-1))) * 0x10) * 4));
  gen_callee_79aeaa_001d7078(gt_fpu_from_bits(entry->f_0_u32), gt_fpu_from_bits(entry->f_4), entry->f_8, entry->f_c, value4, value5);
  gen_callee_e7eb5a_001d6ea0(value, value2, GenMulF((float) entry->f_8, GT_LOAD_P(GenObj_sg2_t7_0000a024_ptr, object3->f_0)->f_0), GenMulF((float) entry->f_c, ((float *) GT_LOAD_P(GenObj_sg2_t7_0000a024_ptr, object3->f_0))[1]), value4, value5);
  return GenMulF((float) entry->f_8, GT_LOAD_P(GenObj_sg2_t7_0000a024_ptr, object3->f_0)->f_0);
}
