/* GT PSP EBOOT 0x000d7b10 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000d7b10_op(GenObj_rem_arg0_3cb49c *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_000d7b10 frame;
  u16 word;
  u8 word2;
  u32 state;
  GenObj_rem_000d7b10_tmp2 *entry;
  u32 state2;
  s32 offset;
  u16 *handle;
  s32 offset2;
  GenObj_rem_000d7b10_ptr2 *entry2;
  u32 cnt;
  u32 off2;
  (void) value2;
  handle = frame.f_40;
  entry2 = GT_LOAD_P(GenObj_rem_000d7b10_ptr2, value->f_134);
  if (entry2 != 0)
  {
    offset2 = 0;
    offset = 0;
    label_1:
    cnt = gen_callee_280018_000d6160(value);

    word2 = ((u32) offset) < cnt;
    off2 = ((u32) offset) * 2U;
    offset = offset + 1;
    if (word2)
    {
      word = *((u16 *) (void *) (((u8 *) GT_LOAD_P(void, value->f_138)) + off2));
      entry = ((void *) value) + ((u32) word);
      state = (u32) entry->f_78;
      if (state != 0xffffffff)
      {
        state2 = value->f_88 + ((s32) (((u64) state) * 1000));
        state = ((((u32) (state2 < value->f_88)) + value->f_8c) + ((s32) ((((u64) state) * 1000) >> 0x20))) + ((((s32) state) >> 0x1f) * 1000);
        if (state < value4)
        {
          entry->f_78_u8 = 0xff;
        }
        else
        {
          if ((state != value4) || (value3 <= state2))
            goto label_1;
          entry->f_78_u8 = 0xff;
        }
        offset2 = offset2 + 1;
        *handle = word;
        handle = ((void *) handle) + 2;
      }
      goto label_1;
    }
    if (0 < offset2)
    {
      GT_LOAD_FN(GenVfn_000d7b10_1, GT_LOAD_P(GenVt_000d7b10_ptr2, entry2->f_0)->f_44)(entry2, ((void *) value) + 4, frame.f_40, offset2);
    }
  }
  return;
}
