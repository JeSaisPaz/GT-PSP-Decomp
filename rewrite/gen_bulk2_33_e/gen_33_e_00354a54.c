/* GT PSP EBOOT 0x00354a54 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00354a54(u32 value, u32 value2, u32 value3, u32 value4)
{
  gen_u16_00568f30 = value;
  gen_u16_00568f32 = value2;
  gen_u16_00568f34 = value3;
  gen_u16_00568f36 = value4;
  gen_callee_003549a0(gen_arru8_00568e00);
  return;
}
