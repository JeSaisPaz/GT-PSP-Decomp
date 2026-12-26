/* GT PSP EBOOT 0x0006acd4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006acd4(GenObj_front_06_arg0_eae231 *value, GenObj_front_06_arg1_674245 *object2, void *value3)
{
  GenFrame_0006acd4 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 result;
  GenObj_front_06_0006acd4_tmp *entry;
  s32 state;
  u32 state2;
  float fvalue;
  u32 length;
  GenObj_front_06_0006acd4_tmp5 *entry2;
  u8 *handle;
  GenFp_0006acd4_ptr2 word;
  u8 *handle2;
  entry = gen_callee_d417b3_000671cc(value->f_1c, gt_u32_from_ptr(object2), value3);
  if (entry == 0)
  {
    entry = gen_callee_c35605_000669a0(value, 2);
    state = gen_callee_6fce6e_000669a0(value, 5);
    state2 = gen_callee_e67389_002be690(value3);
    if (state2 == 0x44434f50)
    {
      gen_callee_ec17c4_002be730(frame.f_90, value3, 0);
      gen_callee_fa27df_002be910(frame.f_90, frame.f_a0, 0);
      gen_callee_a72509_002be6dc(frame.f_90);
      gen_callee_ec17c4_002be730(frame.f_94, value3, 1);
      gen_callee_f25b55_002bea8c(frame.f_94, &frame.f_64, 0);
      gen_callee_a72509_002be6dc(frame.f_94);
      gen_callee_80e786_fix9247c8_0006f0b0(GT_LOAD_P(GenObj_front_06_0006acd4_tmp5, value->f_70), frame.f_a0[0], frame.f_64);
    }
    else
      if (state2 < 0x44434f51)
    {
      if (state2 == 0x43414d53)
      {
        entry = (void *) GT_LOAD_P(GenObj_front_06_0006acd4_tmp5, value->f_70);
        gen_callee_ec17c4_002be730(frame.f_80, value3, 0);
        result = gen_callee_414944_002be894(frame.f_80);
        entry->f_7c = result;
        gen_callee_a72509_002be6dc(frame.f_80);
        entry = (void *) GT_LOAD_P(GenObj_front_06_0006acd4_tmp5, value->f_70);
        gen_callee_ec17c4_002be730(frame.f_84, value3, 1);
        fvalue = gen_callee_cd9734_002be8e8(frame.f_84);
        entry->f_80 = fvalue;
        gen_callee_a72509_002be6dc(frame.f_84);
        GT_LOAD_P(GenObj_front_06_0006acd4_tmp5, value->f_70)->f_84 = 0x3f800000;
      }
      else
        if (state2 == 0x434d4f46)
      {
        gen_callee_ec17c4_002be730(frame.f_88, value3, 0);
        gen_callee_fa27df_002be910(frame.f_88, frame.f_a0, 0);
        gen_callee_a72509_002be6dc(frame.f_88);
        gen_callee_ec17c4_002be730(frame.f_8c, value3, 1);
        gen_callee_f25b55_002bea8c(frame.f_8c, &frame.f_64, 0);
        gen_callee_a72509_002be6dc(frame.f_8c);
        gen_callee_fedc06_fix6ede89_0006f194(GT_LOAD_P(GenObj_front_06_0006acd4_tmp5, value->f_70), frame.f_a0[0], frame.f_64);
      }
      else
        if ((state2 == 0x414e494d) && (state != 0))
      {
        if (entry != 0)
        {
          word = GT_LOAD_FN(GenFp_0006acd4_ptr2, GT_LOAD_P(GenVt_0006acd4_object2, object2->f_0)->f_c);
          fvalue = GenBitsF32((u32) (*word)(object2, gen_callee_9ea146_002be6bc(value3)));
          entry2 = GT_LOAD_P(GenObj_front_06_0006acd4_tmp5, value->f_70);
          gen_callee_3d8ad6_0006e5e4(gt_fpu_from_bits(entry2->f_80), fvalue, gt_fpu_from_bits(entry2->f_84), entry, entry2->f_7c);
        }
        GT_LOAD_P(GenObj_front_06_0006acd4_tmp5, value->f_70)->f_7c = 0;
        frame.f_60[0] = (frame.f_60[0] & 0xffffff1f) | 0x40;
        gen_callee_830068_0006b854(frame.f_60, object2, value3);
        gen_callee_aa99eb_0006b894(state, frame.f_60);
      }
    }
    else
    {
      if (state2 == 0x504f5358)
      {
        handle = frame.f_68;
        if (entry == 0)
        {
          return;
        }
        gen_callee_ec17c4_002be730(handle, value3, 0);
        gen_callee_cd9734_002be8e8(handle);
        handle2 = frame.f_6c;
      }
      else
      {
        if (state2 < 0x504f5359)
        {
          if (state2 == 0x44434f54)
          {
            gen_callee_ec17c4_002be730(frame.f_98, value3, 0);
            gen_callee_fa27df_002be910(frame.f_98, frame.f_a0, 0);
            gen_callee_a72509_002be6dc(frame.f_98);
            gen_callee_ec17c4_002be730(frame.f_9c, value3, 1);
            gen_callee_f25b55_002bea8c(frame.f_9c, &frame.f_64, 0);
            gen_callee_a72509_002be6dc(frame.f_9c);
            gen_callee_cb2d45_fixbb5303_0006f260(GT_LOAD_P(GenObj_front_06_0006acd4_tmp5, value->f_70), frame.f_a0[0], frame.f_64);
            return;
          }
          return;
        }
        if (state2 == 0x504f5359)
        {
          handle = frame.f_70;
          if (entry == 0)
          {
            return;
          }
          gen_callee_ec17c4_002be730(handle, value3, 0);
          gen_callee_cd9734_002be8e8(handle);
          handle2 = frame.f_74;
        }
        else
        {
          if (state2 != 0x504f535a)
          {
            return;
          }
          handle = frame.f_78;
          if (entry == 0)
          {
            return;
          }
          gen_callee_ec17c4_002be730(handle, value3, 0);
          gen_callee_cd9734_002be8e8(handle);
          handle2 = frame.f_7c;
        }
      }
      gen_callee_a72509_002be6dc(handle);
      gen_callee_ec17c4_002be730(handle2, value3, 1);
      length = (u32) gen_callee_78534d_002be900(handle2);
      gen_callee_a72509_002be6dc(handle2);
      gen_callee_07846c_00068be8(value->f_1c, frame.f_60, length);
    }
  }
  return;
}
