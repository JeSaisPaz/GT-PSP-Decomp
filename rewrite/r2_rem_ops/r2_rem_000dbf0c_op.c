/* GT PSP EBOOT 0x000dbf0c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r2_rem_000dbf0c_op(GenObj_rem_arg0_6389b1 *value, u32 value2, u32 value3, u32 value4, s32 value5)
{
  u16 state;
  u8 result;
  u8 state2;
  u16 state3;
  s32 offset;
  u32 result2;
  void *handle;
  GenObj_rem_000dbf0c_ptr *entry;
  u8 result3;
  GenObj_rem_000dbf0c_tmp4 *entry2;
  u32 result4;
  u32 offset2;
  GenObj_rem_000dbf0c_tmp7 *entry3;
  u32 offset3;
  GenObj_rem_000dbf0c_tmp9 *entry4;
  s16 offset4;
  s16 offset5;
  s32 offset6;
  u32 idx3;
  u32 off4;
  s32 res_s;
  u32 ts_base;
  u32 ts_sum;
  (void) value2;
  offset6 = 0;
  offset5 = 0;
  offset4 = 0;
  off4 = 0;
  idx3 = 0;
  while (1)
  {
    offset = gen_callee_7de2b6_000d5f80(value);
    result3 = ((u32) offset) <= idx3;
    idx3 = idx3 + 1U;
    if (result3)
      break;
    entry2 = (GenObj_rem_000dbf0c_tmp4 *) (void *) (((u8 *) GT_LOAD_P(void, value->f_c0_ptr)) + off4);
    offset = gen_callee_e3caa3_000e45e8(entry2);
    offset4 = offset4 + ((u16) (offset != 0));
    offset5 = offset5 + ((u16) (entry2->f_4 != 3));
    offset6 = offset6 + ((u32) (entry2->f_55 != '\0'));
    off4 = off4 + 0x2f8U;
  }

  GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130)->f_4 = offset4;
  GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130)->f_2 = offset5;
  GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130)->f_6 = (s16) offset6;
  if (value->f_640 == 0)
  {
    entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
    label_1:
    entry3->f_12 = 0;

  }
  else
  {
    entry3 = gen_callee_2e47b5_fix27809c_000e0aa8(value->f_640);
    if (entry3 == 0)
    {
      entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
      goto label_1;
    }
    entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
    result = gen_callee_f16c15_000e2f94(GT_LOAD_P(void, value->f_640_ptr), 0xffffffff);
    entry3->f_12 = result;
  }
  entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
  if ((entry3->f_44 < entry3->f_3c) || ((entry3->f_3c == entry3->f_44) && (((void *) GT_LOAD_P(void, entry3->f_40_ptr)) < GT_LOAD_P(void, entry3->f_38_ptr))))
  {
    entry3->f_40 = 0;
    entry3->f_44 = 0;
  }
  entry3 = gen_callee_ca6c5c_000d6a84(value);
  entry4 = ((void *) value) + 4;
  if (entry3 == 0)
  {
    entry3 = gen_callee_fcf688_000d60bc(value);
    entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
    if (entry3 == 0)
      goto label_2;
    entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
    offset3 = entry3->f_38;
    offset2 = entry3->f_3c;
    if (entry4 == 0)
    {
      label_3:
      if ((offset3 != 0) || (offset2 != 0))
      {
        gen_callee_454700_000d81b8(value, 1);
        entry = GT_LOAD_P(GenObj_rem_000dbf0c_ptr, value->f_134);
        if ((entry != 0) && (value->f_1d == '\0'))
        {
          value->f_1d = 1;
          GT_LOAD_FN(GenVfn_000dbf0c_2, GT_LOAD_P(GenVt_000dbf0c_ptr, entry->f_0)->f_40)(entry, ((void *) value) + 4, offset3, offset2);
        }
        if (value4 < offset2)
        {
          entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
        }
        else
        {
          if (value4 == offset2)
          {
            if (value3 < offset3)
            {
              entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
              goto label_2;
            }
            entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
          }
          else
          {
            entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
          }
          value->f_1c = 1;
          value->f_88 = offset3;
          value->f_8c = offset2;
          entry3->f_30 = 0;
          entry3->f_34 = 0;
          entry = GT_LOAD_P(GenObj_rem_000dbf0c_ptr, value->f_134);
          entry3 = ((void *) value) + 4;
          if (entry != 0)
          {
            GT_LOAD_FN(GenVfn_000dbf0c_2, GT_LOAD_P(GenVt_000dbf0c_ptr, entry->f_0)->f_48)(entry, entry3, offset3, offset2);
          }
          result4 = value->f_620;
          result2 = gen_callee_b7f9b5_000d2358(entry3);
          entry4 = gen_callee_313ec8_000ceab0(result4, result2);
          if (entry4 != 0)
          {
            gen_callee_05a649_000d7b10(value, 0, value3, value4);
          }
          res_s = gen_callee_s_000d1d34(entry3);
          idx3 = 0;
          offset = 0;
          if (res_s == (-1))
          {
            entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
          }
          else
          {
            while (1)
            {
              u32 lim = gen_callee_7de2b6_000d5f80(value);
              result3 = lim <= idx3;
              idx3 = idx3 + 1U;
              if (result3)
                break;
              gen_callee_446fbe_000e44b8(value->f_c0 + offset, 0, value3, value4);
              offset = offset + 0x2f8;
            }

            entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
          }
        }
      }

      goto label_2;
    }
    if (value->f_30 != 2)
    {
      if (entry3->f_a < 2)
        goto label_3;
      entry3 = gt_ptr_from_u32((u32) gen_callee_10a27c_000e1218(*((u32 *) (((u8 *) value) + 0x640))));
      if (entry3 == 0)
      {
        entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
        goto label_2;
      }
      ts_base = gen_callee_u_000d1e70(((u8 *) value) + 4);
      entry4 = gen_callee_a1b4f8_000e272c(GT_LOAD_P(void, value->f_640_ptr), 1);
      ts_sum = ts_base + offset3;
      if (entry4 == 0)
      {
        offset2 = offset2 - (u32) (offset3 < ts_sum);
        if (value4 <= offset2)
        {
          if (offset2 == value4)
          {
            if (ts_sum < value3)
            {
              entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
              goto label_4;
            }
            entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
          }
          else
          {
            entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
          }
          goto label_2;
        }
        entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
      }
      else
      {
        offset2 = offset2 - (u32) (offset3 < ts_sum);
        if (value4 < offset2)
        {
          label_5:
          entry4 = (void *) GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);

          entry4->f_38_u32 = ts_base + value3;
          entry4->f_3c = ((u32) ((ts_base + value3) < value3)) + value4;
          if (gen_callee_u_000d2358(((u8 *) value) + 4) == 2U)
          {
            entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
          }
          else
          {
            gen_callee_fb7e18_000d87c0(value, 1);
            entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
          }
        }
        else
          if (value4 == offset2)
        {
          if (value3 < ts_sum)
            goto label_5;
          entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
        }
        else
        {
          entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
        }
      }
      label_4:
      entry3->f_a = 1;

      entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
      goto label_2;
    }
  }
  else
  {
    result4 = value->f_620;
    result2 = gen_callee_b7f9b5_000d2358(entry4);
    entry3 = gen_callee_313ec8_000ceab0(result4, result2);
    if (entry3 == 0)
    {
      entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
    }
    else
    {
      gen_callee_05a649_000d7b10(value, 0, value3, value4);
      entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
    }
    offset2 = entry3->f_40;
    offset3 = entry3->f_44;
    if ((offset2 == 0) && (offset3 == 0))
    {
      state2 = value->f_5b9;
      label_6:
      if ((state2 != '\0') || ((offset = gen_callee_d3e426_000d6168(value), offset < ((s32) ((u32) entry3->f_8)))))
        goto label_7;

      state3 = entry3->f_4_u16;
      if (state3 == 0)
      {
        entry3 = gen_callee_7960cb_000d22fc(entry4);
        if (entry3 == 0)
          goto label_7;
        state3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130)->f_4;
        state = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130)->f_6;
      }
      else
      {
        state = entry3->f_6_u16;
      }
      if (state < state3)
      {
        entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
      }
      else
        if (state == 0)
      {
        entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
      }
      else
      {
        if ((offset2 == 0) && (offset3 == 0))
          goto label_7;
        if (value->f_640 == 0)
        {
          state2 = value->f_28;
          goto label_8;
        }
        entry3 = gen_callee_3ddffc_fix59542d_000e111c(value->f_640);
        if (entry3 == 0)
        {
          entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
        }
        else
        {
          gen_callee_e86a74_000d2fd4(value, value->f_648, 1, 0xffffffff);
          entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
        }
      }
    }
    else
    {
      if (value4 < offset3)
      {
        state2 = value->f_5b9;
        goto label_6;
      }
      if ((value4 == offset3) && (value3 < offset2))
      {
        state2 = value->f_5b9;
        goto label_6;
      }
      label_7:
      gen_callee_bb381f_000e6900(value);

      entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
      value->f_1c = 0;
      value->f_1d = 0;
      entry3->f_38 = 0;
      entry3->f_3c = 0;
      entry3 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130);
      entry3->f_40 = 0;
      entry3->f_44 = 0;
      GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130)->f_f_u8 = GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130)->f_13 == '\0';
      entry = GT_LOAD_P(GenObj_rem_000dbf0c_ptr, value->f_134);
      if (entry == 0)
      {
        state2 = value->f_1f;
      }
      else
        if (GT_LOAD_P(GenObj_rem_000dbf0c_tmp7, value->f_130)->f_13 == '\0')
      {
        if (((value->f_640 != 0) && (value->f_5bb == '\0')) || ((result3 = 0, value->f_26 != '\0')))
        {
          result2 = gen_callee_a541d8_000d6160(value, 0);
          value->f_144_u32 = result2;
          entry3 = 0;
          offset = 0;
          do
          {
            if (((void *) entry3) < GT_LOAD_P(void, value->f_144_ptr))
            {
              *((u16 *) (((void *) GT_LOAD_P(void, value->f_140)) + offset)) = *((u16 *) (((void *) GT_LOAD_P(void, value->f_138)) + offset));
            }
            else
            {
              *((u16 *) (((void *) GT_LOAD_P(void, value->f_140)) + offset)) = 0xffff;
            }
            entry3 = ((void *) entry3) + 1;
            offset = offset + 2;
          }
          while (entry3 != ((void *) 4));
          gen_callee_610ca9_000d0d24(entry4);
          result3 = value->f_144 != 0;
          entry3 = gen_callee_58bf27_000d0c9c(entry4);
          entry = GT_LOAD_P(GenObj_rem_000dbf0c_ptr, value->f_134);
          if ((entry3 != 0) && (value->f_5bc == '\0'))
          {
            result3 = 0;
          }
        }
        GT_LOAD_FN(GenVfn_000dbf0c_3, GT_LOAD_P(GenVt_000dbf0c_ptr, entry->f_0)->f_4c)(entry, result3, value->f_2c);
        state2 = value->f_1f;
      }
      else
      {
        state2 = value->f_1f;
      }
      if ((state2 == '\0') && ((entry3 = gen_callee_fcf688_000d60bc(value), (entry3 == 0) || ((entry3 = gen_callee_ad3d0f_000d0c18(entry4), entry3 == 0)))))
      {
        entry3 = gen_callee_fcf688_000d60bc(value);
        if (entry3 == 0)
        {
          entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
        }
        else
        {
          gen_callee_454700_000d81b8(value, 2);
          entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
        }
      }
      else
      {
        gen_callee_97a19f_000d9b6c(value);
        entry4 = (void *) GT_LOAD_P(void, value->f_640_ptr);
      }
    }
    label_2:
    if (entry4 == 0)
    {
      state2 = value->f_28;
      goto label_8;
    }

  }
  result2 = 0;
  if (0 < offset6)
  {
    entry3 = gen_callee_2f3be5_000d60bc(value, 0);
    result2 = 1;
    if (entry3 == 0)
    {
      result2 = 0;
    }
  }
  gen_callee_9103c9_000dbda0(value, result2);
  state2 = value->f_28;
  label_8:
  if (state2 != '\0')
  {
    if (GT_LOAD_P(GenObj_rem_000dbf0c_ptr, value->f_134) == 0)
    {
      value->f_28 = 0;
    }
    else
    {
      GT_LOAD_FN(GenVfn_000dbf0c_1, GT_LOAD_P(GenVt_000dbf0c_obj1, ((GenObj_rem_000dbf0c_obj1 *) GT_LOAD_P(GenObj_rem_000dbf0c_ptr, value->f_134))->f_0)->f_54)(((GenObj_rem_000dbf0c_obj1 *) GT_LOAD_P(GenObj_rem_000dbf0c_ptr, value->f_134)));
      value->f_28 = 0;
    }
  }

  entry3 = gen_callee_bbab29_000d5ccc(value);
  if (entry3 == 0)
  {
    value->f_98 = value->f_98 + value5;
  }
  return;
}
