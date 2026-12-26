/* GT PSP EBOOT 0x0031a390 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031a390(void *value, u8 value2)
{
  s32 state;
  if (value != 0)
  {
    state = gen_callee_00379f7c(value, 0, 10);
    if ((((state == 0) && ((state = gen_callee2_003778c4(value, gen_str_004b1374), state != 0))) && ((state = gen_callee2_003778c4(value, gen_arru8_004b137c), state != 0))) && ((state = gen_callee2_003778c4(value, gen_arru8_004b1380), (state != 0) && ((state = gen_callee2_003778c4(value, gen_arru8_004b1388), state != 0)))))
    {
      return (u8) (0);
    }
    value2 = 1;
  }
  return (u8) (value2);
}
