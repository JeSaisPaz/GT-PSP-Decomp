/* GT PSP EBOOT 0x000db63c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000db63c_op(GenObj_rem_arg0_ff0459 *value)
{
  s32 offset;
  GenObj_rem_000db63c_ptr *entry;
  s32 state;
  GenObj_rem_000db63c_tmp3 *entry2;
  s8 *handle;
  s32 offset2;
  offset = gen_callee_c51dfd_000d5e58(value);
  offset2 = 0;
  if ((offset != 0) && ((offset = 0, value->f_134 != 0)))
  {
    for (; state = gen_callee_7de2b6_000d5f80(value), offset2 < state; offset2 = offset2 + 1)
    {
      entry2 = ((void *) GT_LOAD_P(GenObj_rem_000db63c_tmp3, value->f_c0)) + offset;
      entry = gen_callee_657d38_000f4d58(value->f_14c, offset2);
      state = gen_callee_5669ab_000e45c4(entry2);
      if (state == 4)
      {
        handle = ((void *) GT_LOAD_P(void, value->f_598)) + (offset2 * 8);
        if ((*handle) == '\0')
        {
          gen_callee_80e281_000e4a44(entry2, 5);
          GT_LOAD_FN(GenVfn_000db63c_1, GT_LOAD_P(GenVt_000db63c_obj1, ((GenObj_rem_000db63c_obj1 *) GT_LOAD_P(void, value->f_134_ptr))->f_0)->f_98)(GT_LOAD_P(void, value->f_134_ptr), offset2, handle);
          *handle = '\x01';
          GT_LOAD_FN(GenVfn_000db63c_1, GT_LOAD_P(GenVt_000db63c_obj2, ((GenObj_rem_000db63c_obj2 *) GT_LOAD_P(void, value->f_148))->f_0)->f_64)(GT_LOAD_P(void, value->f_148), offset2, handle);
          GT_LOAD_FN(GenVfn_000db63c_2, GT_LOAD_P(GenVt_000db63c_ptr, entry->f_0)->f_10)(entry, 1);
        }
      }
      else
        if (((state == 3) && (entry2->f_2a2 != '\0')) && (entry->f_9 != '\0'))
      {
        GT_LOAD_FN(GenVfn_000db63c_2, GT_LOAD_P(GenVt_000db63c_ptr, entry->f_0)->f_10)(entry, 0);
      }
      offset = offset + 0x2f8;
    }

  }
  return;
}
