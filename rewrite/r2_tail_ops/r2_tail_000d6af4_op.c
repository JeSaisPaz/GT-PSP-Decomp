/* GT PSP EBOOT 0x000d6af4 - adapted operation */
#include "r2_tail_ops.h"

u64 r2_tail_000d6af4_op(GenObj_t08_arg0_e332a6 *arg)
{
  s32 status;
  u32 status_b;
  s32 slot;
  u64 outcome;
  status = r2_fn_a_000d6a84(arg);
  status_b = 0;
  slot = 0;
  if ((status != 0) && ((arg->f_88 != 0) || (arg->f_8c != 0)))
  {
    outcome = r2_fn_000d5c70(arg);
    status_b = (((u32)( outcome))) - arg->f_88;
    slot = ((((s32)( ((((u64)( outcome))) >> 0x20)))) - arg->f_8c) - (((u32)( ((((u32)( outcome))) < status_b))));
  }
  return ((((u64)( slot))) << 32) | (((u32)( status_b)));
}
