/* GT PSP EBOOT 0x000e2250 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000e2250_op(GenObj_rem_arg0_3b1510 *object)
{
  u8 word;
  s32 state;
  s32 state2;
  u32 result;
  GenObj_rem_000e2250_ptr *entry;
  s32 *handle;
  s32 offset;
  offset = 0;
  entry = GT_LOAD_P(GenObj_rem_000e2250_ptr, object->f_0);
  do
  {
    if (entry != 0)
    {
      handle = ((void *) entry) + 0x508;
      if (entry->f_50c == 1)
      {
        if ((*handle) == 0)
        {
          *handle = 1;
        }
        switch (entry->f_530)
        {
          case 0:

          default:
            word = 0;
            state = 0;
            break;

          case 1:
            if ((offset != 0) || ((result = 1, entry->f_534 == 1)))
          {
            result = 0;
          }
            state = GT_LOAD_FN(GenVfn_000e2250_1, GT_LOAD_P(GenVt_000e2250_ptr, entry->f_0)->f_90)(entry, result);
            word = 1;
            break;

          case 2:
            state = GT_LOAD_FN(GenVfn_000e2250_2, GT_LOAD_P(GenVt_000e2250_ptr, entry->f_0)->f_94)(entry);
            word = 1;
            break;

          case 3:
            state = GT_LOAD_FN(GenVfn_000e2250_2, GT_LOAD_P(GenVt_000e2250_ptr, entry->f_0)->f_98)(entry);
            word = 1;
            break;

          case 4:
            state = GT_LOAD_FN(GenVfn_000e2250_2, GT_LOAD_P(GenVt_000e2250_ptr, entry->f_0)->f_9c)(entry);
            word = 1;
            break;

          case 5:
            state = GT_LOAD_FN(GenVfn_000e2250_2, GT_LOAD_P(GenVt_000e2250_ptr, entry->f_0)->f_a0)(entry);
            word = 1;
            break;

          case 6:
            if (offset == 0)
          {
            if ((GT_LOAD_P(GenObj_rem_000e2250_ptr, object->f_4) == 0) || (GT_LOAD_P(GenObj_rem_000e2250_ptr, object->f_4)->f_530 == 6))
            {
              gen_callee_81fa72_000e20b4(object);
              state2 = gen_callee_0aa436_000ea660(entry);
              word = 1;
              state = 0;
              if (state2 == 0)
                break;
              state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000e2250_ptr, entry->f_0);
            }
            else
            {
              state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000e2250_ptr, entry->f_0);
            }
          }
          else
          {
            state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000e2250_ptr, entry->f_0);
          }
            state = GT_LOAD_FN(GenVfn_000e2250_2, GT_LOAD_P(GenVt_000e2250_ptr, entry->f_0)->f_8c)(entry);
            word = 1;

        }

        entry->f_530 = state;
        if (state == 0)
        {
          if (word)
          {
            entry->f_525 = 0;
          }
        }
        else
        {
          gen_callee_f69ab8_000e8ac8(entry);
        }
      }
      if ((*handle) == 1)
      {
        *handle = 0;
      }
    }
    offset = offset + 1;
    entry = GT_LOAD_P(GenObj_rem_000e2250_ptr, object->f_4);
    if (offset == 2)
    {
      return;
    }
  }
  while (1);
}
