/* GT PSP EBOOT 0x003522e0 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_003522e0(float fvalue1, float fvalue2, float fvalue3)
{
  gen_data_00568e6c = gen_data_00568e6c | 2;
  gen_callee_00352270(gen_arru8_005690e0, fvalue1, fvalue2, fvalue3);
  return;
}
