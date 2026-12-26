/* GT PSP EBOOT 0x00137B3C - update each wheel's slip, lateral and heat accumulators. */
#include "r3_rows.h"

void leaf_00137b3c_update_wheel_heat(R3CarHolder *self)
{
  R3CarSpec *setup = GT_LOAD_P(R3CarSpec, self->spec);
  u32 index;
  for (index = 0u; index < 4u; ++index)
  {
    R3WheelState *wheel = r3_fn_00151300(self, index);
    R3TyreSlot *tyre;
    R3WheelVectorData *velocity;
    float ax;
    float az;
    float lateral;
    float along;
    float slip;
    float heat;
    u8 hold;
    if (r3_fn_00151380(self, index) != 0u)
    {
      wheel->byte_10C = 0u;
    }
    else
      if (wheel->value_54 == 0.0f)
    {
      hold = wheel->byte_10C;
      if (hold == 0u)
      {
        wheel->value_100 = 0.0f;
        wheel->value_104 = 0.0f;
        wheel->value_108 = 0.0f;
        continue;
      }
      wheel->byte_10C = (u8) (hold - 1u);
    }
    else
    {
      wheel->byte_10C = 12u;
    }
    if (wheel->byte_10C == 0u)
    {
      wheel->value_100 = 0.0f;
      wheel->value_104 = 0.0f;
      wheel->value_108 = 0.0f;
      continue;
    }
    tyre = r3_fn_0013e68c(setup, (s32) index, (s32) wheel->kind_E9);
    velocity = r3_fn_001514a8(self, index);
    ax = wheel->value_2C;
    az = wheel->value_30;
    lateral = gt_fpu_add(gt_fpu_mul(velocity->value_10, ax), gt_fpu_mul(velocity->value_0C, az));
    if (lateral < 0.0f)
      lateral = r3b_neg(lateral);
    wheel->value_104 = gt_fpu_mul(lateral, tyre->values_08[149]);
    along = gt_fpu_sub(gt_fpu_mul(velocity->value_10, az), gt_fpu_mul(velocity->value_0C, ax));
    slip = gt_fpu_sub(along, wheel->value_34);
    if (along < 0.0f)
      slip = r3b_neg(slip);
    wheel->value_100 = gt_fpu_mul(slip, tyre->values_08[(slip < 0.0f) ? (147) : (148)]);
    heat = gt_fpu_sub(wheel->value_40, tyre->value_264);
    wheel->value_108 = (0.0f < heat) ? (gt_fpu_mul(heat, tyre->values_08[150])) : (0.0f);
  }

}

