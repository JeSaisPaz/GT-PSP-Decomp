/* GT PSP EBOOT 0x000c1700 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000c1700_op(GenObj_rem_GenObjNest_000c1700_1 *value)
{
  return (u8) (GT_LOAD_P(GenObj_rem_GenObjNest_000c1700_2, value->f_4)->f_14);
}
