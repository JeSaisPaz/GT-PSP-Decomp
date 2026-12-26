/* GT PSP EBOOT 0x0027b8e8 - leaf helper */
#include "r5_up50.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_up50_arg0_8c0040 *r5_up50_0027b8e8(GenObj_up50_arg0_8c0040 *source_object, u32 source, s32 input, void *target)
{
  GenFrame_0027b8e8 frame;
  s32 status;
  u32 outcome;
  u32 *data_ptr;
  GT_STORE_P(source_object->f_0 , gen_arru8_00570fdc);
  status = callee_00278230(source);
  if ((status != 0) && ((status = callee_00278230(source), input != status)))
  {
    outcome = callee_00278230(source);
    r5_up50_0027b8e8((void *) (&frame.f_28), outcome, input, target);
    callee_5c9747_00384f44(&frame.f_24, &frame.f_28);
    outcome = callee_0fe562_00331f60(target);
    callee_003ead1c(&frame.f_24, target, outcome);
    callee_003815e0(source_object, &frame.f_24);
    if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff), status < 1)))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_24) + (-0xc), frame.f_2e);
    }
    if (((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff), status < 1)))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), &frame.f_2f);
    }
  }
  data_ptr = callee_00277cc0(source);
  callee_0026640c(&frame.f_2c, *data_ptr);
  callee_00385054(source_object, &frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return source_object;
}
