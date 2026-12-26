/* GT PSP EBOOT 0x000e37d0 - leaf helper */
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

void r2_rem_000e37d0_op(GenObj_rem_arg0_2a2352 *object, s32 value2, u32 value3)
{
  GenObj_rem_000e37d0_tmp *entry;
  s32 word;
  s32 offset;
  if (object->f_10 == value2)
  {
    object->f_14 = 0xb4;
    gen_callee_8ff3a7_00113e80(GT_LOAD_P(GenObj_rem_000e37d0_tmp, object->f_0)->f_5c8, 0xb, 2, 0);
    entry = gen_callee_f33a67_000d6788(GT_LOAD_P(GenObj_rem_000e37d0_tmp, object->f_0), object->f_10);
    offset = object->f_1c;
    word = entry->f_74 - object->f_24_s32;
    object->f_28 = word;
    ((s32 *) object)[offset + 0xc] = word;
    entry = (void *) GT_LOAD_P(void, entry->f_74_ptr);
    object->f_1c = offset + 1;
    GT_STORE_P(object->f_24_ptr3 , (void *) entry);
    (*(u8 *) (void *) &GT_LOAD_P(GenObj_rem_GenObjNest_000e37d0_2, GT_LOAD_P(GenObj_rem_000e37d0_tmp, object->f_0)->f_618)->f_0) = 0;
    GT_LOAD_FN(GenVfn_000e37d0_1, GT_LOAD_P(GenVt_000e37d0_obj1, ((GenObj_rem_000e37d0_obj1 *) ((void *) GT_LOAD_P(void, object->f_8)))->f_0)->f_78)((void *) GT_LOAD_P(void, object->f_8), value3, object->f_28);
    return;
  }
  return;
}
