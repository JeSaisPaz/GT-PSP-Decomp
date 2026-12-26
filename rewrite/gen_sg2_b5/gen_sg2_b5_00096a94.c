/* GT PSP EBOOT 0x00096a94 - leaf helper */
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

void gen_sg2_b5_00096a94(float fvalue, GenObj_sg2_b5_arg1_cb3976 *value2, u32 value3)
{
  GenObj_sg2_b5_00096a94_tmp *entry;
  u32 *handle;
  value2->f_b04 = value3;
  value2->f_afc = fvalue;
  value2->f_b00 = value2->f_b00 + gt_fpu_trunc_w(GenMulF(fvalue, 1000.0f));
  if ((GT_LOAD_P(GenObj_sg2_b5_00096a94_tmp, value2->f_20) != 0) && ((entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b5_00096a94_tmp, value2->f_20)->f_8_ptr1), entry != 0)))
  {
    handle = GT_LOAD_P(void, entry->f_68);
    gen_callee_ef0131_002f4214(*handle, handle, value2);
  }
  if (GT_LOAD_P(GenObj_sg2_b5_00096a94_tmp, value2->f_68) == 0)
  {
    return;
  }
  handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b5_00096a94_tmp, value2->f_68)->f_68);
  gen_callee_ef0131_002f4214(*handle, handle, value2);
  return;
}
