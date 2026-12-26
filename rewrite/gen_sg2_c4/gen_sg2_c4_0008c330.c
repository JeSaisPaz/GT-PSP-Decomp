/* GT PSP EBOOT 0x0008c330 - leaf helper */
#include "gen_sg2_c4.h"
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

u32 gen_sg2_c4_0008c330(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_0008c330 frame;
  GenObj_sg2_c4_0008c330_tmp *entry;
  s32 state;
  u32 word;
  u32 word2;
  u64 result;
  s32 state2;
  gen_callee_282950_000a39ac(frame.f_30, 0);
  state2 = gen_callee_5a70ff_0008c2ec(value, value2, frame.f_30);
  if ((state2 != 0) && ((entry = gen_callee_8ad2a6_0008bef0(value, value2), entry != 0)))
  {
    word2 = 1;
    state = gen_callee_445fa3_0008be78(value, value2);
    if (value3 < state)
    {
      word = entry->f_14;
      word = *((u32 *)(__INTPTR_TYPE__) (((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) + (value3 * 0x10)));
      result = gen_callee_31690e_000a1ee0(frame.f_30);
      gen_callee_a6ca72_00093f60(value4, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18), (s32) result, (s32) (((u64) result) >> 0x20));
      goto label_1;
    }
  }
  word2 = 0;
  label_1:
  gen_callee_f95508_000a3548(frame.f_30);

  return word2;
}
