/* GT PSP EBOOT 0x000e7bf8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e7bf8_op(GenObj_rem_arg0_09fcd3 *value, u8 value2, u32 value3)
{
  s32 state;
  u32 result;
  u32 result2;
  GenObj_rem_000e7bf8_ptr *entry;
  void *handle;
  GenFp_000e7bf8_ptr2 word;
  state = GT_LOAD_FN(GenVfn_000e7bf8_1, GT_LOAD_P(GenVt_000e7bf8_obj1, ((GenObj_rem_000e7bf8_obj1 *) GT_LOAD_P(GenObj_rem_000e7bf8_ptr, value->f_538))->f_0)->f_9c)(((GenObj_rem_000e7bf8_obj1 *) GT_LOAD_P(GenObj_rem_000e7bf8_ptr, value->f_538)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  result2 = 0;
  if (state != 0)
  {
    entry = GT_LOAD_P(GenObj_rem_000e7bf8_ptr, value->f_538);
    handle = GT_LOAD_P(void, value->f_a8);
    word = GT_LOAD_FN(GenFp_000e7bf8_ptr2, GT_LOAD_P(GenVt_000e7bf8_ptr, entry->f_0)->f_2c);
    result2 = gen_callee_4ff718_00304ac0(handle);
    result = gen_callee_252c24_000d0808();
    state = (*word)(entry, handle, result2, result, value2);
    result2 = 1;
    if (state == 0)
    {
      result2 = 0;
    }
    else
    {
      value->f_574 = 0;
      value->f_560 = 0;
      value->f_564 = 0;
      value->f_568 = 0;
      value->f_570 = 0;
    }
  }
  return result2;
}
