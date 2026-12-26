/* GT PSP EBOOT 0x00278424 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00278424(GenObj_26_c_arg0_d6deff *object, GenObj_26_c_arg1_7c41d7 *object2)
{
  GenFrame_00278424 frame;
  GenObj_26_c_00278424_ptr *entry;
  GenFp_00278424_ptr2 word;
  gen_callee_00259438(frame.f_2c);
  entry = GT_LOAD_P(GenObj_26_c_00278424_ptr, object2->f_0);
  word = GT_LOAD_FN(GenFp_00278424_ptr2, GT_LOAD_P(GenVt_00278424_object, object->f_0)->f_10c);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad350);
  }
  GT_LOAD_FN(GenVfn_00278424_1, GT_LOAD_P(GenVt_00278424_ptr, entry->f_0)->f_5c)(frame.f_30, entry);
  (*word)(object, frame.f_2c, frame.f_30);
  gen_callee_00265d68(frame.f_30);
  gen_callee_002579ec(frame.f_2c);
  return (u8) (frame.f_2c[0] != 0);
}
