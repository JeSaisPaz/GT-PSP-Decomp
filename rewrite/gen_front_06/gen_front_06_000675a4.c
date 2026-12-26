/* GT PSP EBOOT 0x000675a4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_000675a4(u32 value)
{
  gen_callee_a875ed_003304e0(gen_arru8_004dee30);
  gen_callee_fd3de6_0031bbec(((void *) gen_arru8_004dee58) + (gen_data_004dee88 * 0xc), value);
  return gen_callee_bdf83c_0033057c(gen_arru8_004dee30);
}
