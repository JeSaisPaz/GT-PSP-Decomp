/* GT PSP EBOOT 0x0006844c - leaf helper */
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

void gen_sg2_c2_0006844c(GenObj_sg2_c2_arg0_9266ff *value, u32 value2, void *value3)
{
  GenFrame_0006844c frame;
  GenObj_sg2_c2_0006844c_tmp *handle;
  s32 state;
  u32 result;
  u32 *handle2;
  s32 offset;
  u32 offset2;
  u32 *handle3;
  u32 offset3;
  s32 result2;
  GenObj_sg2_c2_0006844c_tmp *entry;
  offset = value->f_4;
  gen_callee_250a61_0038fcd8(&frame.f_44, value2, frame.f_4c);
  result2 = offset + 500;
  entry = gen_callee_3a3001_0038fe98(result2, &frame.f_44);
  if ((offset + 0x1f8) != ((u32)(__INTPTR_TYPE__) entry))
  {
    offset2 = *((u32 *) (GT_LOAD_P(u8, frame.f_44) + (-0xc)));
    frame.f_40 = offset2;
    offset3 = *((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(u8, entry->f_10)) + (-0xc)));
    handle2 = &frame.f_3c;
    if (offset2 <= offset3)
    {
      handle2 = &frame.f_40;
    }
    frame.f_3c = offset3;
    state = gen_callee_644496_00332170(GT_LOAD_P(u8, frame.f_44), GT_LOAD_P(u8, entry->f_10), *handle2);
    offset = offset2 - offset3;
    if (state != 0)
    {
      offset = state;
    }
    if ((-1) < offset)
      goto label_1;
  }
  GT_STORE_P(frame.f_48 , gen_arru8_005712a4);
  gen_callee_52a079_0039032c(&frame.f_38, &frame.f_44);
  gen_callee_52a079_0039032c(&frame.f_34, &frame.f_48);
  entry = gen_callee_9bcd72_00390a58(result2, entry, &frame.f_38);
  if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00571298) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), offset < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_4d);
  }
  if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00571298) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff), offset < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_38) + (-0xc), &frame.f_4e);
  }
  handle3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(u8, frame.f_48)) + (-0xc));
  if ((handle3 != gen_arru32_00571298) && ((offset = gen_callee_fd4175_0035c804((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(u8, frame.f_48)) + (-4)), 0xffffffff), offset < 1)))
  {
    gen_callee_42d816_0038f554(handle3, &frame.f_4f);
  }
  label_1:
  result = gen_callee_0fe562_00331f60(value3);

  gen_callee_236091_003905c4(((void *) entry) + 0x14, value3, result);
  if (((GT_LOAD_P(u8, frame.f_44) + (-0xc)) != gen_arru8_00571298) && ((entry = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_44) + (-0xc), &frame.f_50);
  }
  return;
}
