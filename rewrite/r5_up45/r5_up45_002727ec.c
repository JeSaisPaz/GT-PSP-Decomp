/* GT PSP EBOOT 0x002727ec - leaf helper */
#include "r5_up45.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up45_002727ec(GenObj_up45_arg0_fab0d9 *source_object, void *source, u32 input, u32 target, u32 payload, u32 owner, u32 context, u32 receiver)
{
  GenFrame_002727ec frame;
  s32 flags;
  s32 byte_position;
  s32 slot;
  u8 *data_ptr;
  data_ptr = frame.f_43c;
  frame.f_18 = input;
  frame.f_14 = target;
  frame.f_10 = payload;
  frame.f_c = owner;
  frame.f_8 = context;
  frame.f_4 = receiver;
  if (((s8) source_object->f_4) != '\0')
  {
    byte_position = source_object->f_0;
    data_ptr = frame.f_43c;
    if (0 < (byte_position << 2))
    {
      flags = 0;
      do
      {
        slot = flags;
        frame.f_43c[slot] = 0x20;
        flags = slot + 1;
      }
      while ((slot + 1) < (byte_position << 2));
      data_ptr = ((void *) (((void *) frame.f_43c) + slot)) + 1;
    }
  }
  callee_003333ec(data_ptr, source, &frame.f_18);
  callee_0027277c(source_object, frame.f_43c);
  byte_position = callee_00331f60(source);
  source_object->f_4 = (*((s8 *) (((void *) ((source) + byte_position)) + (-1)))) == '\n';
  return;
}
