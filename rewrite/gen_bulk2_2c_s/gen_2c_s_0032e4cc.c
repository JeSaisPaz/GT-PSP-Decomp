/* GT PSP EBOOT 0x0032e4cc - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0032e4cc(void *object1)
{
  if (gen_data_00565168 != 0)
  {
    if (gen_data_00565168 == 1)
    {
      gen_callee_0032e350();
    }
    else
      if (gen_data_00565168 == 2)
    {
      gen_callee_0032e460(object1);
    }
  }
  gen_data_00565168 = 0;
  return;
}
