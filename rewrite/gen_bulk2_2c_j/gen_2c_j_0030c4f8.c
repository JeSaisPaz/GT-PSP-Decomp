/* GT PSP EBOOT 0x0030c4f8 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030c4f8(u32 value, GenObj_2c_j_arg1_341ba6 *value2)
{
  GenObj_2c_j_0030c4f8_ptr *entry;
  (void) value;
  entry = (void *) GT_LOAD_P(void, value2->f_c_ptr);
  value2->f_c = 0;
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0030c4f8_1, GT_LOAD_P(GenVt_0030c4f8_ptr, entry->f_0)->f_14)(entry, value2);
  gen_callee_00314088(entry);
  return;
}
