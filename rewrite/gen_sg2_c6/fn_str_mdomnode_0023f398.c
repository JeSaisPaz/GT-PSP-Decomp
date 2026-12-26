/* GT PSP EBOOT 0x0023f398 - leaf helper */
#include "gen_sg2_c6.h"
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

void fn_str_mdomnode_0023f398(u32 value, u32 value2, s32 value3, GenObj_sg2_c6_arg3_f612bf *object4)
{
  GenFrame_0023f398 frame;
  u32 result;
  void *handle;
  s32 *handle2;
  GenObj_sg2_c6_0023f398_ptr2 *entry;
  (void) value;
  if (0 < value3)
  {
    if (value3 < 2)
    {
      gen_callee_fd3d00_fixa6ffb0_0023ce90(&frame.f_44, value2);
      if (frame.f_44 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
        entry = GT_LOAD_P(GenObj_sg2_c6_0023f398_ptr2, object4->f_0);
      }
      else
      {
        entry = GT_LOAD_P(GenObj_sg2_c6_0023f398_ptr2, object4->f_0);
      }
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9b98);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      GT_LOAD_FN(GenVfn_0023f398_1, GT_LOAD_P(GenVt_0023f398_ptr2, entry->f_0)->f_c)(&frame.f_48, entry);
      gen_callee_b71f33_0023cc14(frame.f_4c, gen_arrs32_004f2ed8);
      gen_callee_0844a8_0023f0a8(frame.f_44, &frame.f_48, frame.f_4c);
      gen_callee_3403e7_002579ec(frame.f_4c);
      if (((GT_LOAD_P(u8, frame.f_48) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_48) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_48) + (-0xc), &frame.f_50);
      }
      gen_callee_5725f3_002579ec(&frame.f_44);
    }
    else
    {
      handle = GT_LOAD_P(void, object4->f_4);
      if (handle == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9b98);
      }
      result = gen_callee_ce996d_0023cad0();
      handle = gen_callee_2796d8_00272f20(handle, result);
      entry = (void *) (&frame.f_38);
      if (handle == 0)
      {
        gen_callee_3fccac_0023ce90(entry, value2);
        if (frame.f_38 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
          handle2 = (void *) GT_LOAD_P(GenObj_sg2_c6_0023f398_ptr2, object4->f_0);
        }
        else
        {
          handle2 = (void *) GT_LOAD_P(GenObj_sg2_c6_0023f398_ptr2, object4->f_0);
        }
        if (handle2 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a9b98);
          handle = 0;
        }
        else
        {
          (void) handle;
        }
        GT_LOAD_FN(GenVfn_0023f398_1, GT_LOAD_P(GenVt_0023f398_ptr2, *(GT_PTR32(GenVt_0023f398_ptr2) *) handle2)->f_c)(&frame.f_3c, handle2);
        handle2 = GT_LOAD_P(void, object4->f_4);
        if (handle2 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a9b98);
          handle = 0;
        }
        else
        {
          (void) handle;
        }
        GT_LOAD_FN(GenVfn_0023f398_1, GT_LOAD_P(GenVt_0023f398_ptr2, *(GT_PTR32(GenVt_0023f398_ptr2) *) handle2)->f_c)(&frame.f_40, handle2);
        gen_callee_570f9b_0023f288(frame.f_38, &frame.f_3c, &frame.f_40);
        if (((GT_LOAD_P(u8, frame.f_40) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_40) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_40) + (-0xc), &frame.f_4e);
        }
        if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_4f);
        }
      }
      else
      {
        entry = (void *) frame.f_2c;
        gen_callee_3fccac_0023ce90(entry, value2);
        if (frame.f_2c[0] == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
          handle2 = (void *) GT_LOAD_P(GenObj_sg2_c6_0023f398_ptr2, object4->f_0);
        }
        else
        {
          handle2 = (void *) GT_LOAD_P(GenObj_sg2_c6_0023f398_ptr2, object4->f_0);
        }
        if (handle2 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a9b98);
          handle = 0;
        }
        else
        {
          (void) handle;
        }
        GT_LOAD_FN(GenVfn_0023f398_1, GT_LOAD_P(GenVt_0023f398_ptr2, *(GT_PTR32(GenVt_0023f398_ptr2) *) handle2)->f_c)(&frame.f_30, handle2);
        gen_callee_40ddb6_0023ce90(frame.f_34, &object4->f_4);
        gen_callee_2157a8_0023f0a8(frame.f_2c[0], &frame.f_30, frame.f_34);
        gen_callee_3403e7_002579ec(frame.f_34);
        if (((GT_LOAD_P(u8, frame.f_30) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_30) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_30) + (-0xc), &frame.f_4d);
        }
      }
      gen_callee_3403e7_002579ec(entry);
    }
  }
  return;
}
