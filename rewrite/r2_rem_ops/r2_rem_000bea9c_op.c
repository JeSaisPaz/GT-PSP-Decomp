/* GT PSP EBOOT 0x000bea9c - leaf helper */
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

void r2_rem_000bea9c_op(GenObj_rem_arg0_237354 *value)
{
  u16 word;
  float *handle;
  GenObj_rem_000bea9c_tmp *handle2;
  u8 word2;
  GenObj_rem_000bea9c_tmp2 *entry;
  GenObj_rem_000bea9c_ptr *entry2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  GenObj_rem_000bea9c_tmp *statep;
  s32 state;
  entry = GT_LOAD_P(GenObj_rem_000bea9c_tmp2, value->f_24);
  word2 = entry->f_a5;
  if (GT_LOAD_P(GenObj_rem_GenObjNest_000bea9c_1, value->f_8)->f_e == '\0')
  {
    if ((entry->f_2 & 4) == 0)
    {
      word = entry->f_2 & 0xfff7;
      word2 = 0;
      entry->f_2 = word;
      goto label_1;
    }
    entry2 = GT_LOAD_P(GenObj_rem_000bea9c_ptr, value->f_1c);
  }
  else
  {
    entry2 = GT_LOAD_P(GenObj_rem_000bea9c_ptr, value->f_1c);
  }
  fvalue = (float) GT_LOAD_FN(GenVfn_000bea9c_1, GT_LOAD_P(GenVt_000bea9c_ptr, entry2->f_0)->f_14)(entry2);
  handle = gen_callee_6e8e86_000db13c(value->f_c, value->f_10);
  fvalue3 = *handle;
  statep = gen_callee_43c90b_bea9c_000db13c(value->f_c, value->f_10);
  fvalue2 = statep->f_4;
  if (fvalue3 < GenMulF(fvalue, 0.5f))
  {
    fvalue3 = GenAddF(fvalue3, fvalue);
  }
  if (fvalue2 < GenMulF(fvalue, 0.5f))
  {
    fvalue2 = GenAddF(fvalue2, fvalue);
  }
  word = entry->f_2;
  if (((word & 0x40) != 0) && ((word & 8) == 0))
  {
    if ((word & 0x80) == 0)
    {
      word2 = 7;
      entry->f_94_u8 = 1;
      goto label_2;
    }
    entry->f_52 = 0x78;
    label_3:
    word2 = 6;

    if ((word & 8) != 0)
    {
      word2 = 8;
      entry->f_94_u8 = 1;
    }
    goto label_1;
  }
  switch (word2)
  {
    case 0:
      word2 = 1;

    case 1:
      if ((word & 0x10) == 0)
    {
      if (entry->f_a7 != '\0')
      {
        word2 = 5;
        entry->f_52 = 0x78;
      }
    }
    else
    {
      word2 = 2;
      if ((word & 0x20) == 0)
      {
        word2 = 4;
      }
      gen_callee_284712_000bb978(3, 1, value);
      word = entry->f_2;
    }
      break;

    case 2:
      if ((word & 0x20) == 0)
    {
      word2 = 4;
      break;
    }
      state = GT_LOAD_FN(GenVfn_000bea9c_2, GT_LOAD_P(GenVt_000bea9c_ptr, entry2->f_0)->f_48)(entry2);
      if (0 < state)
    {
      fvalue = (float) GT_LOAD_FN(GenVfn_000bea9c_3, GT_LOAD_P(GenVt_000bea9c_ptr, entry2->f_0)->f_4c)(entry2, (s32) entry->f_a6);
      if (fvalue2 < GenSubF(fvalue, 25.0f))
      {
        if (GenSubF(fvalue, 25.0f) <= fvalue3)
        {
          if (GT_LOAD_P(GenObj_rem_GenObjNest_000bea9c_1, value->f_8)->f_6c4 < 27.777779f)
          {
            gen_callee_284712_000bb978(4, 1, value);
            word = entry->f_2;
            word2 = 3;
            break;
          }
          word = entry->f_2;
          goto label_4;
        }
        word = entry->f_2;
      }
      else
      {
        word = entry->f_2;
      }
      word2 = 2;
      break;
    }
      word = entry->f_2;
      goto label_4;

    case 3:
      fvalue = (float) GT_LOAD_FN(GenVfn_000bea9c_3, GT_LOAD_P(GenVt_000bea9c_ptr, entry2->f_0)->f_4c)(entry2, (s32) entry->f_a6);
      if ((fvalue2 < fvalue) && (fvalue <= fvalue3))
    {
      word = entry->f_2;
      word2 = 9;
      entry->f_94_u8 = 1;
      break;
    }
      if (fvalue3 < GenAddF(fvalue, 0.5f))
    {
      word = entry->f_2;
      word2 = 3;
      break;
    }
      goto label_5;

    case 4:
      break;

    case 5:
      word2 = 5;
      if (entry->f_a7 == '\0')
    {
      word2 = 1;
      entry->f_52 = 0;
    }
      break;

    case 6:
      goto label_3;

    case 7:

    case 8:
      label_2:
    if (entry->f_94 == '\0')
    {
      word = word & 0xffb7;
      word2 = 1;
      entry->f_2 = word;
    }

      break;

    case 9:
      word2 = 9;
      if (entry->f_94 != '\0')
      break;
      entry->f_2 = word & 0xfff7;
      label_5:
    gen_callee_284712_000bb978(3, 1, value);

      word = entry->f_2;
      label_4:
    word2 = 4;

      break;

    default:
      ;

  }

  label_1:
  entry->f_2 = word & 0xffaf;

  entry->f_a5 = word2;
  return;
}
