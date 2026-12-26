/* GT PSP EBOOT 0x003bf464 - leaf helper */
#include "gen_bulk2_38_e.h"

void *gen_38_e_003bf464(GenObj_38_e_arg0_ecf8f3 *value)
{
  GenObj_38_e_003bf464_ptr *entry;
  entry = gen_callee_0035e344(8);
  GT_STORE_P(entry->f_0 , gen_tbl_004c1028);
  entry->f_4 = value->f_4;
  return entry;
}
