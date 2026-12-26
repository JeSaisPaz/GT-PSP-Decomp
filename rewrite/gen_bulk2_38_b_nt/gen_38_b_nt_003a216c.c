/* GT PSP EBOOT 0x003a216c - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_003a216c(GenObj_38_b_nt_arg0_61084a *value)
{
  s32 state;
  GenObj_38_b_nt_003a216c_tmp2 *entry;
  entry = GT_LOAD_P(GenObj_38_b_nt_003a216c_tmp2, value->f_8);
  if (entry != 0)
  {
    gen_callee_002f58f0(entry, value->f_10);
    state = gen_callee_002f3fec(entry);
    if (state == 0)
    {
      gen_callee_002f5010(entry, 0);
      gen_callee_002f53dc(GT_LOAD_P(GenObj_38_b_nt_GenObjNest_003a216c_1, entry->f_68)->f_0, GT_LOAD_P(GenObj_38_b_nt_GenObjNest_003a216c_1, entry->f_68), 0, 0);
      return;
    }
  }
  return;
}
