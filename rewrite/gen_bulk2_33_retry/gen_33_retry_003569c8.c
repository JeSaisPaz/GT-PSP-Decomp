/* GT PSP EBOOT 0x003569c8 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_003569c8(void)
{
  GenObj_33_retry_003569c8_ptr *entry;
  entry = gen_callee_5ca759_0035de98(4);
  GT_STORE_P(entry->f_0 , gen_tbl_004d7e58);
  gen_callee_eea227_fix950b7f_0035e498(entry, gen_tbl_004d7e34, gen_func_0035e40c);
}
