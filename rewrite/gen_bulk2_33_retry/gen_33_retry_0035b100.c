/* GT PSP EBOOT 0x0035b100 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_33_retry_0035b100_tmp *gen_33_retry_0035b100(GenObj_33_retry_arg0_73b37a *value)
{
  GenObj_33_retry_0035b100_tmp *entry;
  GenObj_33_retry_0035b100_tmp2 *entry2;
  entry = GT_LOAD_P(GenObj_33_retry_0035b100_tmp, value->f_c);
  if (GT_LOAD_P(GenObj_33_retry_0035b100_tmp, value->f_c) != 0)
  {
    while (GT_LOAD_P(GenObj_33_retry_0035b100_tmp, entry->f_8) != 0)
    {
      entry = GT_LOAD_P(GenObj_33_retry_0035b100_tmp, entry->f_8);
    }

    return entry;
  }
  entry = GT_LOAD_P(GenObj_33_retry_0035b100_tmp, value->f_4);
  if (value != GT_LOAD_P(void, entry->f_c))
  {
    if (entry == 0)
    {
      entry = (void *) value;
    }
    return entry;
  }
  while (entry2 = GT_LOAD_P(GenObj_33_retry_0035b100_tmp2, entry->f_4), GT_LOAD_P(void, entry2->f_c) == entry)
  {
    entry = (void *) entry2;
  }

  if (GT_LOAD_P(void, entry->f_c) == entry2)
  {
    entry2 = (void *) entry;
  }
  return (void *) entry2;
}
