/* GT PSP EBOOT 0x000dd6d4 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wtype-limits"

u64 r2_tail_000dd6d4_op(GenObj_t13_arg0_0eeba2 *arg, s32 arg_b)
{
  u32 index;
  GenObj_t13_000dd6d4_tmp2 *item;
  s32 status;
  u32 outcome;
  u32 status_b;
  s64 status_c;
  u32 cnt;
  u64 code;
  s32 hi;
  if (((((-1) < arg_b) && ((cnt = r2_fn_b_000d5f80(arg), ((u32) arg_b) < cnt))) && ((item = r2_fn_b_000d6a84(arg), item != 0))) && (((item = (((void *)( GT_LOAD_P(GenObj_t13_000dd6d4_tmp2, arg->f_c0)))) + (arg_b * 0x2f8), (item->f_c != 0) && (item->f_4 == 1))) && ((status = r2_fn_a_000e45e8(item), status != 0))))
  {
    outcome = r2_fn_000d1d34((((void *)( arg))) + 4);
    if ((-1) < ((((s32)( outcome))) >> 0x1f))
    {
      code = r2_fn_000d5c70(arg);
      status_c = r2_fn_000e455c(item, 0, (u32) code, (u32) (code >> 32));
      if ((-1) < status_c)
      {
        index = ((u32)( ((((u64)( outcome))) * 60000)));
        status_b = index - (((s32)( status_c)));
        hi = ((((s32) ((((u64) outcome) * 60000u) >> 0x20)) + ((((s32) outcome) >> 0x1f) * 60000)) - ((s32) (((u64) status_c) >> 0x20))) - ((s32) (index < status_b));
        if (hi < 0)
        {
          status_b = 0;
          hi = 0;
        }
        goto label_1;
      }
    }
  }
  status_b = 0xffffffffu;
  hi = -1;
  label_1:
  return (((u64) (u32) hi) << 32) | ((u32) status_b);

}
