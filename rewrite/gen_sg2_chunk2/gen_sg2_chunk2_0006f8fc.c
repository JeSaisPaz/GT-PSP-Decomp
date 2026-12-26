/* GT PSP EBOOT 0x0006f8fc - leaf helper */
#include "gen_sg2_chunk2.h"
#include "../include/gt_div.h"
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

void gen_sg2_chunk2_0006f8fc(GenObj_sg2_chunk2_arg0_8d3e43 *value)
{
  GenFrame_0006f8fc frame;
  void *handle;
  GenObj_sg2_chunk2_0006f8fc_tmp2 *entry;
  s32 *handle2;
  GenObj_sg2_chunk2_0006f8fc_tmp3 *entry2;
  GenObj_sg2_chunk2_0006f8fc_tmp4 *entry3;
  s32 offset;
  s32 offset2;
  GenObj_sg2_chunk2_0006f8fc_tmp4 *entry4;
  u8 *handle3;
  s32 dim_w;
  s32 dim_h;
  u8 *buf_base;
  u32 idx_i;
  if (value->f_8 == 0)
  {
    entry2 = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk2_0006f8fc_tmp3, value->f_14)) + ((((u32) GT_LOAD_P(GenObj_sg2_chunk2_0006f8fc_tmp3, value->f_14)->f_25) * 8U)) + 0x14U)));
    if (entry2 == 0)
    {
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006f8fc_tmp4, value->f_c);
    }
    else
    {
      if (GT_LOAD_P(GenObj_sg2_chunk2_0006f8fc_tmp3, entry2->f_8) != 0)
      {
        gen_callee_p_002f3cb8(GT_LOAD_P(GenObj_sg2_chunk2_0006f8fc_tmp3, entry2->f_8));
        return;
      }
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk2_0006f8fc_tmp4, value->f_c);
    }
    entry2 = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) entry2) + (((u32) entry2->f_25) * 8U) + 0x14U)));
    if ((entry2 == 0) || (entry2->f_2c == '\0'))
    {
      dim_w = 0;
    }
    else
    {
      dim_w = GT_LOAD_P(GenObj_sg2_chunk2_0006f8fc_tmp3, entry2->f_8)->f_10_s32;
    }
    entry3 = GT_LOAD_P(GenObj_sg2_chunk2_0006f8fc_tmp4, value->f_c);
    entry = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) entry3) + (((u32) entry3->f_25) * 8U) + 0x14U)));
    if ((entry == 0) || (entry->f_2c == '\0'))
    {
      dim_h = 0;
    }
    else
    {
      dim_h = GT_LOAD_P(GenObj_sg2_chunk2_0006f8fc_tmp2, entry->f_8)->f_c_s32;
    }
    buf_base = GT_LOAD_P(u8, value->f_4_ptr);
    if (((buf_base == 0) && (((entry4 = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) entry3) + (((u32) entry3->f_25) * 8U) + 0x14U))), (entry4 == 0) || (entry4->f_2c == '\0'))) || ((buf_base = GT_LOAD_P(u8, entry4->f_10_ptr), buf_base == 0)))) || ((dim_w < 1) || (dim_h < 1)))
    {
      idx_i = 0;
      do
      {
        gen_callee_u_002f3c8c(idx_i, 0, 0, 0, 8);
        idx_i = idx_i + 1U;
      }
      while (idx_i != 4U);
    }
    else
    {
      offset = 0;
      idx_i = 0;
      while (1)
      {
        ((u32 *) frame.f_30)[1] = 4;
        handle2 = (s32 *) (void *) (((u8 *) frame.f_30) + 4);
        if (gt_sdiv(dim_h, dim_w) < 4)
        {
          handle2 = (void *) frame.f_30;
        }
        ((u32 *) frame.f_30)[0] = (u32) gt_sdiv(dim_h, dim_w);
        if ((*handle2) <= ((s32) idx_i))
          break;
        offset2 = dim_w * offset;
        offset = offset + dim_w;
        gen_callee_u_002f3c8c(idx_i, buf_base + (offset2 / 2), dim_w, dim_w, 8);
        idx_i = idx_i + 1U;
      }

    }
  }
  else
  {
    gen_callee_b7bce6_002f3cb8((u32) value->f_8);
  }
  return;
}
