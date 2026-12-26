/* GT PSP EBOOT 0x000e272c - leaf helper */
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

u32 r2_rem_000e272c_op(GenObj_rem_arg0_682b06 *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  u8 state;
  GenObj_rem_000e272c_tmp *handle;
  u32 word;
  u32 word2;
  GenObj_rem_000e272c_ptr *entry;
  s32 offset;
  s32 offset2;
  s32 state2;
  GenObj_rem_000e272c_tmp *entry3;
  state2 = gen_callee_dc9bc4_000e111c(object);
  word = 1;
  if (state2 != 0)
  {
    gen_callee_763173_003304e0(object->f_0 + 0xec);
    entry3 = GT_LOAD_FN(GenVfn_000e272c_1, GT_LOAD_P(GenVt_000e272c_obj1, ((GenObj_rem_000e272c_obj1 *) ((void *) GT_LOAD_P(void, object->f_0_ptr)))->f_0)->f_50)((void *) GT_LOAD_P(void, object->f_0_ptr), 0xffffffff);
    if (entry3 == 0)
    {
      gen_callee_811320_0033057c(object->f_0 + 0xec);
      word = 0;
    }
    else
    {
      state = ((u8) entry3->f_a);
      entry = (void *) GT_LOAD_P(void, object->f_0_ptr);
      offset2 = 0;
      offset = 0;
      state2 = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000e272c_ptr, entry->f_0);
      while (1)
      {
        entry3 = GT_LOAD_FN(GenVfn_000e272c_1, GT_LOAD_P(GenVt_000e272c_ptr, entry->f_0)->f_50)(entry, offset);
        if (entry3 == 0)
        {
          entry = (void *) GT_LOAD_P(void, object->f_0_ptr);
        }
        else
        {
          entry = (void *) GT_LOAD_P(void, object->f_0_ptr);
          if ((value2 != '\0') || (entry3->f_7 != '\0'))
          {
            offset2 = offset2 + 1;
              if (((entry->f_52b == '\0') || ((*((s8 *) ((((u8 *) entry) + offset) + 0x4ac))) != '\0')) && (((u8) entry3->f_a) != state))
            {
              word2 = 0;
              goto label_1;
            }
          }
        }
        offset = offset + 1;
        if (offset == 4)
          break;
        state2 = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000e272c_ptr, entry->f_0);
      }

      word2 = 1;
      label_1:
      word = 0;

      if (entry->f_550 <= offset2)
      {
        word = word2;
      }
      gen_callee_bdf83c_0033057c(((void *) entry) + 0xec);
    }
  }
  return word;
}
