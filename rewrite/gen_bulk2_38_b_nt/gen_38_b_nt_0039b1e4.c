/* GT PSP EBOOT 0x0039b1e4 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_0039b1e4(u32 value, GenObj_38_b_nt_arg1_d9ee1d *object2, GenObj_38_b_nt_arg2_b293d0 *object3)
{
  GenObj_38_b_nt_0039b1e4_ptr *entry;
  u32 word;
  u32 word2;
  GenObj_38_b_nt_0039b1e4_ptr2 *entry2;
  u32 word3;
  GenObj_38_b_nt_arg2_b293d0 *entry3;
  u32 *handle;
  u32 *handle2;
  (void) value;
  entry = gen_callee_0035e344(0x78);
  GT_STORE_P(entry->f_0 , gen_tbl_004bc7f8);
  handle2 = ((void *) object3) + 0x70;
  entry3 = ((void *) entry) + 4;
  do
  {
    word = object3->f_4;
    word2 = object3->f_8;
    word3 = object3->f_c;
    entry3->f_0 = object3->f_0;
    object3 = ((void *) object3) + 0x10;
    handle = ((void *) entry3) + 0x10;
    entry3->f_4 = word;
    entry3->f_8 = word2;
    entry3->f_c = word3;
    entry3 = (void *) handle;
  }
  while (((void *) object3) != handle2);
  *handle = object3->f_0;
  entry2 = (void *) GT_LOAD_P(GenObj_38_b_nt_0039b1e4_ptr, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0039b1e4_1, GT_LOAD_P(GenVt_0039b1e4_ptr2, entry2->f_0)->f_4)(entry2, 0, 0, 0, gt_u32_from_ptr(entry));
  return;
}
