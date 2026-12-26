/* GT PSP EBOOT 0x0028c6f8 - leaf helper */
#include "gen_bulk2_26_d.h"

void gen_26_d_0028c6f8(GenObj_26_d_arg0_e1e6e5 *object)
{
  GenFrame_0028c6f8 frame;
  s32 state;
  GenFp_0028c6f8_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0028c6f8_ptr, GT_LOAD_P(GenVt_0028c6f8_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_arru8_004ade64, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee2_00272a94();
  if (handle != 0)
  {
    gen_callee2_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    gen_callee2_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  return;
}
