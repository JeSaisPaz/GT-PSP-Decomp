/* GT PSP EBOOT 0x003bf328 - leaf helper */
#include "gen_bulk2_38_e.h"

void *gen_38_e_003bf328(GenObj_38_e_arg0_9b69ff *value)
{
  GenObj_38_e_003bf328_ptr *entry;
  u32 word;
  entry = gen_callee_0035e344(0x10);
  GT_STORE_P(entry->f_0 , gen_tbl_004c1190);
  word = value->f_c;
  entry->f_8 = value->f_8;
  entry->f_c = word;
  return entry;
}
