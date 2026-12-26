/* GT PSP EBOOT 0x002a06c4 - leaf helper */
#include "r5_up54.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up54_002a06c4(u32 source, GenObj_up54_arg1_9eba0d *source_object, u32 input, s32 target)
{
  u32 outcome;
  (void) input;
  outcome = 0xffffffff;
  if ((*((s32 *) ((void *) (((u8 *) GT_LOAD_P(void, source_object->f_0)) + (-0xc))))) != 0)
  {
    target = callee_003f9224(source_object, 0x2e, 0xffffffff);
    outcome = 0;
    if (target != (-1))
    {
      callee_a3a60d_0038996c(source, source_object, 0, target);
      return source;
    }
  }
  callee_e7f3a6_00384f44(source, source_object, outcome, target);
  return source;
}
