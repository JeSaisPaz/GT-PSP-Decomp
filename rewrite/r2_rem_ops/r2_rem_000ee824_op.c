/* GT PSP EBOOT 0x000ee824 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000ee824_op(GenObj_rem_arg0_1db263 *value, GenObj_rem_arg1_921804 *value2, GenObj_rem_arg2_cdd8b2 *object3, u32 value4, u32 value5, u32 value6)
{
  s32 state;
  GenObj_rem_000ee824_ptr *entry;
  u16 *handle;
  u32 result;
  u32 *handle2;
  if (((object3 != 0) && ((state = GT_LOAD_FN(GenVfn_000ee824_1, GT_LOAD_P(GenVt_000ee824_object3, object3->f_0)->f_68)(object3, value2, object3, value4, value5, value6), state != 0))) && ((state = GT_LOAD_FN(GenVfn_000ee824_1, GT_LOAD_P(GenVt_000ee824_object3, object3->f_0)->f_6c)(object3, 0, 0, 0, 0, 0), state != 0)))
  {
    handle2 = &value->f_8;
    gen_callee_a85858_000f069c(value->f_8, GT_LOAD_P(s32, value2->f_c));
    entry = GT_LOAD_FN(GenVfn_000ee824_2, GT_LOAD_P(GenVt_000ee824_object3, object3->f_0)->f_30)(object3);
    result = 0;
    if (entry != 0)
    {
      entry = GT_LOAD_FN(GenVfn_000ee824_2, GT_LOAD_P(GenVt_000ee824_object3, object3->f_0)->f_30)(object3);
      while (state = GT_LOAD_FN(GenVfn_000ee824_3, GT_LOAD_P(GenVt_000ee824_ptr, entry->f_0)->f_10)(entry, result), state != 0xffff)
      {
        if (state == 0)
        {
          handle = (void *) GT_LOAD_FN(GenVfn_000ee824_4, GT_LOAD_P(GenVt_000ee824_ptr, entry->f_0)->f_14)(entry, result);
          gen_callee_418f6e_000f0160(*handle2, handle, *handle);
          state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000ee824_ptr, entry->f_0);
        }
        else
          if (state == 2)
        {
          gen_callee_b0d2e5_000eebe8(*handle2, result);
          state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000ee824_ptr, entry->f_0);
        }
        else
        {
          state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000ee824_ptr, entry->f_0);
        }
        result = GT_LOAD_FN(GenVfn_000ee824_5, GT_LOAD_P(GenVt_000ee824_ptr, entry->f_0)->f_18)(entry, result);
      }

    }
    if (0.0f < value2->f_1c)
    {
      gen_callee_166f88_000eed98(*handle2, *((float *) (((u8 *) value2) + 0x1c)));
      return;
    }
  }
  return;
}
