/* GT PSP EBOOT 0x003b5aa8 - leaf helper */
#include "gen_bulk2_38_d.h"

void *gen_38_d_003b5aa8(GenObj_38_d_arg0_c70445 *value)
{
  GenObj_38_d_003b5aa8_ptr *entry;
  entry = gen_callee_0035e344(8);
  GT_STORE_P(entry->f_0 , gen_tbl_004bfcc8);
  entry->f_4 = value->f_4;
  return entry;
}
