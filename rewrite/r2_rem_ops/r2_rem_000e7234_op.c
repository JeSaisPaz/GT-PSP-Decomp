/* GT PSP EBOOT 0x000e7234 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e7234_op(GenObj_rem_arg0_5f69d8 *object, u8 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  s32 state;
  u32 result;
  u32 result2;
  GenObj_rem_000e7234_ptr *entry;
  GenFp_000e7234_ptr2 word;
  state = GT_LOAD_FN(GenVfn_000e7234_2, GT_LOAD_P(GenVt_000e7234_object, object->f_0)->f_34)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  if (state == 0)
  {
    state = GT_LOAD_FN(GenVfn_000e7234_1, GT_LOAD_P(GenVt_000e7234_obj1, ((GenObj_rem_000e7234_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e7234_ptr, object->f_538)))->f_0)->f_3c)((void *) GT_LOAD_P(GenObj_rem_000e7234_ptr, object->f_538), object->f_a8, value2);
    result2 = 0;
    if (state != 0)
    {
      entry = GT_LOAD_P(GenObj_rem_000e7234_ptr, object->f_538);
      word = GT_LOAD_FN(GenFp_000e7234_ptr2, GT_LOAD_P(GenVt_000e7234_ptr, entry->f_0)->f_5c);
      result2 = gen_callee_0f2fc1_00304ac0(GT_LOAD_P(void, object->f_a8_ptr));
      result = gen_callee_252c24_000d0808();
      (*word)(entry, result2, result);
      object->f_574 = 0;
      result2 = 1;
      object->f_560 = 0;
      object->f_564 = 0;
      object->f_568 = 0;
      object->f_570 = 0;
    }
  }
  else
  {
    result2 = 1;
    if (object->f_530 == 0)
    {
      object->f_530 = 3;
    }
  }
  return result2;
}
