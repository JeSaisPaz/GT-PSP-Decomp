/* GT PSP EBOOT 0x00265d84 - leaf helper */
#include "gen_bulk2_26_misc.h"

void *gen_26_misc_00265d84(void *value, u32 value2, GenObj_26_misc_arg2_44b60c *object3)
{
  GenFrame_00265d84 frame;
  GenObj_26_misc_00265d84_ptr *entry;
  GenObj_26_misc_00265d84_ptr2 *entry2;
  (void) value2;
  entry2 = GT_LOAD_P(GenObj_26_misc_00265d84_ptr2, object3->f_0);
  if (entry2 == 0)
  {
    gen_callee_00257b7c(gen_str_004ac44c);
  }
  GT_LOAD_FN(GenVfn_00265d84_1, GT_LOAD_P(GenVt_00265d84_ptr2, entry2->f_0)->f_5c)(frame.f_2c, entry2);
  entry = gen_callee_00257c20(0x18, 4);
  gen_callee_00272acc(entry);
  GT_STORE_P(entry->f_0 , gen_tbl_004b2b88);
  gen_callee_0026572c(((void *) entry) + 0x14, frame.f_2c);
  GT_STORE_P(frame.f_30 , entry);
  gen_callee_00257ab8(frame.f_28, &frame.f_30);
  gen_callee_00257a78(value, frame.f_28);
  gen_callee2_002579ec(frame.f_28);
  gen_callee_00265d68(frame.f_2c);
  return value;
}
