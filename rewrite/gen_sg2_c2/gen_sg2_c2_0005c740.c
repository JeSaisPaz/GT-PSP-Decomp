/* GT PSP EBOOT 0x0005c740 - leaf helper */
#include "gen_sg2_c2.h"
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

void gen_sg2_c2_0005c740(GenObj_sg2_c2_arg0_93b9bc *value, s32 value2, u32 value3)
{
  GenFrame_0005c740 frame;
  u8 word;
  GenObj_sg2_c2_0005c740_tmp *entry;
  u8 *handle;
  s32 word2;
  GenObj_sg2_c2_0005c740_tmp3 *entry2;
  entry2 = (GenObj_sg2_c2_0005c740_tmp3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (value2 * 0x50))) + 0x4120);
  if (entry2->f_18 == '\0')
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c2_0005c740_tmp, value->f_3f50)->f_0_ptr1) + (entry2->f_1e * 0x188);
    word2 = entry->f_28;
    gen_callee_ceb4e9_00059478(entry, value3);
    entry = (void *) GT_LOAD_P(void, entry->f_28_ptr);
    if (((u32) word2) != ((u32)(__INTPTR_TYPE__) entry))
    {
      gen_callee_282950_000a39ac(frame.f_c0, 0);
      handle = frame.f_80;
      while (1)
      {
        gen_callee_03ee26_00093b8c(handle);
        if (((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + 0x30)) == ((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) frame.f_50) + 0x30)))
          break;
        handle = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + 0x30);
      }

      gen_callee_d16528_00062510(entry2->f_44, entry2->f_48, frame.f_b8, frame.f_c0, frame.f_80);
      frame.f_ad = (u8)(__INTPTR_TYPE__) entry;
      gen_callee_dc7019_000621b8(entry2->f_44, entry2->f_48, frame.f_b8, frame.f_c0, (s32) frame.f_ae, frame.f_80);
      gen_callee_93c02f_0005c664(value, value2, entry);
      gen_callee_00768b_00059fe4(value, value2);
      handle = frame.f_50;
      do
      {
        gen_callee_dce70a_000938b4(handle);
        word = frame.f_80 != handle;
        handle = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + (-0x30));
      }
      while (word);
      gen_callee_7ab1f8_000a3548(frame.f_c0);
    }
  }
  return;
}
