/* GT PSP EBOOT 0x003bfe48 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bfe48(u32 value, GenObj_38_e_arg1_3dc05e *object2, u32 *object3)
{
  u32 *handle;
  GenObj_38_e_003bfe48_ptr2 *entry;
  u32 word;
  u32 word2;
  GenObj_38_e_003bfe48_ptr3 *entry2;
  u32 word3;
  GenObj_38_e_003bfe48_ptr4 *entry3;
  GenObj_38_e_003bfe48_ptr5 *entry4;
  u32 *handle2;
  (void) value;
  entry = gen_callee_0035e344(0x2c);
  GT_STORE_P(entry->f_0 , gen_tbl_004c0590);
  handle = ((void *) entry) + 4;
  handle2 = object3;
  do
  {
    entry4 = (void *) handle2;
    entry3 = (void *) handle;
    word = entry4->f_4;
    word2 = entry4->f_8;
    word3 = entry4->f_c;
    entry3->f_0 = entry4->f_0;
    handle2 = ((void *) entry4) + 0x10;
    entry3->f_4 = word;
    entry3->f_8 = word2;
    entry3->f_c = word3;
    handle = &entry3->f_10;
  }
  while (handle2 != (((void *) object3) + 32));
  word = *handle2;
  entry3->f_14 = entry4->f_14;
  entry3->f_10 = word;
  entry2 = (void *) GT_LOAD_P(GenObj_38_e_003bfe48_ptr2, object2->f_0);
  GT_STORE_P(object2->f_0 , entry);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003bfe48_1, GT_LOAD_P(GenVt_003bfe48_ptr3, entry2->f_0)->f_4)(entry2, 0, 0, ((void *) object3) + 0x20, gt_u32_from_ptr(entry));
  return;
}
