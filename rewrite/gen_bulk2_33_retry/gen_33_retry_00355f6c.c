/* GT PSP EBOOT 0x00355f6c - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_33_retry_00355f6c(GenObj_33_retry_arg0_b488e5 *value, s32 value2)
{
  u8 word;
  u32 word2;
  GenObj_33_retry_00355f6c_tmp2 *entry;
  u32 state;
  word2 = 1;
  if (value2 != 0)
  {
    state = (u32) value->f_202;
    if (state == 0xff)
    {
      word2 = 0;
    }
    else
    {
      entry = ((void *) value) + (state * 0x10);
      if (value2 == entry->f_8)
      {
        label_1:
        gen_callee_4e3327_00355bc0(value, &value->f_202, state);

        gen_callee_a85cfd_00355d6c(value, state);
        word2 = 1;
      }
      else
      {
        word = entry->f_3;
        while (1)
        {
          state = (u32) word;
          if (state == 0xff)
            break;
          if (value2 == (*((s32 *) (((void *) (((void *) value) + (state * 0x10))) + 8))))
            goto label_1;
          word = *((u8 *) (((void *) (((void *) value) + (state * 0x10))) + 3));
        }

        word2 = 0;
      }
    }
  }
  return word2;
}
