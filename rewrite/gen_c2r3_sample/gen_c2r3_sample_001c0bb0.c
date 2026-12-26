/* GT PSP EBOOT 0x001c0bb0 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001c0bb0(GenObj_c2r3_sample_arg0_a4eeab *value)
{
  GenObj_c2r3_sample_001c0bb0_tmp *entry;
  GenObj_c2r3_sample_001c0bb0_tmp2 *entry2;
  entry2 = GT_LOAD_P(GenObj_c2r3_sample_001c0bb0_tmp2, value->f_44);
  if (entry2 != 0)
  {
    entry = GT_LOAD_P(GenObj_c2r3_sample_001c0bb0_tmp, entry2->f_c);
    while (1)
    {
      if (entry == 0)
      {
        entry2 = GT_LOAD_P(GenObj_c2r3_sample_001c0bb0_tmp2, entry2->f_18);
      }
      else
      {
        do
        {
          gen_c2r3_sample_001c0bb0((void *) entry);
          entry = GT_LOAD_P(GenObj_c2r3_sample_001c0bb0_tmp, entry->f_54);
        }
        while (entry != 0);
        entry2 = GT_LOAD_P(GenObj_c2r3_sample_001c0bb0_tmp2, entry2->f_18);
      }
      if (entry2 == 0)
        break;
      entry = GT_LOAD_P(GenObj_c2r3_sample_001c0bb0_tmp, entry2->f_c);
    }

  }
  gen_callee_0027924c(value);
  return;
}
