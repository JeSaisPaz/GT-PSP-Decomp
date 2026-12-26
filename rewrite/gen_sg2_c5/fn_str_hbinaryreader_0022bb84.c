/* GT PSP EBOOT 0x0022bb84 - leaf helper */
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

void fn_str_hbinaryreader_0022bb84(u32 *object, u32 value2, s32 value3, GenObj_sg2_c5_arg3_be965f *object4)
{
  GenFrame_0022bb84 frame;
  u32 result;
  u64 address;
  u32 flags;
  s8 reliable;
  GenObj_sg2_c5_0022bb84_buf *buffer;
  GenObj_sg2_c5_0022bb84_ptr *entry;
  void *handle;
  (void) value2;
  if (1 < value3)
  {
    entry = GT_LOAD_P(GenObj_sg2_c5_0022bb84_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8378);
      handle = 0;
    }
    else
    {
      (void) handle;
    }
    address = GT_LOAD_FN(GenVfn_0022bb84_1, GT_LOAD_P(GenVt_0022bb84_ptr, entry->f_0)->f_50)(entry);
    flags = 0;
    reliable = 1;
    if (2 < value3)
    {
      entry = GT_LOAD_P(GenObj_sg2_c5_0022bb84_ptr, object4->f_8);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      flags = (u32) GT_LOAD_FN(GenVfn_0022bb84_1, GT_LOAD_P(GenVt_0022bb84_ptr, entry->f_0)->f_3c)(entry);
    }
    if (3 < value3)
    {
      entry = GT_LOAD_P(GenObj_sg2_c5_0022bb84_ptr, object4->f_c);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      reliable = (s8) GT_LOAD_FN(GenVfn_0022bb84_1, GT_LOAD_P(GenVt_0022bb84_ptr, entry->f_0)->f_30)(entry);
    }
    handle = GT_LOAD_P(GenObj_sg2_c5_0022bb84_ptr, object4->f_4);
    if (handle == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8378);
    }
    result = gen_callee_92bdd3_002403e0();
    handle = gen_callee_2796d8_00272f20(handle, result);
    if (handle == 0)
    {
      handle = GT_LOAD_P(GenObj_sg2_c5_0022bb84_ptr, object4->f_4);
      if (handle == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
      }
      result = gen_callee_91e219_00267f34();
      handle = gen_callee_2796d8_00272f20(handle, result);
      if (handle == 0)
      {
        gen_callee_7fbf53_00293a6c(&frame.f_4c, 0);
        if (object != (&frame.f_4c))
        {
          gen_callee_a4acde_00257ad8(object, frame.f_4c);
        }
        gen_callee_3403e7_002579ec(&frame.f_4c);
      }
      else
      {
        entry = GT_LOAD_P(GenObj_sg2_c5_0022bb84_ptr, object4->f_4);
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a8378);
          handle = 0;
        }
        else
        {
          (void) handle;
        }
        GT_LOAD_FN(GenVfn_0022bb84_2, GT_LOAD_P(GenVt_0022bb84_ptr, entry->f_0)->f_c)(frame.f_40, entry);
        result = gen_callee_ee708e_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
        result = gen_callee_2ff17f_0032c660(result, 0, (u32) address, (u32) (address >> 32), GT_LOAD_P(u8, frame.f_40[0]), *((s32 *) (GT_LOAD_P(u8, frame.f_40[0]) + (-0xc))), flags, reliable, 0, 0);
        gen_callee_7fbf53_00293a6c(&frame.f_48, result);
        if (object != (&frame.f_48))
        {
          gen_callee_a4acde_00257ad8(object, frame.f_48);
        }
        gen_callee_3403e7_002579ec(&frame.f_48);
        if (((GT_LOAD_P(u8, frame.f_40[0]) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_40[0]) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_40[0]) + (-0xc), frame.f_50);
        }
      }
    }
    else
    {
      gen_callee_f2d445_002409b8(frame.f_40, &object4->f_4);
      result = gen_callee_ee708e_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
      if (GT_LOAD_P(u8, frame.f_40[0]) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8380);
      }
      if (GT_LOAD_P(u8, frame.f_40[0]) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8380);
      }
      buffer = (GenObj_sg2_c5_0022bb84_buf *) GT_LOAD_P(u8, frame.f_40[0]);
      result = gen_callee_2ff17f_0032c660(result, 0, (u32) address, (u32) (address >> 32), GT_LOAD_P(void, buffer->f_14), buffer->f_18, flags, reliable, 0, 0);
      gen_callee_7fbf53_00293a6c(&frame.f_44, result);
      if (object != (&frame.f_44))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_44);
      }
      gen_callee_3403e7_002579ec(&frame.f_44);
      gen_callee_3403e7_002579ec(frame.f_40);
    }
  }
  return;
}
