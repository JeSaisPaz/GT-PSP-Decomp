/* GT PSP EBOOT 0x0026ba6c - leaf helper */
#include "r5_up26.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 fn_str_basic_string_at_0026ba6c(u32 source, u32 input)
{
  GenFrame_0026ba6c frame;
  s8 byte_position;
  u32 *data_ptr;
  s32 status;
  u32 slot;
  u32 lock_status;
  slot = 0;
  data_ptr = callee_00267f80(input);
  callee_00381eb8(frame.f_2c, *data_ptr, frame.f_2f);
  lock_status = *((u32 *) (GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)));
  if (((s32) lock_status) < 1)
  {
    label_1:
    callee_9e61ad_002692d4(source, frame.f_2c);

    if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), status < 1)))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), &frame.f_30);
    }
    return source;
  }
  do
  {
    if ((-1) < (*((s32 *) (GT_LOAD_P(u8, frame.f_2c[0]) + (-4)))))
    {
      callee_00384ff8(frame.f_2c);
    }
    byte_position = *((s8 *) (GT_LOAD_P(u8, frame.f_2c[0]) + slot));
    if (((u8) (byte_position + 0xbfU)) < 0x1a)
    {
      if ((*((u32 *) (GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)))) <= slot)
        break;
      if ((-1) < (*((s32 *) (GT_LOAD_P(u8, frame.f_2c[0]) + (-4)))))
      {
        callee_00384ff8(frame.f_2c);
      }
      *((s8 *) (slot + GT_LOAD_P(u8, frame.f_2c[0]))) = byte_position + ' ';
    }
    slot = slot + 1;
    if (lock_status == slot)
      goto label_1;
  }
  while (slot < (*((u32 *) (GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)))));
  callee_00356edc(gen_str_004ac794);
  return 0;
}
