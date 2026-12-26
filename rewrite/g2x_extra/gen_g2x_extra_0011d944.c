/* GT PSP EBOOT 0x0011d944 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0011d944(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_data_004ee87c = 0;
    gen_data_004ee864 = 0x42480000;
    gen_data_004ee86c = 0;
    gen_data_004ee854 = 0x42c80000;
    gen_data_004ee85c = 0;
    gen_data_004ee840 = 0x41200000;
    gen_data_004ee844 = 0x41a00000;
    gen_data_004ee84c = 0;
    gen_data_004ee870 = 0x41a00000;
    gen_data_004ee874 = 0x42c80000;
    gen_data_004ee878 = 0;
    gen_data_004ee860 = 0x41200000;
    gen_data_004ee868 = 0;
    gen_data_004ee850 = 0x41a00000;
    gen_data_004ee858 = 0;
    gen_data_004ee848 = 0;
  }
  return;
}
