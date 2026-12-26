/* GT PSP EBOOT 0x000ab350 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000ab350_op(GenObj_rem_arg0_8826a0 *value, s32 value2)
{
  GenObj_rem_000ab350_fval *entry;
  GenObj_rem_000ab350_fval2 *entry2;
  s32 offset;
  float fvalue;
  if (GT_LOAD_P(void, value->f_8) != 0)
  {
    if ((GT_LOAD_P(GenObj_rem_000ab350_fval, value->f_c) != 0) && ((*((s32 *) (((void *) GT_LOAD_P(void, value->f_8)) + (value2 * 4)))) != 0))
    {
      entry = ((void *) GT_LOAD_P(GenObj_rem_000ab350_fval, value->f_c)) + (value2 * 0x40);
      fvalue = entry->f_38;
      offset = 0;
      entry2 = (void *) entry;
      do
      {
        offset = offset + 1;
        entry2->f_0 = entry2->f_0 + (fvalue * entry2->f_c);
        entry2 = ((void *) entry2) + 4;
      }
      while (offset != 3);
      entry->f_20 = entry->f_20 + (fvalue * entry->f_2c);
    }
  }
  return;
}
