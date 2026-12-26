/* GT PSP EBOOT 0x00342c78 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_00342c78(GenObj_33_a_nt_arg0_e5527d *object, u16 value2, void *value3)
{
  s32 state;
  GenObj_33_a_nt_00342c78_ptr *entry;
  s32 *handle;
  if (((s8) object->f_8c) != '\0')
  {
    state = gen_callee_00476e58(((void *) object) + 0x70, value2, 0x2000, 500000, 0x1e, 5, 0);
    if ((-1) < state)
    {
      entry = (GenObj_33_a_nt_00342c78_ptr *) GT_LOAD_FN(GenVfn_00342c78_1, GT_LOAD_P(GenVt_00342c78_object, object->f_0)->f_a0)(object, 0x2400);
      handle = ((void *) entry) + 4;
      entry->f_0 = state;
      gen_callee2_0033b8c0(handle, ((void *) object) + 0x70);
      gen_callee_0033ba3c(handle, value2);
      entry->f_30 = 1;
      entry->f_31 = 1;
      gen_callee_00342904(object, entry);
      gen_callee_0033b7cc(value3, handle);
      return 1;
    }
    if (state == (-0x7fbef8f6))
    {
      gen_callee_00476e00(value2, 0);
      return 0;
    }
  }
  return 0;
}
