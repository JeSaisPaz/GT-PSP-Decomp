/* GT PSP EBOOT 0x000d98e0 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d98e0_op(GenObj_t13_arg0_56a47a *arg)
{
  u8 slot;
  s32 status;
  GenObj_t13_000d98e0_tmp2 *item;
  s32 index;
  s32 index_b;
  s32 index_c;
  s32 index_d;
  s32 index_e;
  s32 index_f;
  status = r2_fn_b_000d5f80(arg);
  index_d = 0;
  index_f = 0;
  index_c = 0;
  index_e = 0;
  index = 0;
  index_b = 0;
  while (slot = index < status, index = index + 1, slot)
  {
    item = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + index_b;
    index_b = index_b + 0x2f8;
    if (item->f_4 == 1)
    {
      index_f = index_f + 1;
      index_e = index_e + (((u32)( (item->f_1c == 0))));
    }
    if (item->f_4 != 3)
    {
      index_d = index_d + 1;
      index_c = index_c + (((u32)( (item->f_1c == 0))));
    }
  }

  arg->f_5ac = index_e;
  arg->f_5a0 = index_d;
  arg->f_5a4 = index_f;
  arg->f_5a8 = index_c;
  return;
}
