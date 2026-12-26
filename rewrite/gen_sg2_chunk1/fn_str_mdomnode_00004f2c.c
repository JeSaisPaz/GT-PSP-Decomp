/* GT PSP EBOOT 0x00004f2c - leaf helper */
#include "gen_sg2_chunk1.h"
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

void *fn_str_mdomnode_00004f2c(void *value, s32 value2, GenObj_sg2_chunk1_arg2_06c516 *object3, u32 value4, GenFp_00004f2c_object5 object5)
{
  GenFrame_00004f2c frame;
  s32 state;
  s32 state2;
  u32 offset;
  u32 *handle;
  GenObj_sg2_chunk1_00004f2c_obj2 *handle2;
  s32 offset2;
  u32 offset3;
  GenVt_00004f2c_ptr2 *entry;
  GenVt_00004f2c_tmp2 *entry2;
  frame.f_3c = value4 & 0xff;
  GT_STORE_P(frame.f_40 , value);
  if (value2 < 4)
  {
    gen_callee_1f49fa_00272aac(value, gen_arrs32_004f2ed8);
  }
  else
  {
    handle2 = GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, object3->f_0);
    if (handle2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00493fcc);
      state = 0;
    }
    entry = GT_LOAD_P(void, ((GT_PTR32(void) *) handle2)[0]);
    GT_LOAD_FN(GenVfn_00004f2c_2, entry->f_c)(&frame.f_6c, handle2);
    gen_callee_c04175_00004690(&frame.f_68, &frame.f_6c);
    if (((GT_LOAD_P(u8, frame.f_6c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_6c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_6c) + (-0xc), &frame.f_8d);
    }
    gen_callee_0ea806_00272abc(&frame.f_64, ((u8 *) object3) + 4);
    if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_68) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004940d8);
      state = 0;
    }
    entry = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_68))[0]);
    GT_LOAD_FN(GenVfn_00004f2c_3, entry->f_70)(frame.f_70, GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_68), &frame.f_64);
    gen_callee_d1e6ed_0023ccf8(&frame.f_60, frame.f_70);
    gen_callee_3403e7_002579ec(frame.f_70);
    if (frame.f_60 == 0)
    {
      if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_64) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00493fcc);
        state = 0;
      }
      entry = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_64))[0]);
      GT_LOAD_FN(GenVfn_00004f2c_2, entry->f_c)(&frame.f_48, GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_64));
      gen_callee_1f49fa_00272aac(GT_LOAD_P(void, frame.f_40), gen_arrs32_004f2ed8);
      if ((((void *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_48)) - 12)) != (void *) gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804((GenObj_sg2_chunk1_00004f2c_obj6 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_48)) - 4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c((GenObj_sg2_chunk1_00004f2c_obj6 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_48)) - 12), &frame.f_8e);
      }
    }
    else
    {
      gen_callee_218f31_0023d258(&frame.f_5c, frame.f_60, 0);
      gen_callee_0ea806_00272abc(&frame.f_58, ((u8 *) object3) + 8);
      handle2 = GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_5c);
      if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_5c) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004940d8);
        state = 0;
      }
      entry = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_5c))[0]);
      GT_LOAD_FN(GenVfn_00004f2c_3, entry->f_70)(frame.f_78, handle2, &frame.f_58);
      gen_callee_d1e6ed_0023ccf8(&frame.f_74, frame.f_78);
      gen_callee_10fe37_00257ad8(&frame.f_60, frame.f_74);
      gen_callee_3403e7_002579ec(&frame.f_74);
      gen_callee_3403e7_002579ec(frame.f_78);
      if (frame.f_60 == 0)
      {
        if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_58) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_00493fcc);
          state = 0;
        }
        entry = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_58))[0]);
        GT_LOAD_FN(GenVfn_00004f2c_2, entry->f_c)(&frame.f_48, GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_58));
        gen_callee_1f49fa_00272aac(GT_LOAD_P(void, frame.f_40), gen_arrs32_004f2ed8);
        if ((((void *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_48)) - 12)) != (void *) gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804((GenObj_sg2_chunk1_00004f2c_obj6 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_48)) - 4), 0xffffffff), state < 1)))
        {
          gen_callee_dfb6e0_0038142c((GenObj_sg2_chunk1_00004f2c_obj6 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_48)) - 12), &frame.f_8f);
        }
      }
      else
      {
        state = gen_callee_76a790_0023cbf8(gt_ptr_from_u32((u32) frame.f_60));
        gen_callee_0ea806_00272abc(frame.f_54, ((u8 *) object3) + 0xc);
        gen_callee_7bbc93_0027d3f4(&frame.f_50);
        gen_callee_0f94bd_00294c1c(&frame.f_4c, state);
        offset3 = 0;
        if (0 < state)
        {
          offset2 = 0;
          offset = 0;
          do
          {
            state2 = frame.f_60;
            if (frame.f_60 == 0)
            {
              gen_callee_14d76a_00257b7c(gen_str_004940e4, 0);
            }
            gen_callee_4abda2_0023d258(&frame.f_7c, state2, offset2);
            gen_callee_a4acde_00257ad8(&frame.f_5c, frame.f_7c);
            gen_callee_3403e7_002579ec(&frame.f_7c);
            handle2 = GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_5c);
            if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_5c) == 0)
            {
              gen_callee_14d76a_00257b7c(gen_str_004940d8, 0);
            }
            gen_callee_cf708c_0023d9e0(&frame.f_48, handle2);
            handle2 = GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_48);
            if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_48) == 0)
            {
              gen_callee_c7890d_00257b7c(gen_arru8_004940f4);
            }
            entry2 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_48)))[0]);
            GT_LOAD_FN(GenVfn_00004f2c_3, entry2->f_9c)(&frame.f_44, handle2, frame.f_54);
            offset3 = offset;
            if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj1, frame.f_44) != 0)
            {
              if (object5 != 0)
              {
                GT_LOAD_FN(GenVfn_00004f2c_1, GT_LOAD_P(GenVt_00004f2c_obj1, ((GenObj_sg2_chunk1_00004f2c_obj1 *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj1, frame.f_44))->f_0)->f_c)(&frame.f_84, ((GenObj_sg2_chunk1_00004f2c_obj1 *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj1, frame.f_44)));
                (*object5)(&frame.f_80, &frame.f_84);
                gen_callee_a4acde_00257ad8(&frame.f_44, frame.f_80);
                gen_callee_3403e7_002579ec(&frame.f_80);
                handle = (void *) (GT_LOAD_P(u8, frame.f_84) + (-0xc));
                if ((handle != gen_arru32_00570fd0) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_84) + (-4), 0xffffffff), state2 < 1)))
                {
                  gen_callee_dfb6e0_0038142c(handle, &frame.f_90);
                }
              }
              handle2 = GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_50);
              if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj1, frame.f_44) != 0)
              {
                if (frame.f_3c == 0)
                {
                  if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_50) == 0)
                  {
                    gen_callee_c7890d_00257b7c(gen_arru8_004940f4);
                  }
                  entry2 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_50)))[0]);
                  GT_LOAD_FN(GenVfn_00004f2c_3, entry2->f_a0)(handle2, &frame.f_44, &frame.f_48);
                }
                handle2 = GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c);
                if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c) == 0)
                {
                  gen_callee_c7890d_00257b7c(gen_str_004940fc);
                }
                entry2 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c)))[0]);
                offset3 = offset + 1;
                GT_LOAD_FN(GenVfn_00004f2c_4, entry2->f_88)(handle2, offset, &frame.f_44);
              }
            }
            gen_callee_3403e7_002579ec(&frame.f_44);
            offset2 = offset2 + 1;
            gen_callee_3403e7_002579ec(&frame.f_48);
            offset = offset3;
          }
          while (state != offset2);
        }
        if (GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004940fc);
        }
        gen_callee_d4a319_00272aa0(frame.f_8c);
        offset = (u32) (((s32) (((u8 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c))[6])) - ((u8 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c))[5])))) >> 2);
        if (offset3 < offset)
        {
          gen_callee_ec3c49_00381798((GenObj_sg2_chunk1_00004f2c_obj6 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c)) + 20), (GenObj_sg2_chunk1_00004f2c_obj6 *) (((u8 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c))[5])) + (offset3 * 4)), GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c))[6]));
        }
        else
        {
          gen_callee_680672_fixbc957b_00381f30((GenObj_sg2_chunk1_00004f2c_obj6 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c)) + 20), GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_00004f2c_obj2, frame.f_4c))[6]), offset3 - offset, frame.f_8c);
        }
        gen_callee_3403e7_002579ec(frame.f_8c);
        if (frame.f_3c == 0)
        {
          gen_callee_2784c8_00004948(frame.f_88, &frame.f_50, &frame.f_4c);
          gen_callee_fdebd6_00272abc(GT_LOAD_P(void, frame.f_40), frame.f_88);
          gen_callee_3403e7_002579ec(frame.f_88);
        }
        else
        {
          gen_callee_fdebd6_00272abc(GT_LOAD_P(void, frame.f_40), &frame.f_4c);
        }
        gen_callee_3403e7_002579ec(&frame.f_4c);
        gen_callee_3403e7_002579ec(&frame.f_50);
        gen_callee_3403e7_002579ec(frame.f_54);
      }
      gen_callee_3403e7_002579ec(&frame.f_58);
      gen_callee_3403e7_002579ec(&frame.f_5c);
    }
    gen_callee_5725f3_002579ec(&frame.f_60);
    gen_callee_3403e7_002579ec(&frame.f_64);
    gen_callee_3403e7_002579ec(&frame.f_68);
  }
  return GT_LOAD_P(void, frame.f_40);
}
