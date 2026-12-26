/* GT PSP EBOOT 0x0006ca38 - leaf helper */
#include "gen_front_06.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0006ca38(GenObj_front_06_arg0_60d258 *value, u32 value2, void *value3)
{
  GenFrame_0006ca38 frame;
  u32 state;
  s8 *handle;
  GenObj_front_06_0006ca38_tmp2 *entry;
  s8 *handle2;
  float fvalue;
  u32 length;
  void *handle3;
  u32 *handle4;
  u32 *handle5;
  float fvalue2;
  float fvalue3;
  (void) value2;
  state = gen_callee_e67389_002be690(value3);
  if (state == 0x504c434b)
  {
    gen_callee_ec17c4_002be730(frame.f_b0, value3, 0);
    entry = gen_callee_dfa49f_002be894(frame.f_b0);
    gen_callee_a72509_002be6dc(frame.f_b0);
    if (entry == 0)
    {
      gen_callee_e5e30c_0006c8e8(value, 0, 0, 0, 0);
      fvalue = GenBitsF32((u32) 1);
    }
    else
    {
      gen_callee_ec17c4_002be730(frame.f_b4, value3, 1);
      handle = gen_callee_6f72c5_002be900(frame.f_b4);
      gen_callee_a72509_002be6dc(frame.f_b4);
      handle5 = 0;
      if ((handle == 0) || ((*handle) == '\0'))
      {
        handle4 = 0;
        fvalue = GenBitsF32((u32) 0);
      }
      else
      {
        gen_callee_ec17c4_002be730(frame.f_b8, value3, 2);
        handle2 = gen_callee_6f72c5_002be900(frame.f_b8);
        gen_callee_a72509_002be6dc(frame.f_b8);
        handle5 = 0;
        if ((handle2 != 0) && ((*handle2) != '\0'))
        {
          gen_callee_2104c1_0006892c(&frame.f_60, handle2);
          handle5 = &frame.f_50;
          frame.f_50 = frame.f_60;
          frame.f_4c = frame.f_5c;
          frame.f_48 = frame.f_58;
          frame.f_44 = frame.f_54;
        }
        gen_callee_ec17c4_002be730(frame.f_bc, value3, 3);
        handle2 = gen_callee_6f72c5_002be900(frame.f_bc);
        gen_callee_a72509_002be6dc(frame.f_bc);
        if (handle2 == 0)
        {
          handle4 = 0;
        }
        else
          if ((*handle2) == '\0')
        {
          handle4 = 0;
        }
        else
        {
          gen_callee_2104c1_0006892c(&frame.f_80, handle2);
          frame.f_70 = frame.f_80;
          handle4 = &frame.f_40;
          frame.f_68 = frame.f_78;
          frame.f_6c = frame.f_7c;
          frame.f_64 = frame.f_74;
          gen_callee_35b771_003466a0(GenBitsF32((u32) 0x3c8efa35), &frame.f_70);
          frame.f_40 = frame.f_70;
          frame.f_3c = frame.f_6c;
          frame.f_38 = frame.f_68;
          frame.f_34 = frame.f_64;
        }
        gen_callee_ec17c4_002be730(frame.f_c0, value3, 4);
        fvalue = GenBitsF32((u32) gen_callee_414944_002be894(frame.f_c0));
        gen_callee_a72509_002be6dc(frame.f_c0);
      }
      gen_callee_1ba6b4_0006c8e8(value, handle, gt_fpu_bits(fvalue), handle5, handle4);
      fvalue = GenBitsF32((u32) 1);
    }
  }
  else
    if (state < 0x504c434c)
  {
    if (state == 0x44495245)
    {
      gen_callee_ec17c4_002be730(frame.f_9c, value3, 0);
      fvalue = gen_callee_cd9734_002be8e8(frame.f_9c);
      gen_callee_a72509_002be6dc(frame.f_9c);
      gen_callee_ec17c4_002be730(frame.f_a0, value3, 1);
      fvalue3 = gen_callee_cd9734_002be8e8(frame.f_a0);
      gen_callee_a72509_002be6dc(frame.f_a0);
      gen_callee_ec17c4_002be730(frame.f_a4, value3, 2);
      fvalue2 = gen_callee_cd9734_002be8e8(frame.f_a4);
      gen_callee_a72509_002be6dc(frame.f_a4);
      gen_callee_f6648e_0006c51c(fvalue, fvalue3, fvalue2, value);
      fvalue = GenBitsF32((u32) 1);
    }
    else
    {
      fvalue = GenBitsF32((u32) 0);
      if (state == 0x44495259)
      {
        gen_callee_ec17c4_002be730(frame.f_a8, value3, 0);
        entry = gen_callee_dfa49f_002be894(frame.f_a8);
        gen_callee_a72509_002be6dc(frame.f_a8);
        gen_callee_ec17c4_002be730(frame.f_ac, value3, 1);
        fvalue3 = gen_callee_cd9734_002be8e8(frame.f_ac);
        gen_callee_a72509_002be6dc(frame.f_ac);
        if (entry == 0)
        {
          gen_callee_f6648e_0006c51c(0, fvalue3, 0, value);
          fvalue = GenBitsF32((u32) 1);
        }
        else
        {
          fvalue = GenBitsF32((u32) 1);
          GT_LOAD_P(GenObj_front_06_0006ca38_tmp2, value->f_c)->f_84 = gt_fpu_bits(fvalue3);
        }
      }
    }
  }
  else
  {
    if (state == 0x504f5359)
    {
      gen_callee_ec17c4_002be730(frame.f_8c, value3, 0);
      fvalue = gen_callee_cd9734_002be8e8(frame.f_8c);
      gen_callee_a72509_002be6dc(frame.f_8c);
      gen_callee_ec17c4_002be730(frame.f_90, value3, 1);
      handle = gen_callee_6f72c5_002be900(frame.f_90);
      gen_callee_a72509_002be6dc(frame.f_90);
      if ((handle == 0) || ((*handle) == '\0'))
      {
        gen_callee_9508aa_0006c470(fvalue, value);
        return 1;
      }
      entry = GT_LOAD_P(GenObj_front_06_0006ca38_tmp2, value->f_c);
      entry->f_a4 = 1;
      handle3 = ((void *) entry) + 0xac;
      entry->f_a8 = fvalue;
      length = (u32) gen_callee_3d71b6_00331f60(handle);
    }
    else
      if (state == 0x504f535a)
    {
      gen_callee_ec17c4_002be730(frame.f_94, value3, 0);
      fvalue = gen_callee_cd9734_002be8e8(frame.f_94);
      gen_callee_a72509_002be6dc(frame.f_94);
      gen_callee_ec17c4_002be730(frame.f_98, value3, 1);
      handle = gen_callee_6f72c5_002be900(frame.f_98);
      gen_callee_a72509_002be6dc(frame.f_98);
      if ((handle == 0) || ((*handle) == '\0'))
      {
        gen_callee_5c071d_0006c47c(fvalue, value);
        return 1;
      }
      entry = GT_LOAD_P(GenObj_front_06_0006ca38_tmp2, value->f_c);
      entry->f_b0 = 1;
      handle3 = ((void *) entry) + 0xb8;
      entry->f_b4 = fvalue;
      length = (u32) gen_callee_3d71b6_00331f60(handle);
    }
    else
    {
      if (state != 0x504f5358)
      {
        return 0;
      }
      gen_callee_ec17c4_002be730(frame.f_84, value3, 0);
      fvalue = gen_callee_cd9734_002be8e8(frame.f_84);
      gen_callee_a72509_002be6dc(frame.f_84);
      gen_callee_ec17c4_002be730(frame.f_88, value3, 1);
      handle = gen_callee_6f72c5_002be900(frame.f_88);
      gen_callee_a72509_002be6dc(frame.f_88);
      if ((handle == 0) || ((*handle) == '\0'))
      {
        gen_callee_b3d41e_0006c464(fvalue, value);
        return 1;
      }
      entry = GT_LOAD_P(GenObj_front_06_0006ca38_tmp2, value->f_c);
      entry->f_98 = 1;
      handle3 = ((void *) entry) + 0xa0;
      entry->f_9c = fvalue;
      length = (u32) gen_callee_3d71b6_00331f60(handle);
    }
    gen_callee_b337d6_003905c4(handle3, handle, length);
    fvalue = GenBitsF32((u32) 1);
  }
  return gt_fpu_bits(fvalue);
}
