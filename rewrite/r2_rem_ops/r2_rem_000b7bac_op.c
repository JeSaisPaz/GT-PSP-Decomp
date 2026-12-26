/* GT PSP EBOOT 0x000b7bac - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

float r2_rem_000b7bac_op(u32 value, GenObj_rem_arg1_832c51 *value2, u32 *object3)
{
  u32 word;
  GenObj_rem_000b7bac_tmp2 *entry;
  float fvalue;
  (void) value;
  entry = (void *) GT_LOAD_P(void, value2->f_24_ptr);
  if (entry->f_12 == '\x03')
  {
    fvalue = entry->f_1c;
    if (GT_LOAD_P(GenObj_rem_GenObjNest_000b7bac_1, value2->f_8)->f_6c4 < fvalue)
    {
      word = 0;
    }
    else
    {
      word = 1;
    }
  }
  else
    if (entry->f_12 == '\x04')
  {
    fvalue = entry->f_1c;
    if (entry->f_18 <= entry->f_1c)
    {
      fvalue = entry->f_18;
    }
    if (GT_LOAD_P(GenObj_rem_GenObjNest_000b7bac_1, value2->f_8)->f_6c4 < fvalue)
    {
      word = 0;
    }
    else
    {
      word = 1;
    }
  }
  else
  {
    fvalue = entry->f_1c;
    word = 0;
  }
  if (object3 != 0)
  {
    *object3 = word;
  }
  return fvalue;
}
