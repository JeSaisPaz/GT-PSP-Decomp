/* GT PSP EBOOT 0x002c98b4 - leaf helper */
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

void r5_up111_002c98b4(u32 source, GenObj_up111_arg1_9a14a8 *input)
{
  u8 status;
  (void) source;
  callee_a875ed_003304e0(((void *) input) + 0x80);
  status = input->f_ca;
  input->f_ca = 0;
  callee_bdf83c_0033057c(((void *) input) + 0x80);
  if (status == '\0')
  {
    return;
  }
  callee_00324c74(((void *) input) + 0x54);
  return;
}
