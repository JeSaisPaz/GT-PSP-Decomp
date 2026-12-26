/* GT PSP EBOOT 0x00227004 - leaf helper */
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

void fn_str_hbytedata_00227004(u32 *object, s32 value2, GenObj_sg2_c5_arg2_af5743 *object3)
{
  GenFrame_00227004 frame;
  u32 result;
  GenObj_sg2_c5_00227004_ptr *entry;
  u32 state;
  s32 state2;
  void *handle;
  s32 *handle2;
  u32 state3;
  u64 result2;
  u64 result3;
  gen_callee_7fc6f1_002c8220(frame.f_50);
  if ((value2 < 1) || ((handle = GT_LOAD_P(void, object3->f_0_ptr1), handle == 0)))
  {
    handle = gen_callee_3b9ef3_002c7d20(frame.f_50, 0, 0);
    label_1:
    if (handle != 0)
    {
      gen_callee_6dc384_00226a84(frame.f_50);
      gen_callee_7fbf53_00293a6c(&frame.f_7c, 1);
      if (object != (&frame.f_7c))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_7c);
      }
      gen_callee_3403e7_002579ec(&frame.f_7c);
      gen_callee_025765_002c80f4(frame.f_50);
      return;
    }

    entry = (void *) (&frame.f_78);
    gen_callee_7fbf53_00293a6c(entry, 0);
    if (((void *) object) != entry)
    {
      gen_callee_a4acde_00257ad8(object, frame.f_78);
    }
  }
  else
  {
    result = gen_callee_91e219_00267f34();
    handle = gen_callee_2796d8_00272f20(handle, result);
    if (handle != 0)
    {
      result = 0;
      if (value2 == 2)
      {
        handle2 = GT_LOAD_P(void, object3->f_4);
        if (handle2 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a7f68);
          handle = 0;
        }
        else
        {
          (void) handle;
        }
        result = GT_LOAD_FN(GenVfn_00227004_1, GT_LOAD_P(GenVt_00227004_object3, *(GT_PTR32(GenVt_00227004_object3) *) handle2)->f_4c)(handle2);
      }
      object3 = (void *) GT_LOAD_P(void, object3->f_0_ptr1);
      if (object3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a7f68);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      GT_LOAD_FN(GenVfn_00227004_2, GT_LOAD_P(GenVt_00227004_object3, *(GT_PTR32(GenVt_00227004_object3) *) object3)->f_c)(&frame.f_5c, object3);
      handle = gen_callee_a90dc9_002c7d20(frame.f_50, GT_LOAD_P(GenObj_sg2_c5_00227004_ptr, frame.f_5c), result);
      if ((((void *) (((GenObj_sg2_c5_00227004_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00227004_ptr, frame.f_5c) + (-0xc))))) != gen_arru8_00570fd0) && ((state2 = gen_callee_fd4175_0035c804(((GenObj_sg2_c5_00227004_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00227004_ptr, frame.f_5c) + (-4))), 0xffffffff), state2 < 1)))
      {
        gen_callee_dfb6e0_0038142c(((GenObj_sg2_c5_00227004_ptr *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00227004_ptr, frame.f_5c) + (-0xc))), frame.f_7f);
      }
      goto label_1;
    }
    handle = GT_LOAD_P(void, object3->f_0_ptr1);
    if (handle == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a7f68);
    }
    result = gen_callee_815aec_0027ced0();
    handle = gen_callee_2796d8_00272f20(handle, result);
    entry = (void *) (&frame.f_74);
    if (handle != 0)
    {
      gen_callee_0dcdde_00267a34(&frame.f_5c, object3);
      entry = gen_callee_b63ae2_00267be8(&frame.f_5c, gen_str_004a8004);
      handle2 = (void *) GT_LOAD_P(void, entry->f_0_ptr);
      if (handle2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a7f68);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      frame.f_48 = GT_LOAD_FN(GenVfn_00227004_1, GT_LOAD_P(GenVt_00227004_object3, *(GT_PTR32(GenVt_00227004_object3) *) handle2)->f_3c)(handle2);
      entry = gen_callee_b63ae2_00267be8(&frame.f_5c, gen_str_004a800c);
      handle2 = (void *) GT_LOAD_P(void, entry->f_0_ptr);
      if (handle2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a7f68);
        handle = 0;
      }
      else
      {
        (void) handle;
      }
      GT_LOAD_FN(GenVfn_00227004_2, GT_LOAD_P(GenVt_00227004_object3, *(GT_PTR32(GenVt_00227004_object3) *) handle2)->f_c)(&frame.f_58, handle2);
      gen_callee_49fea8_00378830(frame.f_44, GT_LOAD_P(u8, frame.f_58), 8);
      result = gen_callee_3c83a6_00267be8(&frame.f_5c, gen_str_004a8018);
      gen_callee_56bc3e_00290da0(&frame.f_54, result);
      if (GT_LOAD_P(GenObj_sg2_c5_00227004_ptr, frame.f_54) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8020);
        handle = 0;
      }
      else
      {
      }
      entry = (void *) GT_LOAD_FN(GenVfn_00227004_3, GT_LOAD_P(GenVt_00227004_object3, *(GT_PTR32(GenVt_00227004_object3) *) GT_LOAD_P(GenObj_sg2_c5_00227004_ptr, frame.f_54))->f_dc)(GT_LOAD_P(GenObj_sg2_c5_00227004_ptr, frame.f_54), 0);
      frame.f_3c = entry->f_0;
      frame.f_38 = entry->f_4;
      frame.f_37 = entry->f_5;
      if (value2 == 2)
      {
        handle2 = GT_LOAD_P(void, object3->f_4);
        if (handle2 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a7f68);
          handle = 0;
        }
        else
        {
          (void) handle;
        }
        state = GT_LOAD_FN(GenVfn_00227004_1, GT_LOAD_P(GenVt_00227004_object3, *(GT_PTR32(GenVt_00227004_object3) *) handle2)->f_3c)(handle2);
        if (state == 0)
          goto label_2;
        state3 = (u32) (((u64) state) * 1000000);
        handle = (void *)(__INTPTR_TYPE__) (((s32) ((((u64) state) * 1000000) >> 0x20)) + ((((s32) state) >> 0x1f) * 1000000));
      }
      else
      {
        label_2:
        state3 = 10000000;

        handle = 0;
      }
      result2 = gen_callee_bf6ff2_0032a05c();
      while (gen_data_00565174 == 1)
      {
        gen_callee_1bd57e_0032a2b8(1000);
        state2 = gen_callee_fe5f67_00316844();
        if (state2 != 0)
          goto label_3;
        result3 = gen_callee_bf6ff2_0032a05c();
        state = ((u32) result3) - ((s32) result2);
        state2 = (((s32) (((u64) result3) >> 0x20)) - ((s32) (((u64) result2) >> 0x20))) - ((u32) (((u32) result3) < state));
        if ((((u32)(__INTPTR_TYPE__) handle) < ((u32) state2)) || ((((u32)(__INTPTR_TYPE__) handle) == ((u32) state2)) && (state3 < state)))
          break;
      }

      state2 = gen_callee_3fda70_0032e09c(gen_arru8_00565170, &frame.f_48);
      if (state2 == 0)
      {
        entry = (void *) (&frame.f_60);
        gen_callee_7fbf53_00293a6c(entry, 0);
        if (((void *) object) != entry)
        {
          gen_callee_a4acde_00257ad8(object, frame.f_60);
        }
      }
      else
      {
        result2 = gen_callee_bf6ff2_0032a05c();
        do
        {
          state2 = gen_callee_f67b8f_0032d9fc(gen_arru8_00565170);
          if ((state2 == 1) || (gen_data_00565178 != 0))
          {
            handle = gen_callee_372f90_0032d9fc(gen_arru8_00565170);
            if (handle == ((void *) 1))
            {
              entry = (void *) (&frame.f_70);
              gen_callee_7fbf53_00293a6c(entry, 1);
              if (((void *) object) != entry)
              {
                gen_callee_a4acde_00257ad8(object, frame.f_70);
              }
            }
            else
            {
              entry = (void *) (&frame.f_6c);
              gen_callee_7fbf53_00293a6c(entry, 0);
              if (((void *) object) != entry)
              {
                gen_callee_a4acde_00257ad8(object, frame.f_6c);
              }
            }
            goto label_4;
          }
          gen_callee_1bd57e_0032a2b8(1000);
          state2 = gen_callee_fe5f67_00316844();
          if (state2 != 0)
          {
            entry = (void *) (&frame.f_64);
            gen_callee_7fbf53_00293a6c(entry, 0);
            if (((void *) object) != entry)
            {
              gen_callee_a4acde_00257ad8(object, frame.f_64);
            }
            goto label_4;
          }
          result3 = gen_callee_bf6ff2_0032a05c();
          state = ((u32) result3) - ((s32) result2);
          state2 = (((s32) (((u64) result3) >> 0x20)) - ((s32) (((u64) result2) >> 0x20))) - ((u32) (((u32) result3) < state));
        }
        while ((((u32) state2) <= ((u32)(__INTPTR_TYPE__) handle)) && ((((u32)(__INTPTR_TYPE__) handle) != ((u32) state2)) || (state <= state3)));
        entry = (void *) (&frame.f_68);
        gen_callee_7fbf53_00293a6c(entry, 0);
        if (((void *) object) != entry)
        {
          gen_callee_a4acde_00257ad8(object, frame.f_68);
        }
      }
      label_4:
      gen_callee_4d4779_002579ec(entry);

      label_3:
      gen_callee_4d4779_002579ec(&frame.f_54);

      if (((GT_LOAD_P(u8, frame.f_58) + (-0xc)) != gen_arru8_00570fd0) && ((handle = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_58) + (-4), 0xffffffff), ((s32) (((u32)(__INTPTR_TYPE__) handle))) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_58) + (-0xc), &frame.f_80);
      }
      gen_callee_3403e7_002579ec(&frame.f_5c);
      goto label_5;
    }
    gen_callee_7fbf53_00293a6c(entry, 0);
    if (((void *) object) != entry)
    {
      gen_callee_a4acde_00257ad8(object, frame.f_74);
    }
  }
  gen_callee_3403e7_002579ec(entry);
  label_5:
  gen_callee_f9bb79_002c80f4(frame.f_50);

  return;
}
