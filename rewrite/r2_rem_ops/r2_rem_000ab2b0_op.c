/* GT PSP EBOOT 0x000ab2b0 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000ab2b0_op(GenObj_rem_arg0_52e45d *value, s32 value2)
{
  *((u32 *) (((void *) GT_LOAD_P(void, value->f_8)) + (value2 * 4))) = 1;
  return;
}
