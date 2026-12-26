/* GT PSP EBOOT 0x0033c718 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

u32 gen_2c_u_nt_0033c718(GenObj_2c_u_nt_arg0_599825 *object)
{
  s32 state;
  GenObj_2c_u_nt_0033c718_ptr *entry;
  s32 state2;
  gen_callee2_003304e0(((void *) object) + 0x12c);
  state = GT_LOAD_FN(GenVfn_0033c718_1, GT_LOAD_P(GenVt_0033c718_object, object->f_0)->f_bc)(object);
  if (state != 0)
  {
    GT_LOAD_FN(GenVfn_0033c718_2, GT_LOAD_P(GenVt_0033c718_object, object->f_0)->f_48)(object);
  }
  state2 = GT_LOAD_FN(GenVfn_0033c718_1, GT_LOAD_P(GenVt_0033c718_object, object->f_0)->f_a4)(object);
  if (state2 == 0)
  {
    object->f_b7 = 0;
  }
  else
  {
    entry = GT_LOAD_P(GenObj_2c_u_nt_0033c718_ptr, object->f_b0);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0033c718_2, GT_LOAD_P(GenVt_0033c718_ptr, entry->f_0)->f_4c)(entry);
    }
    object->f_b7 = 0;
  }
  return gen_callee2_0033057c(((void *) object) + 0x12c);
}
