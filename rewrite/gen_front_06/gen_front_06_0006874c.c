/* GT PSP EBOOT 0x0006874c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006874c(GenObj_front_06_arg0_3c69e2 *value)
{
  GenObj_front_06_0006874c_tmp *entry;
  entry = GT_LOAD_P(GenObj_front_06_0006874c_tmp, value->f_4);
  gen_callee_53d556_00391120(((void *) entry) + 0x1f4, entry->f_1fc);
  GT_STORE_P(entry->f_204_ptr1 , ((void *) entry) + 0x1f8);
  entry->f_208 = 0;
  GT_STORE_P(entry->f_200_ptr1 , ((void *) entry) + 0x1f8);
  entry->f_1fc = 0;
  return;
}
