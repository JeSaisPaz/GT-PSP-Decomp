/* GT PSP EBOOT 0x0005baa4 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005baa4(GenObj_front_04_arg0_de3f7c *value, s32 value2, s32 value3)
{
  GenFrame_0005baa4 frame;
  u8 word;
  GenObj_front_04_0005baa4_ptr *entry;
  u32 result;
  u8 *handle;
  u8 *handle2;
  GenObj_front_04_0005baa4_tmp2 *entry2;
  u32 result2;
  entry2 = ((void *) (((void *) value) + (value2 * 0x50))) + 0x4120;
  gen_callee_282950_000a39ac(frame.f_d0, 0);
  handle2 = frame.f_90;
  do
  {
    handle = ((void *) handle2) + 0x30;
    gen_callee_03ee26_00093b8c(handle2);
    handle2 = handle;
  }
  while (handle != (((void *) frame.f_60) + 0x30));
  gen_callee_d16528_00062510(entry2->f_44, entry2->f_48, frame.f_c8, frame.f_d0, frame.f_90);
  result2 = 0;
  if (frame.f_bf != '\0')
  {
    result2 = gen_callee_9a6bc0_000d8d28(value->f_5ac, value2);
    result = 0xffffffff;
    if (value3 == (-1))
    {
      result = entry2->f_24;
    }
    gen_callee_6ea5ca_0005b938(value, value2, frame.f_90, result2, result, entry2->f_1b, entry2->f_18);
    if (value3 == (-1))
    {
      entry = gen_callee_3f7cbc_000f4cc0(value->f_5b4, value2, entry2->f_24);
      GT_LOAD_FN(GenVfn_0005baa4_1, GT_LOAD_P(GenVt_0005baa4_ptr, entry->f_0)->f_10)(entry, 0);
      GT_LOAD_FN(GenVfn_0005baa4_1, GT_LOAD_P(GenVt_0005baa4_ptr, entry->f_0)->f_1c)(entry, 0);
      entry->f_b = 0;
    }
    entry2->f_19 = 1;
    result2 = 1;
    gen_callee_6e89ae_000f4a84(value->f_5b4, value2, entry2->f_24);
  }
  handle2 = frame.f_60;
  do
  {
    gen_callee_dce70a_000938b4(handle2);
    word = frame.f_90 != handle2;
    handle2 = ((void *) handle2) + (-0x30);
  }
  while (word);
  gen_callee_7ab1f8_000a3548(frame.f_d0);
  return result2;
}
