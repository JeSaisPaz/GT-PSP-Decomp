/* GT PSP EBOOT 0x000bba4c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000bba4c_op(GenObj_tailfin_arg0_b00ad3 *ctx, u32 arg_b_word)
{
  u8 arg_b = (u8) arg_b_word;
  s8 index;
  u16 slot;
  s16 status;
  u32 slot_b;
  GenObj_tailfin_000bba4c_tmp2 *item;
  GenObj_tailfin_000bba4c_tmp3 *item_b;
  GenObj_tailfin_000bba4c_tmp4 *item_c;
  float fvalue;
  float fvalue2;
  float fvalue3;
  s32 status_b;
  s32 iv;
  item_b = GT_LOAD_P(GenObj_tailfin_000bba4c_tmp3, ctx->f_24);
  if (0 < item_b->f_c)
  {
    item_b->f_c = item_b->f_c - 1;
  }
  index = item_b->f_10;
  status_b = -1;
  if (arg_b == '\0')
  {
    status_b = 1;
  }
  if ((((u8)( (index - 8U)))) < 2)
  {
    return;
  }
  if (index == '\x04')
  {
    return;
  }
  if (index == '\x03')
  {
    slot = item_b->f_48;
    if (((slot & 0x18) == 0) || ((slot & 6) == 0))
    {
      if ((slot & 0x30) == 0)
      {
        status = item_b->f_c;
      }
      else
      {
        if ((slot & 0xc) != 0)
        {
          item_c = GT_LOAD_P(GenObj_tailfin_000bba4c_tmp4, ctx->f_8);
          goto label_1;
        }
        status = item_b->f_c;
      }
      status_b = 0;
    }
    else
    {
      item_c = GT_LOAD_P(GenObj_tailfin_000bba4c_tmp4, ctx->f_8);
      label_1:
      if (item_c->f_6c4 < 8.333334f)
      {
        status = item_b->f_c + 1;
        item_b->f_c = status;
      }
      else
      {
        status = item_b->f_c;
        item_b->f_28 = GenMulF(item_b->f_28, 0.5f);
      }
      status_b = 0;
    }
  }
  else
  {
    status = item_b->f_c;
  }
  if (0x3b < item_b->f_6e)
  {
    status_b = 0;
  }
  if (item_b->f_96 < 6)
  {
    slot_b = 1 << (item_b->f_96 & 0x1f);
    if ((slot_b & 0x26) == 0)
    {
      if (((slot_b & 0x18) != 0) && ((((u8)( (index - 1U)))) < 2))
      {
        status_b = -1;
      }
    }
    else
    {
      status_b = 0;
    }
  }
  fvalue3 = item_b->f_44;
  if ((status < 1) && (arg_b == '\0'))
  {
    fvalue = item_b->f_20;
  }
  else
    if (0.9f < fvalue3)
  {
    fvalue = item_b->f_60;
    item = r2_fn_a_000ae9fc(ctx->f_0, ((s32)( item_b->f_51)));
    if ((item == 0) || ((fvalue2 = GenSubF(GT_LOAD_P(GenObj_tailfin_GenObjNest_000bba4c_1, item->f_c)->f_6b4, GT_LOAD_P(GenObj_tailfin_000bba4c_tmp4, ctx->f_8)->f_6b4), (-4.9f) <= fvalue2)))
    {
      if (0.3f < fvalue)
      {
        status = item_b->f_c;
        goto label_2;
      }
      fvalue = item_b->f_20;
    }
    else
    {
      fvalue2 = GenMulF(fvalue2, GenMulF(GT_LOAD_P(GenObj_tailfin_GenObjNest_000bba4c_3, ctx->f_4)->f_13ac, -2.0f));
      if (1.0f < fvalue2)
      {
        fvalue2 = 1.0f;
      }
      if (item_b->f_2c < fvalue2)
      {
        item_b->f_2c = fvalue2;
      }
      fvalue3 = 1.0f;
      fvalue = item_b->f_20;
    }
  }
  else
  {
    label_2:
    if (status == 0)
    {
      fvalue3 = GenSubF(fvalue3, 0.5f);
      if (fvalue3 < 0.0f)
      {
        fvalue3 = 0.0f;
      }
      fvalue = item_b->f_20;
    }
    else
    {
      fvalue = item_b->f_20;
    }

  }
  if (0.0f < fvalue)
  {
    fvalue3 = GenSubF(1.0f, fvalue3);
    status_b = 0;
  }
  else
  {
    if (0 < status_b)
    {
      iv = r2_fn_s_000c0a08(ctx);
      fvalue = 0.4f;
      if (iv != 0)
      {
        fvalue = GenMulF(GenMulF((float) (100 - iv), 0.01f), 0.4f);
      }
      if ((fvalue < fvalue3) && ((-1) < (iv = r2_fn_s_000b7a00(item_b->f_10_u8, ctx))))
      {
        r2_fn_000bb978(iv, 0, ctx);
        item_b->f_c_u16 = 0xb4;
        fvalue3 = 1.0f;
        goto label_3;
      }
    }
    fvalue3 = GenSubF(1.0f, fvalue3);
  }
  label_3:
  fvalue3 = GenMulF(item_b->f_28, fvalue3);

  item_b->f_28 = fvalue3;
  if (fvalue3 < 0.0f)
  {
    fvalue3 = 0.0f;
    item_b->f_28 = GenBitsF32(((u32)( 0)));
  }
  if (1.0f < fvalue3)
  {
    item_b->f_28 = GenBitsF32(((u32)( 0x3f800000)));
  }
  if ((((status_b == 0) || ((item_b->f_48 & 0x3f) != 0)) || (item_b->f_10 == '\x06')) || (((u8) item_b->f_52) != '\0'))
  {
    return;
  }
  r2_fn_000bb978(6, 0, ctx);
  return;
}
