/* GT PSP EBOOT 0x003e0120 - leaf helper */
#include "gen_bulk2_3d_d.h"

void gen_3d_d_003e0120(GenObj_3d_d_arg0_f1fada *value, s32 value2)
{
  s32 state;
  GenObj_3d_d_003e0120_tmp2 *entry;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_003304e0(((void *) value) + 0xc);
  entry = GT_LOAD_P(GenObj_3d_d_003e0120_tmp2, value->f_8);
  if (entry != 0)
  {
    state = entry->f_14;
    while (value2 != state)
    {
      entry = GT_LOAD_P(GenObj_3d_d_003e0120_tmp2, entry->f_8);
      if (entry == 0)
        goto label_1;
      state = entry->f_14;
    }

    gen_callee_003dfda8(value, entry);
  }
  label_1:
  gen_callee3_0033057c(((void *) value) + 0xc);

  return;
}
