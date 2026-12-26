/* GT PSP EBOOT 0x000def80 - leaf helper */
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
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000def80_op(GenObj_rem_arg0_689e15 *value)
{
  GenFrame_000def80 frame;
  GenObj_rem_000def80_tmp *entry;
  GenObj_rem_000def80_ptr *entry2;
  u32 result;
  GenObj_rem_000def80_ptr2 *entry3;
  u8 *cursor;
  void *handle;
  GenObj_rem_000def80_ptr3 *entry4;
  u32 ref;
  u32 coff;
  gen_callee_a2a50d_000d5b1c(value, 1);
  gen_callee_331b97_000d3214(value, 1);
  if (value->f_77c == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_780_ptr);
  }
  else
  {
    gen_callee_f5e29f_0035dfc0(value->f_77c);
    value->f_77c_u32 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_780_ptr);
  }
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_61c_ptr);
  }
  else
  {
    gen_callee_f5e29f_0035dfc0(value->f_77c);
    value->f_780 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_61c_ptr);
  }
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_620_ptr);
  }
  else
  {
    gen_callee_2e717b_00360654(value->f_61c);
    value->f_61c = 0;
    entry = (void *) GT_LOAD_P(void, value->f_620_ptr);
  }
  if (entry == 0)
  {
    entry2 = (void *) GT_LOAD_P(void, value->f_594_ptr);
  }
  else
  {
    gen_callee_2e717b_00360654(value->f_61c);
    value->f_620 = 0;
    entry2 = (void *) GT_LOAD_P(void, value->f_594_ptr);
  }
  if (entry2 == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_13c_ptr);
  }
  else
  {
    GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
    value->f_594 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_13c_ptr);
  }
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_138_ptr);
  }
  else
  {
    gen_callee_f5e29f_0035dfc0(value->f_77c);
    value->f_13c = 0;
    entry = (void *) GT_LOAD_P(void, value->f_138_ptr);
  }
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_140_ptr);
  }
  else
  {
    gen_callee_f5e29f_0035dfc0(value->f_77c);
    value->f_138 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_140_ptr);
  }
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_130_ptr);
  }
  else
  {
    gen_callee_f5e29f_0035dfc0(value->f_77c);
    value->f_140 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_130_ptr);
  }
  if (entry != 0)
  {
    gen_callee_2e717b_00360654(value->f_61c);
    value->f_130 = 0;
  }
  gen_callee_51f363_000e0464(GT_LOAD_P(void, value->f_63c_ptr));
  entry = (void *) GT_LOAD_P(void, value->f_63c_ptr);
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_12c_ptr);
  }
  else
  {
    gen_callee_ce8023_000e1a34(entry);
    gen_callee_b738e8_00360654(entry);
    value->f_63c = 0;
    entry = (void *) GT_LOAD_P(void, value->f_12c_ptr);
  }
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_c0_ptr);
  }
  else
  {
    gen_callee_f5e29f_0035dfc0(value->f_77c);
    value->f_12c = 0;
    entry = (void *) GT_LOAD_P(void, value->f_c0_ptr);
  }
  coff = 0;
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_18_ptr);
  }
  else
  {
    do
    {
      gen_callee_a959b8_000e4184(((u8 *) entry) + coff);
      coff = coff + 0x2f8U;
      entry = (void *) GT_LOAD_P(void, value->f_c0_ptr);
    }
    while (coff != 0xbe0U);
    if (entry != 0)
    {
      cursor = ((void *) entry) + ((*((s32 *) (((void *) entry) + (-4)))) * 0x2f8);
      while (handle = cursor + (-0x2f8), ((void *) cursor) != entry)
      {
        entry = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0x48))));
        GT_STORE_P(*((GT_PTR32(GT_PTR32(u8)) *) (cursor + (-0x10))), gen_tbl_004bdaa8);
        gen_callee_209f0e_00330888(entry);
        cursor = handle;
        if (entry->f_2c == 0)
        {
          gen_callee_fc257e_00330b24(entry);
          entry3 = (void *) GT_LOAD_P(void, entry->f_38_ptr);
          if (entry3 != 0)
          {
            GT_LOAD_FN(GenVfn_000def80_2, GT_LOAD_P(GenVt_000def80_ptr2, entry3->f_0)->f_0)(entry3, GT_LOAD_P(void, entry->f_34_ptr));
            entry->f_38 = 0;
            entry->f_34 = 0;
          }
          gen_callee_da16fc_00324be0(entry);
          gen_callee_b738e8_00360654(entry);
          entry = (void *) GT_LOAD_P(void, value->f_c0_ptr);
        }
        else
        {
          entry3 = 0;
          entry2 = 0;
          entry->f_2c = entry->f_2c + (-1);
          if (entry->f_2c == 0)
          {
            entry4 = (void *) GT_LOAD_P(void, entry->f_34_ptr);
            if (entry4 != 0)
            {
              entry3 = (void *) GT_LOAD_P(void, entry->f_38_ptr);
              entry->f_34 = 0;
              entry->f_38 = 0;
              entry2 = (void *) entry4;
            }
            if (entry->f_30 != '\0')
            {
              gen_callee_c65ae2_00330c1c(entry);
            }
          }
          gen_callee_fc257e_00330b24(entry);
          if (entry2 != 0)
          {
            GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
          }
          if (entry3 == 0)
          {
            entry = (void *) GT_LOAD_P(void, value->f_c0_ptr);
          }
          else
          {
            GT_LOAD_FN(GenVfn_000def80_2, GT_LOAD_P(GenVt_000def80_ptr2, entry3->f_0)->f_0)(entry3, entry2);
            entry = (void *) GT_LOAD_P(void, value->f_c0_ptr);
          }
        }
      }

      gen_callee_116877_0035dfc0(((void *) entry) + (-8));
      value->f_c0 = 0;
    }
    entry = (void *) GT_LOAD_P(void, value->f_18_ptr);
  }
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_14_ptr);
  }
  else
  {
    gen_callee_98d0ce_000f9fd8(entry);
    gen_callee_b738e8_00360654(entry);
    value->f_18 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_14_ptr);
  }
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_644_ptr);
  }
  else
  {
    gen_callee_b30f71_000fa99c(entry);
    gen_callee_b738e8_00360654(entry);
    value->f_14 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_644_ptr);
  }
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_154_ptr);
  }
  else
  {
    gen_callee_f5e29f_0035dfc0(value->f_77c);
    value->f_644 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_154_ptr);
  }
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_598_ptr);
  }
  else
  {
    gen_callee_1864f3_000f0a40(entry);
    gen_callee_b738e8_00360654(entry);
    value->f_154 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_598_ptr);
  }
  if (entry != 0)
  {
    gen_callee_2e717b_00360654(value->f_61c);
    value->f_598 = 0;
  }
  gen_callee_026ca0_00315f60(((void *) value) + 0x718);
  if (value->f_62c == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_634_ptr);
  }
  else
  {
    gen_callee_2e717b_00360654(value->f_61c);
    value->f_62c_u32 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_634_ptr);
  }
  if (entry != 0)
  {
    gen_callee_2e717b_00360654(value->f_61c);
    value->f_634 = 0;
  }
  gen_callee_a34a94_003163f4(((void *) value) + 0x718);
  gen_callee_da16fc_00324be0(((GenObj_rem_arg0_689e15 *)(void *)(((u8 *)(value)) + (0x6cc))));
  entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_6b8);
  if (entry2 == 0)
  {
    label_1:
    entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_6b0);

  }
  else
  {
    ref = entry2->f_4;
        entry2->f_4 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
      ref = entry2->f_8;
      entry2->f_8 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_c)(entry2);
        goto label_1;
      }
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_6b0);
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_6b0);
    }
  }
  if (entry2 == 0)
  {
    label_2:
    entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_6a8);

  }
  else
  {
    ref = entry2->f_4;
        entry2->f_4 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
      ref = entry2->f_8;
      entry2->f_8 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_c)(entry2);
        goto label_2;
      }
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_6a8);
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_6a8);
    }
  }
  if (entry2 == 0)
  {
    label_3:
    result = value->f_698_u32;

  }
  else
  {
    ref = entry2->f_4;
        entry2->f_4 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
      ref = entry2->f_8;
      entry2->f_8 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_c)(entry2);
        goto label_3;
      }
      result = value->f_698_u32;
    }
    else
    {
      result = value->f_698_u32;
    }
  }
  gen_callee_01936d_0038be44(result, value->f_69c, frame.f_2f);
  if (value->f_698 == 0)
  {
    entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_694);
  }
  else
  {
    gen_callee_8940b3_00331254(value->f_698);
    entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_694);
  }
  if (entry2 == 0)
  {
    label_4:
    entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_68c);

  }
  else
  {
    ref = entry2->f_4;
        entry2->f_4 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
      ref = entry2->f_8;
      entry2->f_8 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_c)(entry2);
        goto label_4;
      }
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_68c);
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_68c);
    }
  }
  if (entry2 == 0)
  {
    label_5:
    entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_684);

  }
  else
  {
    ref = entry2->f_4;
        entry2->f_4 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
      ref = entry2->f_8;
      entry2->f_8 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_c)(entry2);
        goto label_5;
      }
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_684);
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_684);
    }
  }
  if (entry2 == 0)
  {
    label_6:
    entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_67c);

  }
  else
  {
    ref = entry2->f_4;
        entry2->f_4 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
      ref = entry2->f_8;
      entry2->f_8 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_c)(entry2);
        goto label_6;
      }
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_67c);
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_67c);
    }
  }
  if (entry2 == 0)
  {
    label_7:
    entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_674);

  }
  else
  {
    ref = entry2->f_4;
    entry2->f_4 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
      ref = entry2->f_8;
      entry2->f_8 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_c)(entry2);
        goto label_7;
      }
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_674);
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_674);
    }
  }
  entry4 = (void *) ((u8 *) value + 0x65c);
  if (entry2 == 0)
  {
    label_8:
    entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_66c);

  }
  else
  {
    ref = entry2->f_4;
    entry2->f_4 = ref - 1;
    if (ref == 1)
    {
      GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
      ref = entry2->f_8;
      entry2->f_8 = ref - 1;
      if (ref == 1)
      {
        GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_c)(entry2);
        goto label_8;
      }
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_66c);
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_rem_000def80_ptr, value->f_66c);
    }
  }
  if (entry2 != 0)
  {
    ref = entry2->f_4;
    entry2->f_4 = ref - 1;
    if (ref != 1)
    {
      entry = (void *) GT_LOAD_P(void, entry4->f_0_ptr);
      goto label_9;
    }
    GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_8)(entry2);
    ref = entry2->f_8;
    entry2->f_8 = ref - 1;
    if (ref != 1)
    {
      entry = (void *) GT_LOAD_P(void, entry4->f_0_ptr);
      goto label_9;
    }
    GT_LOAD_FN(GenVfn_000def80_1, GT_LOAD_P(GenVt_000def80_ptr, entry2->f_0)->f_c)(entry2);
  }
  entry = (void *) GT_LOAD_P(void, entry4->f_0_ptr);
  label_9:
  gen_callee_5158ef_0038be44(entry, value->f_660, &frame.f_30);

  if (entry4->f_0 != 0)
  {
    gen_callee_8940b3_00331254(value->f_698);
  }
  entry3 = (void *) GT_LOAD_P(void, value->f_614_ptr);
  if (entry3 != 0)
  {
    GT_LOAD_FN(GenVfn_000def80_2, GT_LOAD_P(GenVt_000def80_ptr2, entry3->f_0)->f_0)(entry3, GT_LOAD_P(void, value->f_610_ptr));
    value->f_614 = 0;
    value->f_610 = 0;
  }
  gen_callee_ad8094_00324dc4((void *) ((u8 *) value + 0x5e8));
  GT_STORE_P(value->f_5d8 , gen_tbl_004bf728);
  GT_STORE_P(value->f_5e0 , gen_tbl_004bf728);
  gen_callee_f20663_002cc574((void *) ((u8 *) value + 0x158));
  gen_callee_ad8094_00324dc4((void *) ((u8 *) value + 0xf0));
  gen_callee_ad8094_00324dc4((void *) ((u8 *) value + 200));
  gen_callee_cb7df2_000d1cf0((void *) ((u8 *) value + 0xc));
  gen_callee_cb7df2_000d1cf0((void *) ((u8 *) value + 4));
  return;
}
