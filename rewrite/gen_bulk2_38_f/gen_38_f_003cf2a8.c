/* GT PSP EBOOT 0x003cf2a8 - leaf helper */
#include "gen_bulk2_38_f.h"

u32 gen_38_f_003cf2a8(u32 value, u16 *object2)
{
  u16 word;
  GenObj_38_f_003cf2a8_ptr *entry;
  entry = gen_callee_002ed060(0xc);
  if (entry != 0)
  {
    word = *object2;
    GT_STORE_P(entry->f_0 , gen_tbl_004c1500);
    entry->f_8 = word;
    entry->f_4 = value;
  }
  return gt_u32_from_ptr(entry);
}
