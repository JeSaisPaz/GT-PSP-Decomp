/* GT PSP EBOOT 0x00300d98 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_00300d98(GenObj_2c_retry_arg0_5fd5b4 *object, s32 value2, s32 value3, s32 value4)
{
  GenFrame_00300d98 frame;
  volatile u8 gt_stack_pad[16];
  (void) gt_stack_pad[0];
  GenObj_2c_retry_00300d98_ptr *entry;
  s32 state;
  u32 *handle;
  state = 0x40;
  if (value3 != 0)
  {
    state = value3;
  }
  entry = gen_callee_0c0786_0035e344(0x120);
  frame.f_3c = 0x40;
  frame.f_40 = 0x100;
  if (value4 != 0)
  {
    frame.f_40 = value4 << 2;
    frame.f_3c = value4;
  }
  handle = &entry->f_7c;
  entry->f_c = 0xffff;
  entry->f_1c = 0xffff;
  entry->f_0 = 0;
  entry->f_4 = 0;
  entry->f_8 = 0;
  entry->f_e = 0xffff;
  GT_STORE_P(entry->f_14_ptr1 , entry);
  entry->f_10 = 0;
  entry->f_1e = 0xffff;
  GT_STORE_P(entry->f_24_ptr1 , entry);
  entry->f_20 = 0;
  entry->f_30 = 0;
  entry->f_34 = 0;
  entry->f_2c = 0;
  entry->f_38 = 0;
  entry->f_3c = 0;
  entry->f_40 = 0;
  entry->f_48 = 0;
  entry->f_4c = 0;
  entry->f_44 = 0;
  entry->f_50 = 0xffff;
  entry->f_52 = 0xffff;
  GT_STORE_P(entry->f_58 , &entry->f_44);
  entry->f_54 = 0;
  entry->f_64 = 0;
  entry->f_68 = 0;
  entry->f_60 = 0;
  entry->f_6c = 0xffff;
  entry->f_6e = 0xffff;
  GT_STORE_P(entry->f_74 , &entry->f_60);
  entry->f_70 = 0;
  entry->f_7c = 0;
  entry->f_80 = 0;
  entry->f_84 = 0;
  entry->f_8a = 0xffff;
  GT_STORE_P(entry->f_90 , handle);
  entry->f_9a = 0xffff;
  entry->f_8c = 0;
  GT_STORE_P(entry->f_a0 , handle);
  entry->f_88 = 0xffff;
  entry->f_9c = 0;
  entry->f_98 = 0xffff;
  entry->f_a8 = 0;
  entry->f_ac = 0;
  entry->f_b0 = 0;
  gen_callee_51540f_004466b0(entry, state);
  gen_callee_88ad51_004464ac(&entry->f_2c, state);
  gen_callee_a07f9b_004463b8(&entry->f_a8, frame.f_3c);
  gen_callee_d75ca3_004462c4(&entry->f_38, 2);
  gen_callee_10d27f_004468f8(((void *) entry) + 68, 0x20);
  gen_callee_ae073d_004467cc(((void *) entry) + 96, frame.f_40);
  gen_callee_c0afe4_00446594(handle, state);
  entry->f_b4 = 0;
  entry->f_b8 = 0xc11ccccd;
  entry->f_bc = 0;
  entry->f_c0 = 0;
  entry->f_c4 = 0;
  entry->f_c8 = 0;
  entry->f_cc = 0;
  entry->f_d0 = 0;
  entry->f_dc = 0;
  entry->f_d8 = 0;
  entry->f_d4 = 0;
  entry->f_e0 = 0;
  entry->f_e8 = 0;
  entry->f_e4 = 0;
  entry->f_f4 = 0;
  entry->f_ec = 0;
  entry->f_f0 = 0;
  entry->f_11c = 0x3f000000;
  entry->f_108 = 5;
  entry->f_10c = 0x37d1b717;
  entry->f_110 = 0x3a9fb50f;
  entry->f_118 = 0x3dcccccd;
  entry->f_f8 = 0;
  entry->f_114 = 0x3dcccccd;
  GT_STORE_P(object->f_0_ptr1 , entry);
  if ((gen_u8_00573330 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00573330), state != 0)))
  {
    GT_STORE_P(gen_ptr_00573338 , gen_tbl_004d39b0);
    gen_callee_a3228d_00360494(gen_arru8_00573330);
  }
  GT_STORE_P(object->f_4 , gen_arru8_00573338);
  state = 0x60;
  if (value2 != 0)
  {
    state = value2;
  }
  gen_callee_8ccd78_002ff9f8(object, state, 0x10);
  return;
}
