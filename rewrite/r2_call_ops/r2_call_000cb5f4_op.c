/* GT PSP EBOOT 0x000cb5f4 - call leaf operation */
#include "r2_call_ops.h"
#include "../include/gt_fpu.h"
void r2_call_000cb5f4_op(float value, float value_b_float, float value_c, R2CallObjF *self)
{
  u32 value_b = gt_fpu_bits(value_b_float);
  s32 value_d;
  float amount;
  s32 value_e;
  float amount_b;
  value_e = gt_fpu_trunc_w(gt_fpu_mul(value, 100.0f));
  value_d = (s32) self->u32_c0;
  self->s32_bc = value_e;
  if (value_d < 30000)
  {
    if (value_e < ((s32) ((u32) self->u8_48)))
    {
      if (value_e < ((s32) ((u32) self->u8_46)))
      {
        if (value_e < ((s32) ((u32) self->u8_44)))
        {
          self->u32_c0 = value_d + 10;
        }
        else
        {
          self->u32_c0 = value_d + ((u32) self->u8_45);
        }
      }
      else
      {
        self->u32_c0 = value_d + ((u32) self->u8_47);
      }
    }
    else
    {
      self->u32_c0 = value_d + ((u32) self->u8_49);
    }
  }
  amount_b = self->float_c4;
  amount = (float) r2_ext_003459b8(gt_fpu_from_bits(value_b));
  self->float_c4 = gt_fpu_add(amount_b, gt_fpu_mul(gt_fpu_mul(amount, value_c), 0.016683333f));
  return;
}

