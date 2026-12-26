/* GT PSP EBOOT 0x003525f8 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_003525f8(const void *matrix)
{
  gen_data_00568e6c = gen_data_00568e6c | 2;
  gen_callee_00352530(gen_arru8_005690e0, matrix);
  return;
}
