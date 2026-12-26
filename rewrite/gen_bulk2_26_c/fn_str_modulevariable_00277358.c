/* GT PSP EBOOT 0x00277358 - leaf helper */
#include "gen_bulk2_26_c.h"

void fn_str_modulevariable_00277358(GenObj_26_c_arg0_79bb7e *object)
{
  GenFrame_00277358 frame;
  s32 state;
  GenFp_00277358_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00277358_ptr, GT_LOAD_P(GenVt_00277358_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_004ad29c, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee_00258f74();
  if (handle != 0)
  {
    gen_callee_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  return;
}
