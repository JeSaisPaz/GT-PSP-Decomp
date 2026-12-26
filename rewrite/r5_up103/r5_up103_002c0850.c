/* GT PSP EBOOT 0x002c0850 - leaf helper */
#include "r5_up103.h"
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

u32 r5_up103_002c0850(GenObj_up103_arg0_604c6f *source)
{
  s32 status;
  u32 flags;
  void *data_ptr;
  data_ptr = ((void *) source) + 0x30;
  callee_00330888(data_ptr);
  status = source->f_25cc;
  do
  {
    if (status == 0)
    {
      flags = 0;
      label_1:
      callee_00330b24(data_ptr);

      return flags;
    }
    source->f_25dc = 1;
    callee_00330b2c(data_ptr);
    if (source->f_25b2 == '\0')
    {
      flags = 1;
      goto label_1;
    }
    status = source->f_25cc;
  }
  while (1);
}
