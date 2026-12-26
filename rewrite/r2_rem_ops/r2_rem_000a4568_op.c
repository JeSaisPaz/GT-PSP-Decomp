/* GT PSP EBOOT 0x000a4568 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000a4568_op(GenObj_rem_arg0_04e3eb *value)
{
  return (u8) (GT_LOAD_P(GenObj_rem_GenObjNest_000a4568_1, value->f_8)->f_44);
}
