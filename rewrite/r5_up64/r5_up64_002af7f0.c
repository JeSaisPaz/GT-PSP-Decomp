/* GT PSP EBOOT 0x002af7f0 - leaf helper */
#include "r5_up64.h"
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

u32 r5_up64_002af7f0(u32 source, GenObj_up64_arg1_4a082b *input, u32 value3, u32 value4)
{
  GenFrame_002af7f0 frame;
  s32 status;
  u32 *data_ptr;
  GT_STORE_P(frame.f_5c , gen_arru8_00570fdc);
  callee_002af560(frame.f_58, &frame.f_5c, value3, value4);
  callee_0029a8e8(frame.f_58, input->f_14);
  callee_9e61ad_002692d4(source, &frame.f_5c);
  callee_002af5d4(frame.f_58);
  data_ptr = (void *) ((u8 *) (((u8 *) GT_LOAD_P(u8, frame.f_5c)) + (-0xc)));
  if ((data_ptr != gen_arru32_00570fd0) && ((status = callee_0035c804((u8 *) (((u8 *) GT_LOAD_P(u8, frame.f_5c)) + (-4)), 0xffffffff), status < 1)))
  {
    callee_0038142c(data_ptr, frame.f_60);
  }
  return source;
}
