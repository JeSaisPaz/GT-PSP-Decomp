/* GT PSP EBOOT 0x003696b4 - fixed point / vector helper */
#include "p2r9g_b13_01.h"
u32 p2r9g_p2r9g_b13_01_003696b4(float *object, float *object2, s32 value3, s32 value4, s32 value5, s32 *value6)
{
  u32 work[22] GT_FRAME_INIT; /* EBOOT reads unwritten stack arrays here; 0 matches the allowed deterministic choice. */
  float buf_a[20] GT_FRAME_INIT;
  float buf_b[19] GT_FRAME_INIT;
  float buf_c[21] GT_FRAME_INIT;
  s32 block;
  s32 taps;
  s32 adj;
  s32 p3;
  s32 p4;
  s32 mode;
  float *out;
  s32 *weights;
  s32 i5, i7, i12, idx, i2;
  u32 u8v, u19;
  int found;
  float f16, f17, f18;
  float *pf;
  float *pf2;
  float *pf3;
  float *pf4;
  u32 *pu;
  s32 k;

  block = value3 + (-3);
  if (block < 0)
  {
    block = value3 + 4;
  }
  block = block >> 3;
  taps = gen_arrs32_0049264c[value5];
  adj = block * (-8);
  p4 = value4 + (-1);
  mode = value5;
  out = object2;
  weights = value6;
  if (block < 0)
  {
    adj = 0;
    block = 0;
  }
  p3 = value3 + adj;
  adj = p3 + (-8);
  i5 = block - p4;
  if ((-1) < (taps + p4))
  {
    i7 = 0;
    k = i5;
    pf = buf_a;
    do
    {
      i7 = i7 + 1;
      f17 = 0.0f;
      if ((-1) < k)
      {
        f17 = (float) weights[k];
      }
      *pf = f17;
      k = k + 1;
      pf = pf + 1;
    }
    while (i7 <= (taps + p4));
  }
  i5 = 0;
  pf = buf_c;
  if ((-1) < taps)
  {
    do
    {
      pf = pf + 1;
      f17 = 0.0f;
      if ((-1) < p4)
      {
        pf4 = buf_a + i5 + p4;
        i7 = 0;
        pf2 = object;
        do
        {
          f18 = *pf2;
          f16 = *pf4;
          i7 = i7 + 1;
          pf2 = pf2 + 1;
          pf4 = pf4 - 1;
          f17 = GenAddF(f17, GenMulF(f18, f16));
        }
        while (i7 <= p4);
      }
      i5 = i5 + 1;
      *pf = f17;
    }
    while (i5 <= taps);
  }
  i5 = taps;
  do
  {
    f17 = buf_c[i5 + 1];
    if (0 < i5)
    {
      pf = buf_c + i5;
      i7 = 0;
      pu = work + 2;
      do
      {
        f18 = *pf;
        i7 = i7 + 1;
        pf = pf - 1;
        f16 = GenAddF(f17, GenMulF(gt_fpu_cvt_s_w(gt_fpu_trunc_w(GenMulF(f17, gen_fdata_004b24e8))), gen_fdata_004b24ec));
        f17 = GenAddF(gt_fpu_cvt_s_w(gt_fpu_trunc_w(GenMulF(f17, gen_fdata_004b24e8))), f18);
        *pu = (u32) gt_fpu_trunc_w(f16);
        pu = pu + 1;
      }
      while (i7 != i5);
    }
    f17 = FUN_0036acc4(f17, adj);
    f16 = fn_str_hbinaryreader_003623b4(GenMulF(f17, gen_data_004b24f0));
    f17 = GenAddF(f17, GenMulF(f16, gen_data_004b24f4));
    u19 = (u32) gt_fpu_trunc_w(f17);
    f17 = GenSubF(f17, gt_fpu_cvt_s_w((s32) u19));
    if (adj < 1)
    {
      if (adj == 0)
      {
        i7 = ((s32) work[i5 + 1]) >> 8;
        goto label_shifted;
      }
      i7 = 0;
      if (gen_data_004b24f8 <= f17)
      {
        i7 = 2;
        goto label_adjust;
      }
    }
    else
    {
      u8v = work[i5 + 1];
      i12 = ((s32) u8v) >> ((8U - (u32) adj) & 0x1f);
      u8v = u8v - ((u32) i12 << ((8U - (u32) adj) & 0x1f));
      i7 = ((s32) u8v) >> ((7U - (u32) adj) & 0x1f);
      u19 = u19 + (u32) i12;
      work[i5 + 1] = u8v;
    }
  label_shifted:
    if (i7 < 1)
    {
      goto label_check_fraction;
    }
  label_adjust:
    u19 = u19 + 1;
    found = 0;
    if (0 < i5)
    {
      i12 = 0;
      pu = work + 2;
      do
      {
        while (i2 = (s32) *pu, !found)
        {
          if (i2 != 0)
          {
            found = 1;
            *pu = 0x100 - (u32) i2;
          }
          i12 = i12 + 1;
          pu = pu + 1;
          if (i12 == i5)
          {
            goto label_valued;
          }
        }
        i12 = i12 + 1;
        *pu = 0xff - (u32) i2;
        pu = pu + 1;
      }
      while (i12 != i5);
    }
  label_valued:
    if (0 < adj)
    {
      if (adj == 1)
      {
        work[i5 + 1] = work[i5 + 1] & 0x7f;
      }
      else
      {
        if (adj == 2)
        {
          work[i5 + 1] = work[i5 + 1] & 0x3f;
        }
      }
    }
    if ((i7 != 2) || ((f17 = GenSubF(gen_fdata_004b24fc, f17)), !found))
    {
      goto label_check_fraction;
    }
    f16 = FUN_0036acc4(gen_fdata_004b24fc, adj);
    f17 = GenSubF(f17, f16);
    if (f17 != 0.0f)
    {
      goto label_scale_step;
    }
    goto label_after_fraction;
  label_check_fraction:
    if (f17 != 0.0f)
    {
    label_scale_step:
      f17 = FUN_0036acc4(f17, -adj);
      if (f17 < gen_data_004b2500)
      {
        work[i5 + 2] = (u32) gt_fpu_trunc_w(f17);
        idx = i5;
      }
      else
      {
        work[i5 + 2] = (u32) gt_fpu_trunc_w(GenAddF(f17, GenMulF(gt_fpu_cvt_s_w(gt_fpu_trunc_w(GenMulF(f17, gen_fdata_004b24e8))), gen_fdata_004b24ec)));
        work[i5 + 3] = (u32) gt_fpu_trunc_w(gt_fpu_cvt_s_w(gt_fpu_trunc_w(GenMulF(f17, gen_fdata_004b24e8))));
        idx = i5 + 1;
        adj = p3;
      }
      goto label_convert;
    }
  label_after_fraction:
    idx = i5 - 1;
    if (taps <= idx)
    {
      pu = work + i5 + 1;
      u8v = 0;
      i12 = idx;
      do
      {
        i12 = i12 - 1;
        u8v = u8v | *pu;
        pu = pu - 1;
      }
      while (taps <= i12);
      if (u8v != 0)
      {
        adj = p3 + (-0x10);
        if (work[i5 + 1] == 0)
        {
          pu = work + i5;
          do
          {
            u8v = *pu;
            idx = idx - 1;
            adj = adj + (-8);
            pu = pu - 1;
          }
          while (u8v == 0);
        }
      label_convert:
        f17 = FUN_0036acc4(gen_fdata_004b24fc, adj);
        if ((-1) < idx)
        {
          pf = buf_c + idx + 1;
          pu = work + idx + 2;
          adj = 0;
          do
          {
            u8v = *pu;
            adj = adj + 1;
            pu = pu - 1;
            f16 = GenMulF(f17, gt_fpu_cvt_s_w((s32) u8v));
            f17 = GenMulF(f17, gen_fdata_004b24e8);
            *pf = f16;
            pf = pf - 1;
          }
          while (adj != (idx + 1));
          i5 = 0;
          do
          {
            f17 = 0.0f;
            if ((-1 < taps) && (-1 < i5))
            {
              pf2 = buf_c + (idx - i5) + 1;
              pf4 = gen_arrfloat_00492620;
              i12 = 0;
              f16 = gen_arrfloat_00492620[0];
              while (1)
              {
                f18 = *pf2;
                i12 = i12 + 1;
                pf4 = pf4 + 1;
                pf2 = pf2 + 1;
                f17 = GenAddF(f17, GenMulF(f16, f18));
                if (taps < i12)
                {
                  break;
                }
                if (i5 < i12)
                {
                  buf_b[i5] = f17;
                  goto label_joined;
                }
                f16 = *pf4;
              }
            }
            buf_b[i5] = f17;
          label_joined:
            i5 = i5 + 1;
          }
          while (i5 != adj);
        }
        if (mode < 3)
        {
          if (mode < 1)
          {
            if (mode == 0)
            {
              f17 = 0.0f;
              if ((-1) < idx)
              {
                pf = buf_b + idx;
                adj = 0;
                do
                {
                  f16 = *pf;
                  adj = adj + 1;
                  pf = pf - 1;
                  f17 = GenAddF(f17, f16);
                }
                while ((idx + 1) != adj);
              }
              if (i7 != 0)
              {
                f17 = GenNegF(f17);
              }
              *out = f17;
            }
          }
          else
          {
            f17 = 0.0f;
            if ((-1) < idx)
            {
              pf = buf_b + idx;
              adj = 0;
              do
              {
                f16 = *pf;
                adj = adj + 1;
                pf = pf - 1;
                f17 = GenAddF(f17, f16);
              }
              while ((idx + 1) != adj);
            }
            f16 = f17;
            if (i7 != 0)
            {
              f16 = GenNegF(f17);
            }
            buf_b[0] = GenSubF(buf_b[0], f17);
            *out = f16;
            if (0 < idx)
            {
              adj = 1;
              pf = buf_b;
              do
              {
                pf = pf + 1;
                adj = adj + 1;
                buf_b[0] = GenAddF(buf_b[0], *pf);
              }
              while (adj <= idx);
            }
            if (i7 != 0)
            {
              buf_b[0] = GenNegF(buf_b[0]);
            }
            out[1] = buf_b[0];
          }
        }
        else
        {
          if (mode == 3)
          {
            if (0 < idx)
            {
              pf = buf_b + idx + (-1);
              adj = 0;
              do
              {
                f17 = pf[1];
                adj = adj + 1;
                f16 = GenAddF(*pf, f17);
                pf[1] = GenAddF(f17, GenSubF(*pf, f16));
                *pf = f16;
                pf = pf - 1;
              }
              while (adj != idx);
            }
            f17 = 0.0f;
            if (1 < idx)
            {
              taps = idx + (-1);
              pf = buf_b + idx;
              pf2 = buf_b + taps;
              i5 = ((u8 *) pf) - ((u8 *) pf2);
              adj = 0;
              do
              {
                pf4 = (float *) (((u8 *) pf2) + i5);
                f17 = *pf4;
                adj = adj + 1;
                f16 = GenAddF(*pf2, f17);
                *pf4 = GenAddF(f17, GenSubF(*pf2, f16));
                *pf2 = f16;
                pf2 = pf2 - 1;
              }
              while (taps != adj);
              f17 = 0.0f;
              adj = 0;
              do
              {
                f16 = *pf;
                adj = adj + 1;
                pf = pf - 1;
                f17 = GenAddF(f17, f16);
              }
              while (taps != adj);
            }
            if (i7 == 0)
            {
              out[2] = f17;
              *out = buf_b[0];
              out[1] = buf_b[1];
            }
            else
            {
              out[2] = GenNegF(f17);
              *out = GenNegF(buf_b[0]);
              out[1] = GenNegF(buf_b[1]);
            }
          }
        }
        return u19 & 7;
      }
    }
    i7 = 1;
    if (work[taps + 1] == 0)
    {
      pu = work + taps;
      do
      {
        u19 = *pu;
        i7 = i7 + 1;
        pu = pu - 1;
      }
      while (u19 == 0);
    }
    idx = i5 + 1;
    i7 = i5 + i7;
    if (i7 < idx)
    {
      i5 = i7;
    }
    else
    {
      i12 = p4 + idx;
      pf = buf_c + i5 + 2;
      pf2 = buf_a + i12;
      k = block + idx;
      do
      {
        f17 = 0.0f;
        *pf2 = (float) weights[k];
        if ((-1) < p4)
        {
          pf3 = buf_a + i12;
          i5 = 0;
          pf4 = object;
          do
          {
            f18 = *pf4;
            f16 = *pf3;
            i5 = i5 + 1;
            pf4 = pf4 + 1;
            pf3 = pf3 - 1;
            f17 = GenAddF(f17, GenMulF(f18, f16));
          }
          while (i5 <= p4);
        }
        idx = idx + 1;
        *pf = f17;
        k = k + 1;
        pf2 = pf2 + 1;
        pf = pf + 1;
        i12 = i12 + 1;
      }
      while (idx <= i7);
      i5 = i7;
    }
  }
  while (1);
}
