/* GT PSP EBOOT 0x002bf1b4 - leaf helper */
#include "r5_up117.h"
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

u32 r5_up117_002bf1b4(GenObj_up117_arg0_f72b51 *source_object)
{
  GenFrame_002bf1b4 frame;
  s32 status;
  u32 flags;
  flags = 1;
  if (((s8) source_object->f_4) == '\0')
  {
    source_object->f_5 = 0;
    GT_STORE_P(frame.f_20 , gen_code_002bfdd4);
    GT_STORE_P(frame.f_1c , source_object);
    status = callee_0031796c(&frame.f_20, 0, 0);
    source_object->f_0 = status;
    flags = 0;
    if (status != 0)
    {
      callee_002bf030(((void *) source_object) + 0xc94);
      source_object->f_4 = 1;
      flags = 1;
    }
  }
  return flags;
}
