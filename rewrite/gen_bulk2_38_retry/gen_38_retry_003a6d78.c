/* GT PSP EBOOT 0x003a6d78 - leaf helper */
#include "gen_bulk2_38_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_38_retry_003a6d78(GenObj_38_retry_arg0_598277 *value, void *value2)
{
  if (value != value2)
  {
    GT_STORE_P(value->f_a4 , gen_tbl_004bdaa8);
    while ((((void *) value) + 0xac) != value2)
    {
      GT_STORE_P(value->f_150 , gen_tbl_004bdaa8);
      value = ((void *) value) + 0xac;
    }

  }
  return;
}
