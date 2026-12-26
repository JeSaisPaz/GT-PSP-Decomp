/* GT PSP EBOOT 0x003bf3ec - leaf helper */
#include "gen_bulk2_38_e.h"

void *gen_38_e_003bf3ec(GenObj_38_e_arg0_5f5451 *value)
{
  GenObj_38_e_003bf3ec_ptr *entry;
  entry = gen_callee_0035e344(8);
  GT_STORE_P(entry->f_0 , gen_tbl_004c1100);
  entry->f_4 = value->f_4;
  return entry;
}
