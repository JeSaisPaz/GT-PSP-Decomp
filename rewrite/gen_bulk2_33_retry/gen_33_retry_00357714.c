/* GT PSP EBOOT 0x00357714 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_33_retry_00357714(void)
{
  s32 state;
  state = gen_callee_311373_0035c804(gen_arrs32_0056eb90, 0xffffffff);
  if (state == 2)
  {
    gen_callee_f83054_0046c238(gen_arrs32_0056ea70);
    gen_callee_f83054_0046c238(gen_arrs32_0056e9e4);
    return gen_callee_f83054_0046c238(gen_arrs32_0056e958);
  }
  return gt_ptr_from_u32(state);
}
