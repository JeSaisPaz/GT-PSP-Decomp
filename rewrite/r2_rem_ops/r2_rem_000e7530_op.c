/* GT PSP EBOOT 0x000e7530 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e7530_op(GenObj_rem_arg0_1fb12b *object)
{
  s8 state;
  u16 result;
  GenObj_rem_000e7530_ptr *entry;
  s8 *handle;
  s32 offset;
  GenObj_rem_000e7530_ptr3 *entry2;
  GenObj_rem_000e7530_tmp2 *entry3;
  u8 word;
  u8 word2;
  u32 cnt;
  entry = (void *) GT_LOAD_FN(GenVfn_000e7530_2, GT_LOAD_P(GenVt_000e7530_object, object->f_0)->f_50)(object, 0xffffffff);
  gen_callee_a875ed_003304e0(((void *) object) + 0xec);
  if (entry != 0)
  {
    result = GT_LOAD_FN(GenVfn_000e7530_1, GT_LOAD_P(GenVt_000e7530_obj1, ((GenObj_rem_000e7530_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_98)(((GenObj_rem_000e7530_obj1 *) ((void *) GT_LOAD_P(void, object->f_538))));
    entry->f_1c = result;
    cnt = 0;
    offset = 0;
    handle = (void *) entry;
    do
    {
      state = *handle;
      offset = offset + 1;
      handle = ((void *) handle) + 1;
      cnt = cnt + ((u32) (state != '\0'));
    }
    while (offset != 4);
    entry->f_5 = ((u32) ((u8) entry->f_8)) <= cnt;
    word2 = 1;
    word = 1;
    entry->f_4 = ((u32) ((u8) entry->f_9)) <= cnt;
    offset = 0;
    entry2 = (void *) object;
    do
    {
      entry3 = GT_LOAD_P(GenObj_rem_000e7530_tmp2, entry2->f_5a8);
      if ((entry3 != 0) && (entry3->f_6 == '\0'))
      {
        if (entry3->f_4 == '\0')
        {
          word2 = 0;
        }
        else
          if (((u8) entry3->f_5) == '\0')
        {
          word = 0;
        }
      }
      offset = offset + 1;
      entry2 = ((void *) entry2) + 4;
    }
    while (offset != 4);
    object->f_5b9 = word;
    object->f_5b8 = word2;
  }
  gen_callee_bdf83c_0033057c(((void *) object) + 0xec);
  return;
}
