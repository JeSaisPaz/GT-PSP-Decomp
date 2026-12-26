/* GT PSP EBOOT 0x0029b9cc - leaf helper */
#include "r5_up84.h"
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

u64 r5_up84_0029b9cc(GenObj_up84_arg0_62230b *source_object, u32 source)
{
  u64 outcome;
  s32 byte_position;
  if (source_object->f_0 == '\x02')
  {
    return 0;
  }
  if (source_object->f_0 == '0')
  {
    byte_position = (s32) source_object->f_1;
    if ((byte_position == 0x78) || (byte_position == 0x58))
    {
      byte_position = (s32) source_object->f_2;
      if (((byte_position - 0x61U) < 6) || (((byte_position - 0x41U) < 6) || ((byte_position - 0x30U) < 10)))
      {
        outcome = callee_0037a518(&source_object->f_2, source, 0x10);
        return outcome;
      }
    }
    else
      if ((byte_position == 0x62) || (byte_position == 0x42))
    {
      if ((((s32) source_object->f_2) - 0x30U) < 2)
      {
        outcome = callee_0037a518(&source_object->f_2, source, 2);
        return outcome;
      }
    }
    else
      if ((byte_position - 0x30U) < 8)
    {
      outcome = callee_0037a518(&source_object->f_1, source, 8);
      return outcome;
    }
  }
  outcome = callee_0037a518(source_object, source, 10);
  return outcome;
}
