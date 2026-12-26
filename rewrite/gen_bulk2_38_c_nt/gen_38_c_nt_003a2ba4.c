/* GT PSP EBOOT 0x003a2ba4 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

u32 gen_38_c_nt_003a2ba4(GenObj_38_c_nt_arg0_22dc19 *object, u32 *object2)
{
  GenObj_38_c_nt_003a2ba4_ptr *entry;
  GenObj_38_c_nt_003a2ba4_tmp *entry2;
  u32 word;
  u32 word2;
  entry = gen_callee_002ed060(0x20);
  if (entry != 0)
  {
    entry2 = GT_LOAD_P(GenObj_38_c_nt_003a2ba4_tmp, object->f_0);
    word2 = *object2;
    GT_STORE_P(entry->f_0 , gen_tbl_004bd748);
    GT_STORE_P(entry->f_4 , entry2);
    GT_STORE_P(entry->f_8 , entry2);
    GT_STORE_P(entry->f_c , entry2);
    entry->f_10 = entry2->f_40;
    word = entry2->f_44;
    entry->f_18 = 1;
    entry->f_14 = word;
    entry->f_1c = word2;
  }
  return gt_u32_from_ptr(entry);
}
