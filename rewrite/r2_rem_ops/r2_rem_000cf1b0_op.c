/* GT PSP EBOOT 0x000cf1b0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000cf1b0_op(GenObj_rem_arg0_7c4acb *object, u32 value2, s32 value3)
{
  GenObj_rem_000cf1b0_ptr *entry;
  s32 state;
  u32 result;
  (void) value2;
  entry = gen_callee_cb4f55_000d6588(GT_LOAD_P(GenObj_rem_000cf1b0_ptr, object->f_0), value2);
  if (entry == 0)
  {
    return;
  }
  entry->f_10 = 0;
  state = *((s32 *) (((void *) gen_arrs32_004d9248) + (value3 * 0x18)));
  if (state == 1)
  {
    GT_LOAD_FN(GenVfn_000cf1b0_1, GT_LOAD_P(GenVt_000cf1b0_ptr, entry->f_0)->f_10)(entry, 0);
    GT_LOAD_FN(GenVfn_000cf1b0_1, GT_LOAD_P(GenVt_000cf1b0_ptr, entry->f_0)->f_1c)(entry, 1);
  }
  else
  {
    if (state == 2)
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000cf1b0_ptr, entry->f_0);
      result = 0;
    }
    else
    {
      if (state != 0)
        goto label_1;
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000cf1b0_ptr, entry->f_0);
      result = 1;
    }
    GT_LOAD_FN(GenVfn_000cf1b0_1, GT_LOAD_P(GenVt_000cf1b0_ptr, entry->f_0)->f_10)(entry, result);
    GT_LOAD_FN(GenVfn_000cf1b0_1, GT_LOAD_P(GenVt_000cf1b0_ptr, entry->f_0)->f_1c)(entry, 0);
  }
  label_1:
  if (((*((s32 *) (((void *) gen_arrs32_004d9250) + (value3 * 0x18)))) == 0) && ((state = gen_callee_da2b45_000d22fc(((void *) GT_LOAD_P(GenObj_rem_000cf1b0_ptr, object->f_0)) + 4), state == 0)))
  {
    state = gen_callee_9ea21a_000cf0b0(object);
    entry->f_10 = state;
  }

  return;
}
