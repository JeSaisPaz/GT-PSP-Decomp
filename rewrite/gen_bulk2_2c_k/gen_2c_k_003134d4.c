/* GT PSP EBOOT 0x003134d4 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_003134d4(void)
{
  gen_callee_0031328c(gen_arru8_0055d12c);
  if (gen_data_0055eb40 != 0)
  {
    gen_callee_0031799c(gen_data_0055eb40);
    gen_data_0055eb40 = 0;
  }
  if (gen_data_0055eb3c != 0)
  {
    gen_callee_0031799c(gen_data_0055eb3c);
    gen_data_0055eb3c = 0;
  }
  return;
}
