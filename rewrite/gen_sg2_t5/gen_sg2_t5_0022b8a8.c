/* GT PSP EBOOT 0x0022b8a8 - leaf helper */
#include "gen_sg2_t5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void gen_sg2_t5_0022b8a8(u32 *object, u32 value2, s32 value3, GenObj_sg2_t5_arg3_d1fee7 *object4)
{
  GenFrame_0022b8a8 frame;
  GenObj_sg2_t5_0022b8a8_tmp *entry;
  s32 state;
  void *handle;
  GenObj_sg2_t5_0022b8a8_ptr *entry2;
  u32 *handle2;
  (void) value2;
  if (0 < value3)
  {
    frame.f_70 = 4;
    frame.f_64 = 0x800;
    GT_STORE_P(frame.f_60 , gen_tbl_004c4b40);
    entry2 = GT_LOAD_P(GenObj_sg2_t5_0022b8a8_ptr, object4->f_0);
    frame.f_5c = 6000000;
    frame.f_54 = 1000000;
    frame.f_58 = 6;
    frame.f_48 = 0x3000;
    frame.f_44 = 0x11;
    frame.f_34 = 1;
    frame.f_30 = 20000;
    frame.f_74 = 0;
    frame.f_6c = 0;
    frame.f_68 = 1;
    frame.f_50 = 0;
    frame.f_4c = 0x11;
    frame.f_40 = 0;
    frame.f_3c = 0;
    frame.f_38 = 0;
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8378);
    }
    frame.f_74 = GT_LOAD_FN(GenVfn_0022b8a8_1, GT_LOAD_P(GenVt_0022b8a8_ptr, entry2->f_0)->f_3c)(entry2);
    if ((1 < value3) && (frame.f_74 == 1))
    {
      entry2 = GT_LOAD_P(GenObj_sg2_t5_0022b8a8_ptr, object4->f_4);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        entry = 0;
      }
      else
      {
        (void) entry;
      }
      frame.f_70 = GT_LOAD_FN(GenVfn_0022b8a8_1, GT_LOAD_P(GenVt_0022b8a8_ptr, entry2->f_0)->f_3c)(entry2);
    }
    if (2 < value3)
    {
      entry2 = GT_LOAD_P(GenObj_sg2_t5_0022b8a8_ptr, object4->f_8);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        entry = 0;
      }
      else
      {
        (void) entry;
      }
      frame.f_6c = GT_LOAD_FN(GenVfn_0022b8a8_1, GT_LOAD_P(GenVt_0022b8a8_ptr, entry2->f_0)->f_3c)(entry2);
    }
    if (3 < value3)
    {
      entry2 = GT_LOAD_P(GenObj_sg2_t5_0022b8a8_ptr, object4->f_c);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        entry = 0;
      }
      else
      {
        (void) entry;
      }
      frame.f_64 = GT_LOAD_FN(GenVfn_0022b8a8_1, GT_LOAD_P(GenVt_0022b8a8_ptr, entry2->f_0)->f_3c)(entry2);
      frame.f_64 = frame.f_64 << 1;
    }
    if (4 < value3)
    {
      entry2 = GT_LOAD_P(GenObj_sg2_t5_0022b8a8_ptr, object4->f_10);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        entry = 0;
      }
      else
      {
        (void) entry;
      }
      frame.f_50 = GT_LOAD_FN(GenVfn_0022b8a8_1, GT_LOAD_P(GenVt_0022b8a8_ptr, entry2->f_0)->f_3c)(entry2);
    }
    entry = gen_callee_93b1bb_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
    handle = GT_LOAD_P(void, gen_ptr_004f2648);
    GT_STORE_P(entry->f_14_ptr2 , (void *) gen_func_003061f0);
    GT_STORE_P(entry->f_18_ptr1 , handle);
    entry = gen_callee_93b1bb_00305a04(handle);
    state = gen_callee_d5d42b_0032c284(entry, &frame.f_74);
    if (frame.f_74 == 0)
    {
      if (state == 0)
      {
        handle2 = &frame.f_78;
        gen_callee_8e2b11_00293a6c(handle2, 0);
        if (object != handle2)
        {
          gen_callee_a4acde_00257ad8(object, frame.f_78);
        }
      }
      else
      {
        u32 outcome = 0;
        if ((-1) < entry->f_c)
        {
          state = *((s32 *) (((u8 *) entry) + 0x12a8u));
          while (outcome = 1, state < 1)
          {
            gen_callee_a2e223_0032a2b8(500, 1);
            if (entry->f_c < 0)
            {
              outcome = 0;
              break;
            }
            state = *((s32 *) (((u8 *) entry) + 0x12a8u));
          }

        }
        handle2 = &frame.f_7c;
        gen_callee_4ab686_00293a6c(handle2, outcome);
        if (object != handle2)
        {
          gen_callee_a4acde_00257ad8(object, frame.f_7c);
        }
      }
      gen_callee_3403e7_002579ec(handle2);
    }
    else
    {
      gen_callee_8e2b11_00293a6c(&frame.f_80, (u8) state);
      if (object != (&frame.f_80))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_80);
      }
      gen_callee_3403e7_002579ec(&frame.f_80);
    }
  }
  return;
}
