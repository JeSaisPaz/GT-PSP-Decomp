/* GT PSP EBOOT 0x00354464 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00354464(float red, float green, float blue, float alpha)
{
  gen_data_00568f08 = gen_callee_00353e40(red, green, blue, alpha);
  gen_data_00568f04 = gen_data_00568f08;
  if ((gen_data_00568ef8 == 0x30a) || (gen_data_00568efc == 0x30a))
  {
    gen_data_00568e6c = gen_data_00568e6c | 0x800;
  }
  return;
}
