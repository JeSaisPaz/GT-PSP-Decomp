/* GT PSP EBOOT 0x0031d8f0 - leaf helper */
#include "gen_bulk2_2c_o.h"

u32 gen_2c_o_0031d8f0(GenObj_2c_o_arg0_29a010 *object, void *object2)
{
  s32 state;
  u32 word;
  state = gen_callee_00331fd8(GT_LOAD_P(void, object->f_0), object2);
  word = 0;
  if (state == 0)
  {
    word = object->f_4;
  }
  return word;
}
