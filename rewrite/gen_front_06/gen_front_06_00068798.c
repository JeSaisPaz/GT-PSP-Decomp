/* GT PSP EBOOT 0x00068798 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_06_00068798(void *value, u32 value2, s8 *object3)
{
  GenFrame_00068798 frame;
  u8 word;
  u32 result;
  s32 offset;
  s32 offset2;
  s8 *handle;
  if (object3 == 0)
  {
    gen_callee_67f42f_0038fcd8(value, gen_arru8_0048513c, frame.f_2c);
  }
  else
  {
    offset = (s32) (*object3);
    if (offset == 0x2f)
    {
      gen_callee_67f42f_0038fcd8(value, ((void *) object3) + 1, &frame.f_2d);
    }
    else
      if (offset == 0)
    {
      label_1:
      result = gen_callee_208cf9_0006731c(value2);

      gen_callee_4d5a72_0038fcd8(frame.f_28, object3, &frame.f_2f);
      gen_callee_2e8ea4_00391484(value, result, frame.f_28);
      if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00571298) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), offset < 1)))
      {
        gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), &frame.f_30);
      }
    }
    else
    {
      word = ((offset - 0x30U) < 10) || (((offset - 0x41U) < 0x1a) || ((offset - 0x61U) < 0x1a));
      offset = 0;
      handle = object3;
      do
      {
        offset = offset + 1;
        if (!word)
          goto label_1;
        handle = ((void *) handle) + 1;
        offset2 = (s32) (*handle);
        if ((7 < offset) || ((word = ((offset2 - 0x30U) < 10) || (((offset2 - 0x41U) < 0x1a) || ((offset2 - 0x61U) < 0x1a)), offset2 == 0)))
          goto label_1;
      }
      while ((offset2 != 0x3a) || (offset < 1));
      gen_callee_67f42f_0038fcd8(value, object3, &frame.f_2e);
    }
  }
  return value;
}
