/* GT PSP EBOOT 0x00011dbc - leaf helper */
#include "gen_sg2_c1.h"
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

void fn_str_license_cursor_00011dbc(GenObj_sg2_c1_arg0_024cd2 *value, GenObj_sg2_c1_arg1_a165b4 *value2)
{
  GenFrame_00011dbc frame;
  s8 state;
  u8 word;
  s32 offset;
  GenObj_sg2_c1_00011dbc_tmp2 *entry;
  GenObj_sg2_c1_00011dbc_ptr *entry2;
  void *handle;
  s32 offset2;
  float fvalue;
  void *handle2;
  entry = (void *) GT_LOAD_P(void, value2->f_a8_ptr);
  if (GT_LOAD_P(GenObj_sg2_c1_00011dbc_tmp2, value->f_270) == entry)
  {
    label_1:
    GT_STORE_P(value->f_270_ptr1 , entry);

  }
  else
    if (entry == ((void *) 1))
  {
    gen_callee_80b2a1_0000b6b0(value, value2);
    entry = (void *) GT_LOAD_P(void, value2->f_a8_ptr);
    if (GT_LOAD_P(GenObj_sg2_c1_00011dbc_tmp2, value->f_270) != entry)
      goto label_2;
    GT_STORE_P(value->f_270_ptr1 , entry);
  }
  else
  {
    label_2:
    if (1 < ((s32) (((u32)(__INTPTR_TYPE__) entry))))
    {
      gen_callee_a47d79_0000b7e0(value, value2);
      entry = (void *) GT_LOAD_P(void, value2->f_a8_ptr);
      goto label_1;
    }

    GT_STORE_P(value->f_270_ptr1 , entry);
  }
  gen_callee_8ccab5_0000c010(value, value->f_d0, value2->f_8c_u32);
  gen_callee_8ccab5_0000c010(value, value->f_d4, value2->f_8c_u32);
  gen_callee_8ccab5_0000c010(value, value->f_d8, value2->f_8c_u32);
  handle2 = (void *)(__INTPTR_TYPE__) ((s32) (((u8 *) GT_LOAD_P(void, value->f_26c_ptr)) - ((u8 *) GT_LOAD_P(void, value2->f_8c_ptr))));
  if (((s32) (((u32)(__INTPTR_TYPE__) handle2))) < ((s32) ((-((s32)(__INTPTR_TYPE__) handle2)))))
  {
    handle2 = (void *)(__INTPTR_TYPE__) (-((s32)(__INTPTR_TYPE__) handle2));
  }
  if (((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)
  {
    offset = value->f_278;
  }
  else
  {
    if (value2->f_8c == 0)
    {
      value->f_278_u32 = 0;
    }
    offset = value->f_278;
  }
  if (offset < 1)
  {
    if (((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)
    {
      fvalue = value2->f_b0;
    }
    else
    {
      handle2 = (void *)(__INTPTR_TYPE__) (0xb - gt_fpu_trunc_w(GenDivF((float) (((s32)(__INTPTR_TYPE__) handle2) * value2->f_90), 10.0f)));
      GT_STORE_P(value->f_278_ptr3 , (void *) handle2);
      if (((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 2)
      {
        value->f_278_u32 = 2;
      }
      offset = 0;
      entry2 = GT_LOAD_P(GenObj_sg2_c1_00011dbc_ptr, value->f_180);
      entry = (void *) value;
      while (1)
      {
        offset = offset + 1;
        GT_LOAD_FN(GenVfn_00011dbc_1, GT_LOAD_P(GenVt_00011dbc_ptr, entry2->f_0)->f_1a8)(entry2, 1);
        gen_callee_402ebf_0020b0cc(GT_LOAD_P(s32, entry->f_180), 0, 0.0f);
        if (offset == 3)
          break;
        entry2 = GT_LOAD_P(GenObj_sg2_c1_00011dbc_ptr, entry->f_184);
        entry = ((void *) entry) + 4;
      }

      value->f_26c = value2->f_8c_u32;
      if (value2->f_a8 < 1)
      {
        fvalue = value2->f_b0;
      }
      else
        if (value2->f_8c == 0)
      {
        gen_callee_971047_002b84c4(0.0f, 1.0f, gt_fpu_from_bits(value->f_2d4), gen_str_00494778, 0x7fffffff);
        fvalue = value2->f_b0;
      }
      else
      {
        gen_callee_971047_002b84c4(0.0f, 1.0f, gt_fpu_from_bits(value->f_2d4), gen_str_00494c48, 0x7fffffff);
        fvalue = value2->f_b0;
      }
    }
  }
  else
  {
    value->f_278 = offset + (-1);
    fvalue = value2->f_b0;
  }
  handle2 = (void *)(__INTPTR_TYPE__) gt_fpu_trunc_w(GenMulF(fvalue, 10.0f));
  word = ((s32) (__INTPTR_TYPE__) (handle2)) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, value->f_274_ptr2))));
  if (((s32) (__INTPTR_TYPE__) (((void *) (GT_LOAD_P(void, value->f_274_ptr2) + 1)))) <= ((s32) (__INTPTR_TYPE__) (handle2)))
  {
    if (((s32) (((u32)(__INTPTR_TYPE__) handle2))) < 1)
    {
      GT_STORE_P(value->f_274_ptr3 , (void *) handle2);
    }
    else
    {
      offset = 0;
      do
      {
        offset2 = offset + 1;
        gen_callee_bf895a_00009c94(value, offset);
        offset = offset2;
      }
      while (((u32)(__INTPTR_TYPE__) handle2) != ((u32) offset2));
      GT_STORE_P(value->f_274_ptr3 , (void *) handle2);
    }
    word = 0;
  }
  if (word)
  {
    if (9 < ((s32) (((u32)(__INTPTR_TYPE__) handle2))))
    {
      entry = GT_LOAD_P(GenObj_sg2_c1_00011dbc_tmp2, value2->f_94);
      goto label_3;
    }
    offset2 = 9;
    offset = 3;
    do
    {
      offset = offset2 + (((offset >> 2) - (offset2 >> 0x1f)) * (-10));
      offset2 = offset2 + (-1);
      gen_callee_27d1d1_00009bcc(value, offset);
      offset = (s32) (((u64) (((s64) offset2) * 0x66666667)) >> 0x20);
    }
    while (((s32) (((u32)(__INTPTR_TYPE__) handle2))) <= ((s32) (((u32) offset2))));
    GT_STORE_P(value->f_274_ptr3 , (void *) handle2);
  }
  entry = GT_LOAD_P(GenObj_sg2_c1_00011dbc_tmp2, value2->f_94);
  label_3:
  word = 0;

  if ((0 < ((s32) (((u32)(__INTPTR_TYPE__) entry)))) && ((word = 1, ((s32) (__INTPTR_TYPE__) (((void *) entry))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, value2->f_9c_ptr))))))
  {
    word = 0;
  }
  if ((value2->f_108 == '\0') || (0 < value2->f_110))
  {
    if (word)
    {
      offset = value->f_23c + 0x60;
    }
    else
    {
      offset = value->f_23c;
    }
    gen_callee_6c65f6_0000e198(value, value->f_60, entry, offset);
    entry = (void *) GT_LOAD_P(void, value2->f_9c_ptr);
  }
  else
  {
    gen_callee_99f3ae_0000e198(value, value->f_60, 0xffffffff, value->f_23c_u32);
    entry = (void *) GT_LOAD_P(void, value2->f_9c_ptr);
  }
  if (((s32) (((u32)(__INTPTR_TYPE__) entry))) < 1)
  {
    offset = value->f_23c;
  }
  else
  {
    offset = value->f_23c + 0x60;
  }
  gen_callee_6c65f6_0000e198(value, value->f_5c, entry, offset);
  state = value2->f_108;
  if (state == '\0')
  {
    gen_callee_28c260_0000c3dc(value, value->f_90, value2->f_a4, value2->f_a0, 0);
    if (((s32) value->f_c) == value2->f_110)
    {
      if (value->f_d == value2->f_108)
      {
        value->f_d = value2->f_108;
        return;
      }
      handle = (void *) GT_LOAD_P(void, value->f_6c_ptr);
    }
    else
    {
      handle = (void *) GT_LOAD_P(void, value->f_6c_ptr);
    }
    gen_callee_e6a3fb_0000cfac(value, handle, 0, 0, 0, 2);
    gen_callee_8f9bc8_0000cfac(value, value->f_68, 0, 0, 0, 1);
    gen_callee_8f9bc8_0000cfac(value, value->f_64, 0, 0, 0, 0);
    offset = value2->f_110;
  }
  else
  {
    if (((s32) value->f_c) == value2->f_110)
    {
      if (value->f_d == state)
      {
        value->f_d = state;
        return;
      }
      handle = GT_LOAD_P(void, value->f_8c);
    }
    else
    {
      handle = GT_LOAD_P(void, value->f_8c);
    }
    gen_callee_93920b_0000c3dc(value, handle, value2->f_110, 0, 1);
    value->f_2a4 = value->f_2a0;
    gen_callee_32ec9f_0000cfac(value, value->f_6c, value->f_2a0, value2->f_9c_u32, value2->f_110_u32, 2);
    value->f_2a0 = value->f_29c;
    gen_callee_32ec9f_0000cfac(value, value->f_68, value->f_29c, value2->f_9c_u32, value2->f_110_u32, 1);
    handle = (void *) GT_LOAD_P(void, value2->f_98_ptr);
    GT_STORE_P(value->f_29c_ptr2 , (void *) handle);
    gen_callee_5feff7_0000cfac(value, value->f_64, handle, value2->f_9c_u32, value2->f_110_u32, 0);
    handle = GT_LOAD_P(void, value->f_88);
    value->f_20 = value->f_20 + value2->f_98;
    gen_callee_7fecae_00265b3c(frame.f_30, gen_str_00494878);
    gen_callee_75f6cf_00165160(frame.f_2c);
    gen_callee_79bfe2_00277fd0(handle, frame.f_2c, frame.f_30);
    entry = 0;
    if (frame.f_2c[0] != 0)
    {
      handle2 = (void *)(__INTPTR_TYPE__) frame.f_2c[0];
    }
    gen_callee_5725f3_002579ec(frame.f_2c);
    gen_callee_00f46b_00265d68(frame.f_30);
    offset = value2->f_110;
    if (handle2 != 0)
    {
      if (offset < 1)
      {
        gen_callee_1cf7b6_0000e198(value, handle2, 0xffffffff, value->f_23c_u32);
        offset = value2->f_110;
      }
      else
      {
        gen_callee_5603ba_0000e198(value, handle2, value->f_20_u32, value->f_23c_u32);
        offset = value2->f_110;
      }
    }
  }
  value->f_c = (s8) offset;
  value->f_d_u8 = value2->f_108_u8;
  return;
}
