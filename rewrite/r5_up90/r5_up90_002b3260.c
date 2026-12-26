/* GT PSP EBOOT 0x002b3260 - leaf helper */
#include "r5_up90.h"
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

void r5_up90_002b3260(GenObj_up90_arg0_78b684 *source, u32 input)
{
  GenFrame_002b3260 frame;
  s32 status;
  s32 lock_status;
  u32 byte_position;
  u32 slot;
  u32 *data_ptr;
  s32 match_status;
  callee_a0d02e_002b3004(&frame.f_34, source);
  slot = *((u32 *) ((void *) (((u8 *) GT_LOAD_P(void, source->f_14_ptr)) + (-0xc))));
  frame.f_30 = slot;
  byte_position = *((u32 *) (GT_LOAD_P(u8, frame.f_34) + (-0xc)));
  frame.f_2c[0] = byte_position;
  data_ptr = frame.f_2c;
  if (slot <= byte_position)
  {
    data_ptr = &frame.f_30;
  }
  status = callee_00332170(GT_LOAD_P(void, source->f_14_ptr), GT_LOAD_P(u8, frame.f_34), *data_ptr);
  lock_status = slot - byte_position;
  if (status != 0)
  {
    lock_status = status;
  }
  if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((match_status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), match_status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), frame.f_3e);
  }
  if (lock_status == 0)
  {
    callee_002b2f7c(&frame.f_3c, source);
    callee_6a53bf_002727ec(input, gen_str_004b02a0, GT_LOAD_P(u8, frame.f_3c));
    if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((lock_status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), lock_status < 1)))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
    }
  }
  else
  {
    callee_002b2f7c(&frame.f_38, source);
    callee_2c9502_002727ec(input, gen_str_004b028c, GT_LOAD_P(u8, frame.f_38), source->f_14);
    if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((lock_status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff), lock_status < 1)))
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), &frame.f_3f);
    }
  }
  return;
}
