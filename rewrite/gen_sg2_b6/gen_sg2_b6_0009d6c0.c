/* GT PSP EBOOT 0x0009d6c0 - leaf helper */
#include "gen_sg2_b6.h"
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

void gen_sg2_b6_0009d6c0(float value, GenObj_sg2_b6_arg1_bf35fc *value2, s32 value3, u32 value4, u32 value5, u32 value6)
{
  s32 state;
  u32 result;
  state = GT_LOAD_FN(GenVfn_0009d6c0_1, GT_LOAD_P(GenVt_0009d6c0_obj1, ((GenObj_sg2_b6_0009d6c0_obj1 *) ((void *) ((void *) (((u8 *) GT_LOAD_P(void, value2->f_8)) + ((*((s16 *) ((void *) (((u8 *) GT_LOAD_P(void, value2->f_10)) + (value3 * 2))))) * 0x430)))))->f_0)->f_7c)(((GenObj_sg2_b6_0009d6c0_obj1 *) ((void *) ((void *) (((u8 *) GT_LOAD_P(void, value2->f_8)) + ((*((s16 *) ((void *) (((u8 *) GT_LOAD_P(void, value2->f_10)) + (value3 * 2))))) * 0x430))))), 0, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), value6);
  if (state == 0)
  {
    return;
  }
  result = gen_callee_53b526_00148ff8(value2->f_54, value3);
  gen_callee_06c6f9_0013c610(value, result);
  return;
}
