/* GT PSP EBOOT 0x0030ca7c - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030ca7c(GenObj_2c_j_arg0_ca58b4 *value, GenObj_2c_j_arg1_01c4e2 *value2)
{
  GenObj_2c_j_0030ca7c_tmp *entry;
  GenObj_2c_j_0030ca7c_ptr *entry2;
  entry2 = GT_LOAD_P(GenObj_2c_j_0030ca7c_ptr, value->f_5c);
  if (entry2 != 0)
  {
    entry = GT_LOAD_P(GenObj_2c_j_0030ca7c_tmp, entry2->f_0);
    while (1)
    {
      if ((value2->f_f0 < entry->f_f0) || (((value2->f_f0 <= entry->f_f0) && (value2->f_f4 < entry->f_f4)) || ((entry2 = GT_LOAD_P(GenObj_2c_j_0030ca7c_ptr, entry2->f_8), entry2 == 0))))
        break;
      entry = GT_LOAD_P(GenObj_2c_j_0030ca7c_tmp, entry2->f_0);
    }

  }
  gen_callee_00330888(((void *) value2) + 4);
  value2->f_a4 = 2;
  gen_callee_0031bc10(((void *) value) + 0x58, entry2, ((void *) value2) + 0x3c);
  gen_callee_00330b24(((void *) value2) + 4);
  gen_callee_00324c74(((void *) value) + 0x64);
  return;
}
