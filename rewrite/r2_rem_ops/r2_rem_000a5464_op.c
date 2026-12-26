/* GT PSP EBOOT 0x000a5464 - leaf helper */
#include "r2_rem_ops.h"

u8 *r2_rem_000a5464_op(GenObj_rem_arg0_840626 *value)
{
  u8 *handle;
  if (GT_LOAD_P(void, value->f_10) == 0)
  {
    return gen_arru8_00485cdc;
  }
  handle = gen_callee_000a2088(GT_LOAD_P(void, value->f_10));
  return handle;
}
