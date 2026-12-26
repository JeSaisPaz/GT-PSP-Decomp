/* GT PSP EBOOT 0x002bf0b4 - leaf helper */
#include "r5_up117.h"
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
u32 r5_up117_002bf0b4(GenObj_up117_arg0_961704 *source)
{
  GenFrame_002bf0b4 frame;
  s32 *slot;
  s32 count;
  s32 index;
  u32 ring_pos;
  u32 status;
  u32 pos;
  frame.f_20[0] = source->f_c9c >> 1;
  slot = &source->f_ca4;
  if ((source->f_c9c >> 1) < source->f_ca4)
  {
    slot = frame.f_20;
  }
  count = *slot;
  source->f_ca4 = count;
  ring_pos = (source->f_ca0_u32 - ((u32) count)) & 0x3f;
  for (;;)
  {
    status = (u32) gt_fpu_trunc_w(callee_0031afbc((void *) (source->pad_0 + 0x14), 0.0f, gt_fpu_cvt_s_w(source->f_c9c)));
    count = source->f_ca4;
    if (count < 1)
    {
      pos = source->f_ca0_u32;
      label_write:
      source->f_ca4 = count + 1;

      source->f_d2c[pos & 0x3f] = (u16) status;
      source->f_ca0_u32 = (pos + 1) & 0x3f;
      return status;
    }
    if (status == source->f_d2c[ring_pos & 0x3f])
    {
      continue;
    }
    index = 0;
    for (;;)
    {
      index = index + 1;
      if (index == count)
      {
        pos = ring_pos;
        goto label_write;
      }
      if (status == source->f_d2c[(index + ring_pos) & 0x3f])
      {
        break;
      }
    }

  }

}

