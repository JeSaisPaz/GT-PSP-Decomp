/* GT PSP EBOOT 0x0032be44 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032be44(GenObj_2c_r_arg0_d03d33 *value, void *object2, u32 value3, void *object4)
{
  s32 state;
  if ((value->f_c < 0) || ((state = gen_callee_00476e80(value->f_c, object2, value3, object4), state < 0)))
  {
    return 0;
  }
  return 1;
}
