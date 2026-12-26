/* GT PSP EBOOT 0x00075190 - leaf helper */
#include "gen_sg2_c3.h"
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

void gen_sg2_c3_00075190(u32 *object, u32 value2)
{
  GenFrame_00075190 frame;
  s8 word;
  s32 offset;
  s8 *cursor;
  void *handle;
  s32 offset2;
  u32 offset3;
  u32 result;
  u32 state;
  u32 offset4;
  s32 idx_v;
  gen_callee_8f6f21_002b45f0(frame.f_24, value2);
  frame.f_2c = (s32) gen_data_0048581c;
  frame.f_28 = gen_data_00485820;
  gen_callee_1dd500_00071658(object, &frame.f_2c, frame.f_24, 2);
  cursor = gen_callee_638d9f_002b456c(frame.f_24);
  if (((1 < frame.f_1c) && ((handle = gen_callee_6a5a9e_000672f4(*object), handle != 0))) && ((offset2 = gen_callee_c16517_00066950(handle, gen_tbl_0049c08c), offset2 != 0)))
  {
    result = gen_callee_6fce6e_000669a0(handle, 2);
    if (frame.f_2c < 0)
    {
      gen_callee_838185_000812c4(result, frame.f_28 != 0);
    }
    else
      if (0 < frame.f_28)
    {
      word = *cursor;
      offset3 = 0;
      idx_v = frame.f_2c;
      offset2 = frame.f_28;
      while (offset = (s32) word, offset != 0)
      {
        state = offset - 0x30;
        offset4 = offset3 + 1;
        if (((offset - 0x61U) < 6) || (((offset - 0x41U) < 6) || (state < 10)))
        {
          offset2 = 0x20;
          if (0x19 < (offset - 0x61U))
          {
            offset2 = 0;
          }
          if (state >= 10)
          {
            state = (offset - offset2) - 0x37;
          }
          gen_callee_s_000812d0(result, idx_v, (((s32) state) >> (offset3 & 3)) & 1);
          offset2 = frame.f_28;
        }
        offset3 = offset3 + 4;
        if ((-1) < ((s32) offset4))
        {
          offset3 = offset4;
        }
        if (offset2 <= ((s32) offset4))
          break;
        idx_v = frame.f_2c + (s32) offset4;
        word = cursor[((s32) offset3) >> 2];
        offset3 = offset4;
      }

    }
  }
  if (((GT_LOAD_P(u8, frame.f_24[0]) + (-0xc)) != gen_arru8_00571298) && (gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_24[0]) + (-4), -1) < 1))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_24[0]) + (-0xc), frame.f_30);
  }
  return;
}
