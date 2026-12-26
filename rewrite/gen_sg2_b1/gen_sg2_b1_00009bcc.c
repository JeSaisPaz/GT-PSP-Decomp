/* GT PSP EBOOT 0x00009bcc - leaf helper */
#include "gen_sg2_b1.h"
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

void gen_sg2_b1_00009bcc(GenObj_sg2_b1_arg0_4ba686 *value, s32 value2)
{
  s32 state;
  GenObj_sg2_b1_00009bcc_ptr *entry;
  GenObj_sg2_b1_00009bcc_tmp2 *entry2;
  s32 offset;
  if (value2 < 10)
  {
    offset = 0;
    if ((-1) < value2)
    {
      offset = value2 * 3;
    }
    entry2 = ((void *) value) + ((offset + 5) * 4);
    state = GT_LOAD_FN(GenVfn_00009bcc_1, GT_LOAD_P(GenVt_00009bcc_obj1, ((GenObj_sg2_b1_00009bcc_obj1 *) GT_LOAD_P(s32, entry2->f_180))->f_0)->f_1a4)(((GenObj_sg2_b1_00009bcc_obj1 *) GT_LOAD_P(s32, entry2->f_180)), value2);
    if (state == 0)
    {
      GT_LOAD_FN(GenVfn_00009bcc_2, GT_LOAD_P(GenVt_00009bcc_obj1, ((GenObj_sg2_b1_00009bcc_obj1 *) GT_LOAD_P(s32, entry2->f_180))->f_0)->f_1a8)(GT_LOAD_P(s32, entry2->f_180), 1);
      value = ((void *) value) + ((offset + 6) * 4);
      gen_callee_402ebf_0020b0cc(GT_LOAD_P(s32, entry2->f_180), 0, 0.0f);
      entry = GT_LOAD_P(GenObj_sg2_b1_00009bcc_ptr, value->f_180);
      GT_LOAD_FN(GenVfn_00009bcc_2, GT_LOAD_P(GenVt_00009bcc_ptr, entry->f_0)->f_1a8)(entry, 1);
      gen_callee_7cd456_0020b0cc(GT_LOAD_P(GenObj_sg2_b1_00009bcc_ptr, value->f_180), 0, 0.0f);
      return;
    }
  }
  return;
}
