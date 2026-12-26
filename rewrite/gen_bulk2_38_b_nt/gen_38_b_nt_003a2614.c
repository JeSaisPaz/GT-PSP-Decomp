/* GT PSP EBOOT 0x003a2614 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u32 gen_38_b_nt_003a2614(GenObj_38_b_nt_arg0_4c8a72 *object)
{
  GenObj_38_b_nt_003a2614_ptr *entry;
  GenObj_38_b_nt_003a2614_tmp *entry2;
  u32 word;
  entry = gen_callee_002ed060(0x1c);
  if (entry != 0)
  {
    entry2 = GT_LOAD_P(GenObj_38_b_nt_003a2614_tmp, object->f_0);
    GT_STORE_P(entry->f_0 , gen_tbl_004bd710);
    GT_STORE_P(entry->f_4 , entry2);
    GT_STORE_P(entry->f_8 , entry2);
    GT_STORE_P(entry->f_c , entry2);
    entry->f_10 = entry2->f_40;
    word = entry2->f_44;
    entry->f_18 = 1;
    entry->f_14 = word;
  }
  return gt_u32_from_ptr(entry);
}
