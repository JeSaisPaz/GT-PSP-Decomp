/* GT PSP EBOOT 0x002e6204 - leaf helper */
#include "gen_bulk2_2c_e.h"

u32 gen_2c_e_002e6204(u32 value, u32 *object2, u32 value3)
{
  GenFrame_002e6204 frame;
  u32 result;
  result = gen_callee_002e6178(value, frame.f_30, 0x20, gen_arru8_0048dd1c);
  if (object2 != 0)
  {
    if (frame.f_30[0] != '\0')
    {
      value3 = gen_callee_00373bfc(frame.f_30);
    }
    *object2 = value3;
  }
  return result;
}
