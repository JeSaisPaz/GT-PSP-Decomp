/* GT PSP EBOOT 0x00095d84 - leaf helper */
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

void gen_sg2_b5_00095d84(GenObj_sg2_b5_arg0_4c3f07 *object, u32 value2)
{
  GenObj_sg2_b5_00095d84_ptr *entry;
  float fvalue;
  entry = (void *) GT_LOAD_FN(GenVfn_00095d84_1, GT_LOAD_P(GenVt_00095d84_object, object->f_0)->f_44)(object, gt_ptr_from_u32(value2));
  if (entry == 0)
  {
    return;
  }
  fvalue = (float) GT_LOAD_FN(GenVfn_00095d84_2, GT_LOAD_P(GenVt_00095d84_ptr, entry->f_0)->f_8)(entry);
  gen_callee_f7337c_00352128(GenMulF(fvalue, 57.295776f));
  return;
}
