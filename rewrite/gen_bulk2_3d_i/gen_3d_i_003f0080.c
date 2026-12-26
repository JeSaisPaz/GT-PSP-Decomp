/* GT PSP EBOOT 0x003f0080 - leaf helper */
#include "gen_bulk2_3d_i.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 gen_3d_i_003f0080(GenObj_3d_i_arg0_402260 *value)
{
  u32 result = gt_u32_from_ptr(GT_LOAD_P(void, value->f_c));
  if (result == 0)
    return gen_callee_00230d34();
  return result;
}
