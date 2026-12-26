/* GT PSP EBOOT 0x0033c1dc - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

void gen_2c_u_nt_0033c1dc(void)
{
  s32 state;
  state = gen_data_00565500;
  gen_data_00565500 = 0;
  if (state != 0)
  {
    gen_callee_0031799c(state);
  }
  if (gen_data_005654fc != 0)
  {
    gen_callee_00331254(gen_data_005654fc);
    gen_data_005654fc = 0;
  }
  return;
}
