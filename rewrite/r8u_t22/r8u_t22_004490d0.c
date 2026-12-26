/* GT PSP EBOOT 0x004490d0 - leaf helper */
#include "r8u_t22.h"

void r8u_t22_004490d0(u32 value, GenObj_t22_arg1_4fce55 *object2, GenObj_t22_arg2_cd63f9 *object3)
{
  GenObj_t22_004490d0_ptr *entry;
  GenObj_t22_004490d0_ptr2 *entry2;
  u32 word;
  (void) value;
  entry = gen_callee_0035e344(0x10);
  GT_STORE_P(entry->f_0 , gen_tbl_004d52c8);
  word = object3->f_4;
  entry->f_8 = object3->f_0;
  entry->f_c = word;
  entry2 = (void *) GT_LOAD_P(GenObj_t22_004490d0_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_004490d0_1, GT_LOAD_P(GenVt_004490d0_ptr2, entry2->f_0)->f_4)(entry2);
  return;
}
