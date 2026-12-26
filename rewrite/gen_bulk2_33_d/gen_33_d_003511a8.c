/* GT PSP EBOOT 0x003511a8 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_003511a8(u32 *object, u32 *object2)
{
  if (object != 0)
  {
    *object = gen_data_00568f38;
  }
  if (object2 != 0)
  {
    *object2 = gt_fpu_bits(gen_data_00568f3c);
  }
  return;
}
