/* GT PSP EBOOT 0x0027ebd8 - leaf helper */
#include "r5_up52.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_up52_arg1_f809e4 *r5_up52_0027ebd8(GenObj_up52_arg1_f809e4 *source, GenObj_up52_arg1_f809e4 *input)
{
  u32 flags;
  if (source != input)
  {
    callee_002741d4(source, input);
    flags = input->f_1c;
    source->f_18 = input->f_18;
    source->f_1c = flags;
  }
  return source;
}
