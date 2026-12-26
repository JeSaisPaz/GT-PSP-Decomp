/* GT PSP EBOOT 0x000e56f4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000e56f4_op(GenObj_t12_arg0_874d8e *arg)
{
  u8 slot;
  u16 slot_b;
  s32 status;
  u32 outcome;
  s32 index;
  s32 index_b;
  index_b = 0;
  index = 0;
  while (1)
  {
    status = r2_fn_b_000d5f80(arg);
    slot = status <= index;
    slot_b = ((u16)( index));
    index = index + 1;
    if (slot)
      break;
    *(((u16 *)( ((((void *)( GT_LOAD_P(void, arg->f_138_ptr)))) + index_b)))) = slot_b;
    *(((u16 *)( ((((void *)( GT_LOAD_P(void, arg->f_140_ptr)))) + index_b)))) = slot_b;
    index_b = index_b + 2;
  }

  arg->f_144 = 0;
  r2_fn_000e5614(arg);
  index = 0;
  while (1)
  {
    index_b = r2_fn_b_000d5f80(arg);
    if (index_b <= index)
      break;
    outcome = r2_fn_000d6788(arg, *(((u16 *)( ((((void *)( GT_LOAD_P(void, arg->f_138_ptr)))) + (index * 2))))));
    r2_fn_000cc924(outcome, index);
    index = index + 1;
  }

  return;
}
