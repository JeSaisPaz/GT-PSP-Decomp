/* GT PSP EBOOT 0x00354444 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_00354444(u32 value, u32 value2)
{
  gen_data_00568ef8 = value;
  gen_data_00568e6c = gen_data_00568e6c | 0x800;
  gen_data_00568efc = value2;
  return;
}
