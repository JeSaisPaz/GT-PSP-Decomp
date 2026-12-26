/* GT PSP EBOOT 0x000e8c74 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void *r2_rem_000e8c74_op(GenObj_rem_arg0_3097e9 *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_000e8c74 frame;
  GenObj_rem_000e8c74_tmp *entry;
  u8 *handle;
  (void) value2;
  handle = frame.f_18;
  entry = (void *) value;
  do
  {
    *handle = entry->f_4ac;
    handle = ((void *) handle) + 1;
    entry = ((void *) entry) + 1;
  }
  while (handle != frame.f_14);
  frame.f_20 = value3;
  frame.f_1c = value4;
  return GT_LOAD_FN(GenVfn_000e8c74_1, GT_LOAD_P(GenVt_000e8c74_obj1, ((GenObj_rem_000e8c74_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_f4)(GT_LOAD_P(void, value->f_538), 0, 0xffffffff, 0xc, &frame.f_20, 0x10);
}
