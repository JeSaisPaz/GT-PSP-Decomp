/* GT PSP EBOOT 0x0022aedc - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_heapsize_0022aedc(u8 *object, u32 value2, s32 value3, u32 value4)
{
  GenFrame_0022aedc frame;
  s32 state;
  GenObj_save_22_0022aedc_ptr *entry;
  u32 result;
  GenObj_save_22_0022aedc_ptr2 *entry2;
  (void) value2;
  if (0 < value3)
  {
    GT_STORE_P(frame.f_40 , object);
    gen_callee_796db1_00305f98(frame.f_68);
    gen_callee_65709b_00332018(frame.f_e8, 0, 0x30);
    gen_callee_65709b_00332018(frame.f_b8, 0, 0x20);
    frame.f_96 = 0;
    frame.f_93 = 1;
    frame.f_92 = 1;
    frame.f_91 = 0;
    frame.f_90 = 0x4000;
    frame.f_8c = 0x100000;
    frame.f_88 = 0x4000;
    frame.f_84 = 0xc000;
    frame.f_80 = 0xc000;
    frame.f_7c = 0x4000;
    frame.f_78 = 0;
    frame.f_74 = 0;
    frame.f_70 = 0xffffffff;
    frame.f_6c = 0;
    gen_callee_567a1f_00305264(frame.f_68);
    gen_callee_65709b_00332018(frame.f_e8, 0, 0x30);
    gen_callee_65709b_00332018(frame.f_b8, 0, 0x20);
    frame.f_92 = 1;
    frame.f_8c = 0x100000;
    frame.f_80 = 0xc000;
    frame.f_7c = 0x4000;
    frame.f_70 = 0xffffffff;
    frame.f_96 = 0;
    frame.f_93 = 1;
    frame.f_91 = 0;
    frame.f_90 = 0x4000;
    frame.f_88 = 0x4000;
    frame.f_84 = 0xc000;
    frame.f_78 = 0;
    frame.f_74 = 0;
    frame.f_6c = 0;
    gen_callee_567a1f_00305264(frame.f_68);
    gen_callee_e5eb26_00267a34(frame.f_ec, value4);
    state = gen_callee_440eb2_00267e64(frame.f_ec, gen_str_004a85b4);
    if (state != 0)
    {
      entry = gen_callee_b63ae2_00267be8(frame.f_ec, gen_str_004a85b4);
      entry2 = GT_LOAD_P(GenObj_save_22_0022aedc_ptr2, entry->f_0);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        state = 0;
      }
      else
      {
        (void) state;
      }
      frame.f_6c = GT_LOAD_FN(GenVfn_0022aedc_1, GT_LOAD_P(GenVt_0022aedc_ptr2, entry2->f_0)->f_30)(entry2);
    }
    state = gen_callee_440eb2_00267e64(frame.f_ec, gen_str_004a8780);
    if (state != 0)
    {
      entry = gen_callee_b63ae2_00267be8(frame.f_ec, gen_str_004a8780);
      entry2 = GT_LOAD_P(GenObj_save_22_0022aedc_ptr2, entry->f_0);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        state = 0;
      }
      else
      {
        (void) state;
      }
      frame.f_92 = GT_LOAD_FN(GenVfn_0022aedc_1, GT_LOAD_P(GenVt_0022aedc_ptr2, entry2->f_0)->f_30)(entry2);
    }
    state = gen_callee_440eb2_00267e64(frame.f_ec, gen_str_004a8788);
    if (state != 0)
    {
      entry = gen_callee_b63ae2_00267be8(frame.f_ec, gen_str_004a8788);
      entry2 = GT_LOAD_P(GenObj_save_22_0022aedc_ptr2, entry->f_0);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        state = 0;
      }
      else
      {
        (void) state;
      }
      frame.f_70 = GT_LOAD_FN(GenVfn_0022aedc_1, GT_LOAD_P(GenVt_0022aedc_ptr2, entry2->f_0)->f_3c)(entry2);
    }
    state = gen_callee_440eb2_00267e64(frame.f_ec, gen_str_004a8794);
    if (state != 0)
    {
      entry = gen_callee_b63ae2_00267be8(frame.f_ec, gen_str_004a8794);
      entry2 = GT_LOAD_P(GenObj_save_22_0022aedc_ptr2, entry->f_0);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        state = 0;
      }
      else
      {
        (void) state;
      }
      frame.f_78 = GT_LOAD_FN(GenVfn_0022aedc_1, GT_LOAD_P(GenVt_0022aedc_ptr2, entry2->f_0)->f_3c)(entry2);
    }
    result = gen_callee_17c5dc_0030652c(gen_data_004f2648, frame.f_e8, 0);
    gen_callee_7fbf53_00293a6c(&frame.f_f0, result);
    if (((void *) GT_LOAD_P(u8, frame.f_40)) != (&frame.f_f0))
    {
      gen_callee_a4acde_00257ad8(GT_LOAD_P(u8, frame.f_40), frame.f_f0);
    }
    gen_callee_3403e7_002579ec(&frame.f_f0);
    gen_callee_3403e7_002579ec(frame.f_ec);
    gen_callee_0bd1c5_00305290(frame.f_68);
  }
  return;
}
