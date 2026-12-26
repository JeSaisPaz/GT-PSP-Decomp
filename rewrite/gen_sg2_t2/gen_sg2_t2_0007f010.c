/* GT PSP EBOOT 0x0007f010 - leaf helper */
#include "gen_sg2_t2.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 gen_sg2_t2_0007f010(GenObj_sg2_t2_arg0_09b623 *value, void *value2, s32 value3)
{
  GenFrame_0007f010 frame;
  GenObj_sg2_t2_0007f010_tmp *entry;
  GenObj_sg2_t2_0007f010_ptr *entry2;
  s32 word;
  s32 state = 0;
  word = 0;
  if ((value3 != 0) && ((state = gen_callee_af19ae_0007d8a0(value3), state < 0)))
  {
    return 0;
  }
  entry2 = (void *) (&value->f_c);
  if (GT_LOAD_P(GenObj_sg2_t2_0007f010_ptr, value->f_c)->f_4c == 0)
  {
    entry = 0;
  }
  else
  {
    entry = gen_callee_1b79a5_00099d64(gt_ptr_from_u32(*((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0xc)))) + 0x4c))));
    if (entry == 0)
    {
      entry = 0;
    }
    else
    {
      entry = GT_LOAD_P(GenObj_sg2_t2_0007f010_tmp, entry->f_50);
    }
  }
  frame.f_70 = gen_data_00485980;
  frame.f_6c = gen_data_00485984;
  frame.f_68 = gen_data_00485988;
  switch (state)
  {
    case 3:
      gen_callee_8e9436_003a1174(&frame.f_70, ((void *) GT_LOAD_P(void, entry2->f_0_ptr)) + 0x59c);
      entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
      break;

    case 4:
      gen_callee_8e9436_003a1174(&frame.f_70, ((void *) GT_LOAD_P(void, entry2->f_0_ptr)) + 0x5e4);
      entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
      break;

    case 5:
      gen_callee_8e9436_003a1174(&frame.f_70, ((void *) GT_LOAD_P(void, entry2->f_0_ptr)) + 0x5c0);
      entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
      break;

    case 6:
      gen_callee_8e9436_003a1174(&frame.f_70, ((void *) GT_LOAD_P(void, entry2->f_0_ptr)) + 0x608);
      entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
      break;

    case 7:
      gen_callee_1f2c55_0007e33c(&frame.f_70, entry2->f_0 + 0x130, 0, 1);
      entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
      break;

    case 8:
      gen_callee_1f2c55_0007e33c(&frame.f_70, entry2->f_0 + 0x130, 2, 1);
      entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
      break;

    case 9:
      gen_callee_1f2c55_0007e33c(&frame.f_70, entry2->f_0 + 0x130, 1, 0);
      entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
      break;

    case 10:
      gen_callee_1f2c55_0007e33c(&frame.f_70, entry2->f_0 + 0x130, 3, 0);
      entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
      break;

    case 0xb:
      if (entry != 0)
    {
      gen_callee_095942_003a1174(&frame.f_70, ((void *) entry) + 0x34);
      entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
      break;
    }

    default:
      label_1:
    entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);

      break;

    case 0xc:
      if (entry != 0)
    {
      gen_callee_095942_003a1174(&frame.f_70, ((void *) entry) + 0xc4);
    }
      goto label_1;

  }

  gen_callee_3fe679_00347114(gt_fpu_from_bits(entry->f_140), gt_fpu_from_bits(entry->f_144), gt_fpu_from_bits(entry->f_148), ((void *) entry) + 0x130, value2);
  if (state == 0xd)
  {
    gen_callee_05102b_0034a734(&frame.f_60, value2);
    gen_callee_5843d2_0007ee34(value2, &frame.f_60, ((void *) GT_LOAD_P(void, entry2->f_0_ptr)) + 0x164);
  }
  frame.f_2c = frame.f_6c;
  frame.f_28 = frame.f_68;
  frame.f_24 = 0x3f800000;
  frame.f_60 = 0x3f800000;
  frame.f_50 = 0;
  frame.f_40 = 0;
  frame.f_5c = 0;
  frame.f_4c = 0x3f800000;
  frame.f_3c = 0;
  frame.f_58 = 0;
  frame.f_48 = 0;
  frame.f_38 = 0x3f800000;
  frame.f_54 = 0;
  frame.f_44 = 0;
  frame.f_34 = 0;
  frame.f_30 = frame.f_70;
  gen_callee_a134fa_0034a9d4(value2, &frame.f_60);
  return 1;
}
