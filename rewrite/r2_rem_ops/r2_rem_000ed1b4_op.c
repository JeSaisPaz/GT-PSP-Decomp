/* GT PSP EBOOT 0x000ed1b4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

float r2_rem_000ed1b4_op(GenObj_rem_arg0_836880 *value, GenObj_rem_arg1_e295ef *value2)
{
  GenFrame_000ed1b4 frame;
  GenObj_rem_000ed1b4_tmp *entry;
  float fvalue;
  s32 idx;
  fvalue = 0.0f;
  if (value2->f_4 != 0)
  {
    gen_callee_4aac8e_000c10b8(frame.f_20, value2->f_4, 6);
    idx = ((s32) value->f_30) - 1;
    if (idx < 0)
    {
      idx = (s32) (frame.f_20[0] - 1U);
    }
    entry = gen_callee_b991ae_000c10c4(frame.f_20, idx);
    fvalue = GenAbsF(entry->f_18);
  }
  return fvalue;
}
