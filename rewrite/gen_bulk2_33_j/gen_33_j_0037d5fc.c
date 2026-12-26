/* GT PSP EBOOT 0x0037d5fc - leaf helper */
#include "gen_bulk2_33_j.h"

void *gen_33_j_0037d5fc(u32 value, u32 value2)
{
  GenObj_33_j_0037d5fc_tmp *entry;
  entry = gen_callee_0037e260(value, 1);
  entry->f_10 = 1;
  entry->f_14 = value2;
  return entry;
}
