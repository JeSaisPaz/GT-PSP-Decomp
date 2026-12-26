/* GT PSP EBOOT 0x002a18d4 - leaf helper */
#include "r5_up55.h"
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

void *r5_up55_002a18d4(void *source, GenObj_up55_arg1_fc882f *source_object)
{
  GenFrame_002a18d4 frame;
  if ((*((s32 *) ((void *) (((u8 *) GT_LOAD_P(s8, source_object->f_0)) + (-0xc))))) == 0)
  {
    callee_00384f44(source, source_object);
  }
  else
  {
    callee_002a0c64(frame.f_41f, GT_LOAD_P(s8, source_object->f_0));
    callee_00381eb8(source, frame.f_41f, &frame.f_420);
  }
  return source;
}
