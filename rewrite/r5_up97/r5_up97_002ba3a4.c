/* GT PSP EBOOT 0x002ba3a4 - leaf helper */
#include "r5_up97.h"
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

void r5_up97_002ba3a4(u32 source, u32 input, s32 target, s32 payload, void *owner, u32 context)
{
  GenFrame_002ba3a4 frame;
  s32 byte_position;
  s32 slot;
  u8 *scan_ptr;
  s32 stride;
  s32 inner_position;
  s32 outer_position;
  callee_bbf1d1_0033367c(owner, context, gen_arru8_004b067c, payload, source, input);
  byte_position = callee_0fe562_00331f60(owner);
  frame.f_21 = 0;
  slot = 0x7e;
  if (0 < byte_position)
  {
    scan_ptr = (void *) (((u8 *) ((void *) (((u8 *) owner) + byte_position))) + (-1));
    stride = -payload;
    inner_position = 0;
    outer_position = 0x7e;
    do
    {
      stride = stride + 1;
      inner_position = inner_position + 1;
      frame.f_a1[outer_position + 1] = *scan_ptr;
      slot = outer_position + (-1);
      if ((inner_position < byte_position) && (scan_ptr[-1] != '-'))
      {
        if ((payload == 0) || (payload != inner_position))
        {
          if ((target != 0) && (GenSrem(stride, target) == 0))
          {
            frame.f_a1[outer_position] = 0x2c;
            slot = outer_position + (-2);
          }
        }
        else
        {
          slot = outer_position + (-2);
          frame.f_a1[outer_position] = 0x2e;
        }
      }
      scan_ptr = (u8 *) (((u8 *) scan_ptr) + (-1));
      outer_position = slot;
    }
    while (byte_position != inner_position);
  }
  if (byte_position <= payload)
  {
    if (0 < (payload - byte_position))
    {
      scan_ptr = (u8 *) (((u8 *) ((u8 *) (((u8 *) frame.f_a1) + slot))) + 1);
      stride = 0;
      do
      {
        stride = stride + 1;
        *scan_ptr = 0x30;
        slot = slot + (-1);
        scan_ptr = (u8 *) (((u8 *) scan_ptr) + (-1));
      }
      while ((payload - byte_position) != stride);
    }
    byte_position = slot + 1;
    frame.f_a1[slot] = 0x30;
    slot = slot + (-2);
    frame.f_a1[byte_position] = 0x2e;
  }
  callee_897390_00378830(owner, (u8 *) (((u8 *) ((u8 *) (((u8 *) frame.f_a1) + slot))) + 2), context);
  return;
}
