/* GT PSP EBOOT 0x002bfa98 - leaf helper */
#include "r5_up118.h"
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

u32 r5_r5_2b_2c_tail_002bfa98(GenObj_r5_2b_2c_tail_arg0_8b359a *source, void *input, s32 target)
{
  GenFrame_002bfa98 frame;
  s32 byte_position;
  s32 slot;
  void *data_ptr;
  data_ptr = ((void *) source) + 0xb68;
  if ((source->f_c98 < 0) && ((byte_position = callee_002bf91c(source), byte_position == 0)))
  {
    return 0;
  }
  callee_003304e0(data_ptr);
  byte_position = callee_002bf9b0(((void *) source) + 0x9dc, source->f_c98_u32, frame.f_120, 0x100);
  if (byte_position != 0)
  {
    byte_position = callee_b6f245_00331f60(frame.f_120);
    if (4 < byte_position)
    {
      slot = callee_003778c4((u8 *) (((u8 *) frame.f_124) + byte_position), gen_arru8_004b06fc);
      if ((slot == 0) && ((slot = callee_b6f245_00331f60(((void *) source) + 0xc12), (byte_position + slot) < target)))
      {
        callee_8176fb_00377b6c(input, ((void *) source) + 0xc12);
        callee_003779ac(input, frame.f_120);
        callee_0033057c(data_ptr);
        return 1;
      }
    }
  }
  callee_0033057c(data_ptr);
  return 0;
}
