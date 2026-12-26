/* GT PSP EBOOT 0x0039b5a0 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_0039b5a0(u32 value, GenObj_38_b_nt_arg1_b3efc0 *object2, u32 *object3)
{
  GenObj_38_b_nt_0039b5a0_ptr *entry;
  GenObj_38_b_nt_0039b5a0_ptr2 *entry2;
  (void) value;
  entry = gen_callee_0035e344(8);
  GT_STORE_P(entry->f_0 , gen_tbl_004bc140);
  entry->f_4 = *object3;
  entry2 = (void *) GT_LOAD_P(GenObj_38_b_nt_0039b5a0_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0039b5a0_1, GT_LOAD_P(GenVt_0039b5a0_ptr2, entry2->f_0)->f_4)(entry2);
  return;
}
