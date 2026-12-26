/* GT PSP EBOOT 0x0029bb90 - leaf helper */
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

u32 r5_up84_0029bb90(GenObj_up84_arg0_62230b *source_object, u32 source)
{
  s32 byte_position;
  if (source_object != 0)
  {
    byte_position = callee_cff3df_003786bc(source_object, gen_arru32_004ae78c, 4);
    if (byte_position == 0)
    {
      return (u8) (1);
    }
    byte_position = callee_30a504_003786bc(source_object, gen_str_004ae794, 4);
    if (byte_position != 0)
    {
      if (source_object->f_0 == '0')
      {
        byte_position = (s32) source_object->f_1;
        if ((byte_position == 0x78) || (byte_position == 0x58))
        {
          byte_position = (s32) source_object->f_2;
          if (((byte_position - 0x61U) < 6) || (((byte_position - 0x41U) < 6) || ((byte_position - 0x30U) < 10)))
          {
            byte_position = callee_0037a4cc(&source_object->f_2, source, 0x10);
            return (u8) (byte_position != 0);
          }
        }
        else
          if ((byte_position == 0x62) || (byte_position == 0x42))
        {
          if ((((s32) source_object->f_2) - 0x30U) < 2)
          {
            byte_position = callee_0037a4cc(&source_object->f_2, source, 2);
            return (u8) (byte_position != 0);
          }
        }
        else
          if ((byte_position - 0x30U) < 8)
        {
          byte_position = callee_0037a4cc(&source_object->f_1, source, 8);
          return (u8) (byte_position != 0);
        }
      }
      byte_position = callee_0037a4cc(source_object, source, 10);
      return (u8) (byte_position != 0);
    }
  }
  return (u8) (0);
}
