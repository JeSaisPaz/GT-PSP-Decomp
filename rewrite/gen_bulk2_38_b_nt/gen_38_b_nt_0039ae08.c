/* GT PSP EBOOT 0x0039ae08 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void *gen_38_b_nt_0039ae08(GenObj_38_b_nt_arg0_5f5451 *value)
{
  GenObj_38_b_nt_0039ae08_ptr *entry;
  entry = gen_callee_0035e344(8);
  GT_STORE_P(entry->f_0 , gen_tbl_004bc140);
  entry->f_4 = value->f_4;
  return entry;
}
