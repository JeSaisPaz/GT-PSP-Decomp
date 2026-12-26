/* GT PSP EBOOT 0x000e77c4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e77c4_op(GenObj_rem_arg0_0393eb *object)
{
  void *handle;
  u32 word;
  s32 result;
  s32 result2;
  s32 state;
  gen_callee_d9cc12_000e7530(object);
  handle = (void *) GT_LOAD_FN(GenVfn_000e77c4_1, GT_LOAD_P(GenVt_000e77c4_obj1, ((GenObj_rem_000e77c4_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_94)(((GenObj_rem_000e77c4_obj1 *) ((void *) GT_LOAD_P(void, object->f_538))));
  GT_STORE_P(object->f_548_ptr1 , handle);
  result = GT_LOAD_FN(GenVfn_000e77c4_2, GT_LOAD_P(GenVt_000e77c4_obj1, ((GenObj_rem_000e77c4_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_90)((void *) GT_LOAD_P(void, object->f_538));
  object->f_54c = result;
  result2 = GT_LOAD_FN(GenVfn_000e77c4_2, GT_LOAD_P(GenVt_000e77c4_obj1, ((GenObj_rem_000e77c4_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_98)((void *) GT_LOAD_P(void, object->f_538));
  object->f_550 = result2;
  state = GT_LOAD_FN(GenVfn_000e77c4_2, GT_LOAD_P(GenVt_000e77c4_obj1, ((GenObj_rem_000e77c4_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_bc)((void *) GT_LOAD_P(void, object->f_538));
  word = 6;
  if (state == 0)
  {
    GT_LOAD_FN(GenVfn_000e77c4_3, GT_LOAD_P(GenVt_000e77c4_object, object->f_0)->f_10)(object);
    word = 0;
  }
  return word;
}
