/* GT PSP EBOOT 0x0006892c - leaf helper */
#include "gen_sg2_b3.h"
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

GenObj_sg2_b3_arg0_7453be *fn_str_basic_string_erase_0006892c(GenObj_sg2_b3_arg0_7453be *object, s8 *object2)
{
  GenFrame_0006892c frame;
  s32 offset;
  u32 state;
  s32 state2;
  u32 result;
  u8 *handle;
  u32 offset2;
  u32 *handle2;
  s32 offset3;
  u32 *handle3;
  u32 result2;
  u64 result3;
  object->f_0 = GenBitsF32((u32) 0);
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  if ((object2 != 0) && ((*object2) != '\0'))
  {
    gen_callee_4d5a72_0038fcd8(&frame.f_3c, object2, frame.f_3e);
    offset2 = 0;
    offset3 = 0;
    handle2 = (void *) object;
    do
    {
      offset = gen_callee_05a09b_0038fbcc(&frame.f_3c, 0x2c, offset2);
      state2 = -1;
      if (offset != (-1))
      {
        state2 = offset - offset2;
      }
      if ((*((u32 *) (GT_LOAD_P(u8, frame.f_3c) + (-0xc)))) < offset2)
      {
        gen_callee_61df07_00356edc(gen_str_0049b728);
      }
      gen_callee_025617_0039079c(frame.f_38, &frame.f_3c, offset2, state2);
      while (offset2 = gen_callee_05a09b_0038fbcc(frame.f_38, 0x20, 0), offset2 != 0xffffffff)
      {
        state = (*((u32 *) (GT_LOAD_P(u8, frame.f_38[0]) + (-0xc)))) - offset2;
        if ((*((u32 *) (GT_LOAD_P(u8, frame.f_38[0]) + (-0xc)))) < offset2)
        {
          gen_callee_61df07_00356edc(gen_str_0049b740);
        }
        result = 1;
        if (state < 2)
        {
          result = state;
        }
        gen_callee_5a3867_003903a0(frame.f_38, offset2, result, 0);
      }

      result3 = gen_callee_58fe79_00373bf4(GT_LOAD_P(u8, frame.f_38[0]));
      result2 = gt_fpu_bits(gen_callee_0d9def_0036dec8((s32) result3, (s32) (((u64) result3) >> 0x20)));
      *handle2 = result2;
      handle3 = GT_LOAD_P(void, gen_ptr_004b2050);
      if (offset == (-1))
      {
        handle3 = gen_arru32_00571298;
        if (((GT_LOAD_P(u8, frame.f_38[0]) + (-0xc)) != gen_arru8_00571298) && ((offset3 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_38[0]) + (-4), 0xffffffff), offset3 < 1)))
        {
          gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_38[0]) + (-0xc), &frame.f_3f);
        }
        break;
      }
      handle = GT_LOAD_P(u8, frame.f_38[0]) + (-0xc);
      offset2 = offset + 1;
      if ((handle != GT_LOAD_P(void, gen_ptr_004b2050)) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_38[0]) + (-4), 0xffffffff), state2 < 1)))
      {
        gen_callee_42d816_0038f554(handle, &frame.f_3f);
      }
      offset3 = offset3 + 1;
      handle2 = (u32 *) (((u8 *) handle2) + 4);
    }
    while (offset3 != 4);
    if ((((void *) (GT_LOAD_P(u8, frame.f_3c) + (-0xc))) != handle3) && ((offset3 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), offset3 < 1)))
    {
      gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
    }
  }
  return object;
}
