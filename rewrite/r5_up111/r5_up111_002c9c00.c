/* GT PSP EBOOT 0x002c9c00 - leaf helper */
#include "r5_up111.h"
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

void r5_up111_002c9c00(u32 source, GenObj_up111_arg1_8fbcb7 *input)
{
  s32 status;
  (void) source;
  status = input->f_e8;
  input->f_e8_u32 = 0;
  if (status != 0)
  {
    callee_a875ed_003304e0(((void *) input) + 0x80);
    input->f_ed = 0;
    callee_bdf83c_0033057c(((void *) input) + 0x80);
    callee_00324c74(((void *) input) + 0x28);
    callee_0031799c(status);
  }
  callee_002ec7c8(0, 1);
  if (input->f_e4 != 0)
  {
    callee_00331254(input->f_e4);
    input->f_e4_u32 = 0;
  }
  return;
}
