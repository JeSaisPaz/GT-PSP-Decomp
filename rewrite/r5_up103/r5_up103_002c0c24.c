/* GT PSP EBOOT 0x002c0c24 - leaf helper */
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

u64 r5_up103_002c0c24(GenObj_up103_arg0_f40ef5 *source, s32 input, u32 target, s32 payload)
{
  u32 byte_position;
  u32 status;
  if (input == 1)
  {
    status = target + source->f_120;
    payload = (((u32) (status < target)) + payload) + source->f_124;
    label_1:
    source->f_120_u32 = status;

    target = status;
  }
  else
  {
    if (input == 2)
    {
      byte_position = GT_LOAD_P(GenObj_up103_GenObjNest_002c0c24_1, source->f_10)->f_b8;
      status = byte_position + target;
      payload = (((u32) (status < byte_position)) + GT_LOAD_P(GenObj_up103_GenObjNest_002c0c24_1, source->f_10)->f_bc) + payload;
      goto label_1;
    }
    if (input != 0)
    {
      target = source->f_120_u32;
      payload = source->f_124;
      goto label_2;
    }
    source->f_120_u32 = target;
  }
  source->f_124 = payload;
  label_2:
  return (((u64) payload) << 32) | (target);

}
