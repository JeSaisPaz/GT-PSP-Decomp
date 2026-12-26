/* GT PSP EBOOT 0x00229f3c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_00229f3c(void)
{
  u32 result;
  result = gen_callee_ee708e_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
  return gen_callee_eed69b_0032c27c(result);
}
