/* GT PSP EBOOT 0x00275354 - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_00275354(u32 *object, GenObj_26_b_arg1_0ee95d *object2)
{
  GenFrame_00275354 frame;
  GenObj_26_b_00275354_ptr *entry;
  GenObj_26_b_00275354_ptr2 *entry2;
  entry2 = GT_LOAD_P(GenObj_26_b_00275354_ptr2, object2->f_0);
  if (entry2 == 0)
  {
    gen_callee_00257b7c(gen_str_004ace38);
  }
  GT_LOAD_FN(GenVfn_00275354_1, GT_LOAD_P(GenVt_00275354_ptr2, entry2->f_0)->f_5c)(frame.f_2c, entry2);
  entry = gen_callee_00257c20(0x18, 4);
  gen_callee_00272acc(entry);
  GT_STORE_P(entry->f_0 , gen_tbl_004b2b88);
  gen_callee_0026572c(((void *) entry) + 0x14, frame.f_2c);
  GT_STORE_P(frame.f_30 , entry);
  gen_callee4_00257ab8(frame.f_28, &frame.f_30);
  if (object != frame.f_28)
  {
    gen_callee_00257ad8(object, frame.f_28[0]);
  }
  gen_callee_002579ec(frame.f_28);
  gen_callee_00265d68(frame.f_2c);
  return;
}
