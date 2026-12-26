/* GT PSP EBOOT 0x003d56e0 - leaf helper */
#include "gen_bulk2_38_g.h"

void gen_38_g_003d56e0(GenObj_38_g_arg0_72c9a8 *value)
{
  u32 result;
  result = value->f_c;
  gen_callee_00105d98(result);
  gen_callee_003b93b4(value->f_10, result);
  gen_callee_003baa18(((void *) GT_LOAD_P(void, value->f_10_ptr)) + 0x98, value);
  return;
}
