/* GT PSP EBOOT 0x00305ef4 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00305ef4(GenObj_2c_i_arg0_22876d *object, void *value2, u32 value3)
{
  s32 state;
  u32 word;
  void *handle;
  gen_callee_003304e0(gen_arru8_005433c0);
  handle = ((u8 *) GT_LOAD_P(GenObj_2c_i_GenObjNest_00305ef4_1, object->f_0)) + 0xd4;
  if ((GT_LOAD_P(GenObj_2c_i_GenObjNest_00305ef4_1, object->f_0)->f_fd == '\0') || ((state = gen_callee2_003056dc(handle, value2), value2 = handle, state == 0)))
  {
    gen_callee2_0033057c(gen_arru8_005433c0, value2);
    word = 0;
  }
  else
  {
    gen_callee4_00305298(value3, handle);
    gen_callee_0033057c(gen_arru8_005433c0);
    word = 1;
  }
  return word;
}
