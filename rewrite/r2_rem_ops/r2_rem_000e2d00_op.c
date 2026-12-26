/* GT PSP EBOOT 0x000e2d00 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

s32 r2_rem_000e2d00_op(GenObj_rem_arg0_682b06 *object, u32 value2)
{
  s8 state;
  s8 *handle;
  s32 offset;
  s32 offset2;
  offset2 = 0;
  gen_callee_763173_003304e0(object->f_0 + 0xec);
  handle = (void *) GT_LOAD_FN(GenVfn_000e2d00_1, GT_LOAD_P(GenVt_000e2d00_obj1, ((GenObj_rem_000e2d00_obj1 *) ((void *) GT_LOAD_P(void, object->f_0_ptr)))->f_0)->f_50)((void *) GT_LOAD_P(void, object->f_0_ptr), value2);
  if (handle != 0)
  {
    offset = 0;
    do
    {
      state = *handle;
      offset = offset + 1;
      handle = ((void *) handle) + 1;
      offset2 = offset2 + ((u32) (state != '\0'));
    }
    while (offset != 4);
  }
  gen_callee_811320_0033057c(object->f_0 + 0xec);
  return offset2;
}
