/* GT PSP EBOOT 0x00361608 - leaf helper */
#include "gen_bulk2_33_h.h"

void *gen_33_h_00361608(GenObj_33_h_arg0_6eb385 *value, u32 value2, u32 value3)
{
  GenObj_33_h_00361608_ptr *entry;
  u32 word;
  entry = gen_callee_0035e344(0x10);
  word = value->f_18;
  entry->f_4 = value2;
  entry->f_0 = word;
  entry->f_8 = value3;
  GT_STORE_P(value->f_18_ptr , (void *) entry);
  entry->f_c = 0;
  return entry;
}
