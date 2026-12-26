/* GT PSP EBOOT 0x0022c594 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_lastupdate_0022c594(u32 *object, u32 value2, s32 value3, GenObj_save_22_arg3_793075 *object4)
{
  GenFrame_0022c594 frame;
  u32 result;
  u32 result2;
  s32 state;
  u32 *handle;
  GenObj_save_22_0022c594_ptr2 *entry;
  u32 *handle2;
  (void) value2;
  if (0 < value3)
  {
    result = gen_callee_ee708e_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
    entry = GT_LOAD_P(GenObj_save_22_0022c594_ptr2, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8378);
    }
    result2 = GT_LOAD_FN(GenVfn_0022c594_1, GT_LOAD_P(GenVt_0022c594_ptr2, entry->f_0)->f_3c)(entry);
    state = gen_callee_e2b1f4_0032b8a4(result, result2, &frame.f_1d0);
    if (state != 0)
    {
      gen_callee_5d08f7_00267a44(frame.f_1d8);
      handle = gen_callee_b63ae2_00267be8(frame.f_1d8, gen_arru8_004a87ec);
      gen_callee_be5e01_00281b1c(&frame.f_1dc, frame.f_1d0);
      if (handle != (&frame.f_1dc))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_1dc);
      }
      gen_callee_3403e7_002579ec(&frame.f_1dc);
      if (frame.f_1cc == 0)
      {
        handle = gen_callee_b63ae2_00267be8(frame.f_1d8, gen_arru8_004a87f0);
        handle2 = &frame.f_1e4;
        gen_callee_eedbb6_00272aac(handle2, gen_arrs32_004f2ed8);
        if (handle != handle2)
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_1e4);
        }
      }
      else
      {
        handle = gen_callee_b63ae2_00267be8(frame.f_1d8, gen_arru8_004a87f0);
        handle2 = &frame.f_1e0;
        gen_callee_bf8b5e_002910d0(handle2, frame.f_128, frame.f_1cc, 0x10);
        if (handle != handle2)
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_1e0);
        }
      }
      gen_callee_3403e7_002579ec(handle2);
      handle = gen_callee_b63ae2_00267be8(frame.f_1d8, gen_arru8_004a87f8);
      gen_callee_be5e01_00281b1c(&frame.f_1e8, frame.f_1cc);
      if (handle != (&frame.f_1e8))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_1e8);
      }
      gen_callee_3403e7_002579ec(&frame.f_1e8);
      handle = gen_callee_b63ae2_00267be8(frame.f_1d8, gen_str_004a8800);
      gen_callee_fedb89_00381eb8(&frame.f_1f0, frame.f_1b8, frame.f_1ff);
      gen_callee_90caa8_002692d4(&frame.f_1ec, &frame.f_1f0);
      if (handle != (&frame.f_1ec))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_1ec);
      }
      gen_callee_3403e7_002579ec(&frame.f_1ec);
      if (((GT_LOAD_P(u8, frame.f_1f0) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1f0) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1f0) + (-0xc), &frame.f_200);
      }
      handle = gen_callee_b63ae2_00267be8(frame.f_1d8, gen_str_004a880c);
      gen_callee_e90c9d_00259ee8(&frame.f_1f4, 0, frame.f_1c8, frame.f_1c4);
      if (handle != (&frame.f_1f4))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_1f4);
      }
      gen_callee_3403e7_002579ec(&frame.f_1f4);
      handle = gen_callee_b63ae2_00267be8(frame.f_1d8, gen_str_004a8820);
      gen_callee_b5d1dd_0027f160(&frame.f_1f8, *((u64 *) (((void *) frame.f_1b8) + 0x88)));
      if (handle != (&frame.f_1f8))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_1f8);
      }
      gen_callee_3403e7_002579ec(&frame.f_1f8);
      gen_callee_0ea806_00272abc(&frame.f_1fc, frame.f_1d8);
      if (object != (&frame.f_1fc))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_1fc);
      }
      gen_callee_3403e7_002579ec(&frame.f_1fc);
      gen_callee_3403e7_002579ec(frame.f_1d8);
    }
  }
  return;
}
