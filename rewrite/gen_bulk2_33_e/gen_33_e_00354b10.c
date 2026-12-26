/* GT PSP EBOOT 0x00354b10 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00354b10(s8 value)
{
  if (value == '\0')
  {
    gen_callee_00476c08(0, 0, 0, 1);
    return;
  }
  if (value == '\x01')
  {
    gen_callee_00476c08(gen_data_00568e80, gen_u16_00568e98, gen_data_00568e84, 1);
    return;
  }
  return;
}
