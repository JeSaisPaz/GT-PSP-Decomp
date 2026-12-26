/* GT PSP EBOOT 0x003ceeb4 - leaf helper */
#include "gen_bulk2_38_f.h"

u32 gen_38_f_003ceeb4(u32 value, u32 *object2)
{
  GenObj_38_f_003ceeb4_ptr *entry;
  u32 word;
  entry = gen_callee_002ed060(0xc);
  if (entry != 0)
  {
    word = *object2;
    GT_STORE_P(entry->f_0 , gen_tbl_004c14c8);
    entry->f_8 = word;
    entry->f_4 = value;
  }
  return gt_u32_from_ptr(entry);
}
