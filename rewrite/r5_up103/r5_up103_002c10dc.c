/* GT PSP EBOOT 0x002c10dc - leaf helper */
#include "r5_up103.h"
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

void r5_up103_002c10dc(GenObj_up103_arg0_1a4bea *source)
{
  s32 byte_position;
  s32 flags;
  s32 bits;
  s32 status;
  void *data_ptr;
  float fvalue;
  data_ptr = ((void *) source) + 0x30;
  do
  {
    if ((source->f_25b3 != '\0') && (((u8) source->f_25b1) == '\0'))
    {
      while (1)
      {
        callee_00330888(data_ptr);
        byte_position = source->f_25d0;
        bits = source->f_25c8;
        flags = source->f_25d4;
        status = source->f_25cc;
        callee_00330b24(data_ptr);
        if (status == 0)
          break;
        fvalue = GenMulF(GenMulF(GenMulF(source->f_2598, source->f_259c), source->f_25a0), source->f_25a4);
        callee_002eca74(fvalue, fvalue, source->f_25e0);
        callee_002ecb78(source->f_25e0, byte_position + (bits * flags), 0x1000, 1);
        callee_00330888(data_ptr);
        callee_00320a60(((void *) source) + 0x25c0, 1);
        if (source->f_25dc != '\0')
        {
          source->f_25dc_u8 = 0;
          callee_00330c1c(data_ptr);
        }
        callee_00330b24(data_ptr);
        callee_002c0b78(GenBitsF32((u32) 0x3cbe37c6), source);
        callee_002c108c(source, 0x400);
        if ((source->f_25b3 == '\0') || (((u8) source->f_25b1) != '\0'))
          break;
      }

    }
    if (source->f_25b3 == '\0')
    {
      return;
    }
    callee_0032afdc(0xffffffff, 0xffffffff);
  }
  while (1);
}
