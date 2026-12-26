/* GT PSP EBOOT 0x00266fbc - leaf helper */
#include "gen_bulk2_26_misc.h"

void gen_26_misc_00266fbc(GenObj_26_misc_arg0_156289 *value)
{
  GenFrame_00266fbc frame;
  s32 state;
  u32 *handle;
  GT_STORE_P(frame.f_1c[0] , gen_arru8_00570fdc);
  gen_callee_003eaf60(frame.f_1c, ((void *) value) + 0x1c);
  handle = GT_LOAD_P(void, frame.f_1c[0]) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee2_0035c804(GT_LOAD_P(void, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, frame.f_20);
  }
  value->f_20 = 0;
  return;
}
