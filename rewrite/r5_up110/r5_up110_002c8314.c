/* GT PSP EBOOT 0x002c8314 - leaf helper */
#include "r5_up110.h"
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

void r5_up110_002c8314(s32 source, s32 input)
{
  u32 status;
  if (source == 1)
  {
    if (input == 0xffff)
    {
      status = gen_data_005731c0 + 1;
      gen_data_005731c4 = ((u32) (status < gen_data_005731c0)) + gen_data_005731c4;
      gen_data_005731c0 = status;
      if ((status == 1) && (gen_data_005731c4 == 0))
      {
        callee_004395a8(gen_arru32_00573204);
      }
      status = gen_data_005731b8 + 1;
      gen_data_005731bc = ((u32) (status < gen_data_005731b8)) + gen_data_005731bc;
      gen_data_005731b8 = status;
      if ((status == 1) && (gen_data_005731bc == 0))
      {
        callee_004395d8(gen_arru32_005731d0);
        return;
      }
    }
  }
  else
    if ((source == 0) && (input == 0xffff))
  {
    status = gen_data_005731b8 - 1;
    gen_data_005731bc = (((u32) (status < gen_data_005731b8)) + gen_data_005731bc) + (-1);
    gen_data_005731b8 = status;
    if ((status == 0) && (gen_data_005731bc == 0))
    {
      callee_00439628(gen_arru32_005731d0);
    }
    status = gen_data_005731c0 - 1;
    gen_data_005731c4 = (((u32) (status < gen_data_005731c0)) + gen_data_005731c4) + (-1);
    gen_data_005731c0 = status;
    if ((status == 0) && (gen_data_005731c4 == 0))
    {
      callee_00439638(gen_arru32_00573204);
      return;
    }
  }
  return;
}
