/* GT PSP EBOOT 0x002578c0 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_002578c0(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_data_004f2ed8 = 0;
  }
  return;
}
