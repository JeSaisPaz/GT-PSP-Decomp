/* GT PSP EBOOT 0x000bfd5c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000bfd5c_op(R2TailObjC *self, R2TailObjC *other, s32 value, u32 value_b_word, R2TailObjH *third)
{
  u8 value_b = (u8) value_b_word;
  u8 flag;
  float amount;
  float amount_b;
  float amount_c;
  float amount_d;
  float amount_e;
  float amount_f;
  amount_d = r2_bits_f32((u32) other->u32_2c) - r2_bits_f32((u32) self->u32_2c);
  amount_b = gt_fpu_sub(other->float_28, self->float_28);
  amount_e = r2_bits_f32((u32) other->u32_30) - r2_bits_f32((u32) self->u32_30);
  amount_f = gt_fpu_add(gt_fpu_add(gt_fpu_mul(amount_b, self->float_34), gt_fpu_mul(amount_d, self->float_38)), gt_fpu_mul(amount_e, self->float_3c));
  amount_b = gt_fpu_add(gt_fpu_add(gt_fpu_mul(amount_b, self->float_40), gt_fpu_mul(amount_d, self->float_44)), gt_fpu_mul(amount_e, self->float_48));
  if (0.0f < amount_f)
  {
    amount_d = gt_fpu_sub(amount_f, gt_fpu_add(self->float_4c, other->float_58));
  }
  else
  {
    amount_d = gt_fpu_sub(gt_fpu_neg(amount_f), gt_fpu_add(self->float_58, other->float_4c));
  }
  if (0.0f < amount_b)
  {
    amount_e = gt_fpu_sub(amount_b, gt_fpu_add(self->float_54, other->float_60));
  }
  else
  {
    amount_e = gt_fpu_sub(gt_fpu_neg(amount_b), gt_fpu_add(self->float_60, other->float_54));
  }
  amount = gt_fpu_add(gt_fpu_add(gt_fpu_mul(self->float_40, gt_fpu_sub(other->float_64, self->float_64)), gt_fpu_mul(self->float_44, gt_fpu_sub(other->float_68, self->float_68))), gt_fpu_mul(self->float_48, gt_fpu_sub(other->float_6c, self->float_6c)));
  amount_c = amount_e;
  if ((-0.1f) < amount_d)
  {
    if (0.0f < amount_b)
    {
      if (amount < 0.0f)
      {
        amount_c = gt_fpu_add(amount_e, amount);
      }
    }
    else
      if (0.0f < amount)
    {
      amount_c = gt_fpu_add(amount_e, gt_fpu_mul(amount, -0.1f));
    }
  }
  if ((0.3f <= amount_c) || (amount_d <= (-0.1f)))
  {
    if ((0.0f <= amount_b) && (amount_d <= 0.2f))
    {
      if (amount_e < third->float_60)
      {
        third->float_60 = amount_e;
      }
      if (((0.5f <= amount_e) || (0.5f <= amount_f)) || ((amount_b = 1.0f, amount_f <= (-0.5f))))
      {
        if (0.0f < amount)
        {
          amount_b = 0.08f;
          if (0.5f <= amount_e)
          {
            amount_b = 0.02f;
            if (4.0f <= amount_e)
            {
              amount_b = 0.0f;
            }
            amount_d = third->float_44;
          }
          else
          {
            amount_d = third->float_44;
          }
          if (amount_d < amount_b)
          {
            if (value != (-1))
            {
              third->s8_51 = (s8) value;
            }
            third->float_44 = amount_b;
            return;
          }
          return;
        }
        if (amount_e < 0.05f)
        {
          amount_e = 0.05f;
        }
        amount_d = gt_fpu_div(amount_e, gt_fpu_neg(amount));
        if (5.0f < amount_d)
        {
          amount_b = 0.1f;
          if ((0.5f <= amount_e) && ((amount_b = 0.05f, 4.0f <= amount_e)))
          {
            amount_b = 0.0f;
          }
        }
        else
        {
          amount_b = 1.0f;
          if ((1.0f <= amount_d) && (gt_fpu_neg(amount) <= 5.555556f))
          {
            amount_b = 0.5f;
          }
        }
      }
      if ((value_b == '\0') && (third->float_44 < amount_b))
      {
        if (value != (-1))
        {
          third->s8_51 = (s8) value;
        }
        third->float_44 = amount_b;
      }
    }
  }
  else
    if (0.0f < amount_f)
  {
    if (amount_d < third->float_58)
    {
      third->float_58 = amount_d;
      flag = 0;
      if (amount_e < 0.0f)
      {
        flag = 0xfa;
        if (((u32) gt_fpu_trunc_w(gt_fpu_mul(amount_e, -100.0f))) < 0xfb)
        {
          flag = (s8) gt_fpu_trunc_w(gt_fpu_mul(amount_e, -100.0f));
        }
      }
      third->u8_4a = flag;
      return;
    }
  }
  else
    if (amount_d < third->float_5c)
  {
    third->float_5c = amount_d;
    flag = 0;
    if (amount_e < 0.0f)
    {
      flag = 0xfa;
      if (((u32) gt_fpu_trunc_w(gt_fpu_mul(amount_e, -100.0f))) < 0xfb)
      {
        flag = (s8) gt_fpu_trunc_w(gt_fpu_mul(amount_e, -100.0f));
      }
    }
    third->u8_4b = flag;
    return;
  }
  return;
}

