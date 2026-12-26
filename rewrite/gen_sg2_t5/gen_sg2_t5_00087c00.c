/* GT PSP EBOOT 0x00087c00 - leaf helper */
#include "gen_sg2_t5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void gen_sg2_t5_00087c00(GenObj_sg2_t5_arg0_3a7c77 *value)
{
  GenFrame_00087c00 frame;
  s32 state;
  GenObj_sg2_t5_00087c00_ptr *entry;
  u32 result;
  s32 offset;
  if (value->f_1c == 2)
  {
    gen_callee_94b3dd_0008d560(GT_LOAD_P(u32, value->f_14));
  }
  else
    if (value->f_1c == 1)
  {
    gen_callee_2fd9c4_0008def8(GT_LOAD_P(u32, value->f_14), 0);
  }
  gen_callee_60af13_001138ac(value->f_8);
  state = gen_callee_74adb5_000d0c50(((void *) GT_LOAD_P(void, value->f_4_ptr)) + 4);
  if (state == 0)
  {
    state = gen_callee_680d0f_000d5f80(value->f_4);
    if (0 < state)
    {
      result = value->f_4;
      offset = 0;
      while (1)
      {
        entry = gen_callee_d68435_000d6588(result, offset);
        if (entry != 0)
        {
          GT_LOAD_FN(GenVfn_00087c00_1, GT_LOAD_P(GenVt_00087c00_ptr, entry->f_0)->f_1c)(entry, 1);
          GT_LOAD_FN(GenVfn_00087c00_2, GT_LOAD_P(GenVt_00087c00_ptr, entry->f_0)->f_18)(entry, 1, 0x32);
        }
        if (state == (offset + 1))
          break;
        result = value->f_4;
        offset = offset + 1;
      }

    }
    result = value->f_18;
  }
  else
  {
    result = value->f_18;
  }
  frame.f_c0[0] = 5;
  gen_callee_117165_0008f6a4(result, frame.f_c0);
  if (GT_LOAD_FN(GenVfn_00087c00_3, value->f_24) != 0)
  {
    GT_LOAD_FN(GenVfn_00087c00_3, value->f_24)(value->f_30);
  }
  return;
}
