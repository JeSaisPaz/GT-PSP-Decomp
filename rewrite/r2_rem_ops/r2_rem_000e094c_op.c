/* GT PSP EBOOT 0x000e094c - virtual query plus flag byte 0x525 */
#include "r2_rem_ops.h"

u32 r2_rem_000e094c_op(GenPtr_000e094c *value)
{
  GenObj_000e094c *object = GT_LOAD_P(GenObj_000e094c, value->f_0);

  if (GT_LOAD_FN(GenVfn_000e094c_1, GT_LOAD_P(GenVt_000e094c, object->f_0)->f_34)(object) == 0)
  {
    return 0;
  }
  return object->f_525 != 0;
}
