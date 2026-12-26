/* GT PSP EBOOT 0x0021f3b0 - leaf helper */
#include "gen_sg2_c5.h"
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

void fn_str_output_mode_0021f3b0(u32 value, u32 value2, s32 value3, GenObj_sg2_c5_arg3_7570bf *object4)
{
  GenFrame_0021f3b0 frame;
  GenObj_sg2_c5_0021f3b0_ptr *entry;
  s32 state;
  s32 offset;
  s32 result;
  s32 result2;
  s32 result3;
  void *handle;
  s32 count;
  s32 *handle2;
  GenObj_sg2_c5_0021f3b0_ptr3 *entry2;
  s32 result4;
  (void) value;
  (void) value2;
  if (2 < value3)
  {
    entry2 = (void *) frame.f_b8;
    handle2 = frame.f_b8;
    do
    {
      *handle2 = 0;
      entry = ((void *) entry2) + 4;
      count = 4;
      do
      {
        count = count + (-1);
        entry->f_0 = 0;
        entry->f_4 = 0;
        entry->f_8 = 0;
        entry->f_c = 0;
        entry = ((void *) entry) + 0x10;
      }
      while (count != 0);
      entry2 = ((void *) entry2) + 0x44;
      handle2 = (s32 *) (((u8 *) handle2) + 68);
    }
    while (((void *) (((u8 *) frame.f_b8) + 136)) != entry2);
    handle = gen_callee_ad0061_002b82b8(gen_str_004a6c44);
    if ((handle != 0) && ((state = gen_callee_221c2d_002b8608(handle, frame.f_b8), state != 0)))
    {
      entry2 = GT_LOAD_P(GenObj_sg2_c5_0021f3b0_ptr3, object4->f_0);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a6a48);
        state = 0;
      }
      else
      {
        (void) state;
      }
      state = GT_LOAD_FN(GenVfn_0021f3b0_1, GT_LOAD_P(GenVt_0021f3b0_ptr3, entry2->f_0)->f_3c)(entry2);
      entry2 = GT_LOAD_P(GenObj_sg2_c5_0021f3b0_ptr3, object4->f_4);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a6a48);
      }
      offset = GT_LOAD_FN(GenVfn_0021f3b0_1, GT_LOAD_P(GenVt_0021f3b0_ptr3, entry2->f_0)->f_3c)(entry2);
      entry2 = GT_LOAD_P(GenObj_sg2_c5_0021f3b0_ptr3, object4->f_8);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a6a48);
      }
      result = GT_LOAD_FN(GenVfn_0021f3b0_1, GT_LOAD_P(GenVt_0021f3b0_ptr3, entry2->f_0)->f_3c)(entry2);
      entry2 = GT_LOAD_P(GenObj_sg2_c5_0021f3b0_ptr3, object4->f_c);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a6a48);
      }
      GT_LOAD_FN(GenVfn_0021f3b0_2, GT_LOAD_P(GenVt_0021f3b0_ptr3, entry2->f_0)->f_c)(&frame.f_bc, entry2);
      result2 = gen_callee_1deb83_0031ca54(gen_arru8_004f24c4, GT_LOAD_P(u8, frame.f_bc), 0xffffffff);
      entry2 = GT_LOAD_P(GenObj_sg2_c5_0021f3b0_ptr3, object4->f_10);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a6a48);
      }
      result3 = GT_LOAD_FN(GenVfn_0021f3b0_1, GT_LOAD_P(GenVt_0021f3b0_ptr3, entry2->f_0)->f_3c)(entry2);
      entry2 = GT_LOAD_P(GenObj_sg2_c5_0021f3b0_ptr3, object4->f_14);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a6a48);
      }
      result4 = gt_fpu_bits(GT_LOAD_FN(GenVfn_0021f3b0_1_f, GT_LOAD_P(GenVt_0021f3b0_ptr3, entry2->f_0)->f_54)(entry2));
      frame.f_b8[(state * 0x11) + 4] = result4;
      frame.f_b8[state * 0x11] = offset + (result * 0x400);
      frame.f_b8[(state * 0x11) + 1] = result2;
      frame.f_b8[(state * 0x11) + 2] = result3;
      gen_callee_445ec6_002b7e30(handle, frame.f_b8);
      if (((GT_LOAD_P(u8, frame.f_bc) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_bc) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_bc) + (-0xc), frame.f_c0);
      }
    }
  }
  return;
}
