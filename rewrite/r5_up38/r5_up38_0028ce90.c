/* GT PSP EBOOT 0x0028ce90 - leaf helper */
#include "r5_up38.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_up38_arg0_04ade1 *r5_up38_0028ce90(GenObj_up38_arg0_04ade1 *source, GenObj_up38_arg1_9ccb25 *input)
{
  s32 status;
  if (((void *) source) != input)
  {
    callee_002741d4(source, input);
    if ((((void *) source) + 0x18) != (((void *) input) + 0x18))
    {
      callee_0042754c(((void *) source) + 0x18, ((void *) input) + 0x18);
    }
    if ((((void *) source) + 0x24) != (((void *) input) + 0x24))
    {
      callee_0042754c(((void *) source) + 0x24, ((void *) input) + 0x24);
    }
    if (((void *) (((void *) source) + 0x30)) == (&input->f_30))
    {
      status = source->f_14;
    }
    else
    {
      callee_10fe37_00257ad8((void *) (((u8 *) source) + 0x30), input->f_30);
      status = source->f_14;
    }
    if (status == 0)
    {
      source->f_14_u32 = 0;
    }
    else
    {
      gen_callee_d11711_fix63661b_00257930(source->f_14);
      source->f_14_u32 = 0;
    }
  }
  return source;
}
