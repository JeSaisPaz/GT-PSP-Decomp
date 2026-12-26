/* GT PSP EBOOT 0x00094d30 - leaf helper */
#include "gen_sg2_c5.h"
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

s32 gen_sg2_c5_00094d30(GenObj_sg2_c5_arg0_6156ad *value, u32 *object2, u32 value3)
{
  void *handle;
  s32 offset;
  u32 *handle2;
  *object2 = 0xdeadbeef;
  handle2 = object2;
  while (handle2 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + 4), handle2 != ((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) object2) + 16)))
  {
    *handle2 = 0xdeadbeef;
  }

  handle = gen_callee_50ff75_000f53ec(value, ((u8 *) object2) + 0x10);
  GT_LOAD_FN(GenVfn_00094d30_1, GT_LOAD_P(GenVt_00094d30_obj1, ((GenObj_sg2_c5_00094d30_obj1 *) GT_LOAD_P(void, value->f_40))->f_0)->f_40)(GT_LOAD_P(void, value->f_40), handle);
  offset = gen_callee_96108b_00094874(value3);
  return offset + ((s32)(__INTPTR_TYPE__) object2);
}
