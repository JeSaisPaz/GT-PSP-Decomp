/* GT PSP EBOOT 0x0013A0FC - update the car's springs, dampers and body forces. */
#include "r3_relax.h"

void gen_r3_rows_0013a0fc(R3CarHolder *value)
{
  R3CarPhysics *physics = GT_LOAD_P(R3CarPhysics, value->car);
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, value->spec);
  float load[4] = {0.0f, 0.0f, 0.0f, 0.0f};
  float heave = 0.0f;
  float pitch_sum = 0.0f;
  const float dt = r3_fn_0015149c(value);
  int alternate = (physics->mode_03 == 2) || (physics->byte_0E != 0u);
  int per_wheel = ((alternate) ? (gen_u8_004da662) : (gen_u8_004da661)) == 2u;
  u32 index;
  for (index = 0u; ((s32) index) < 4; ++index)
  {
    R3WheelState *wheel = r3_fn_00151300(value, index);
    R3WheelVectorData *contact = r3_fn_001514a8(value, index);
    u32 pair = index >> 1;
    float change = r3b_mul(gt_fpu_sub(r3b_mul(contact->y_04, r3b_add(wheel->value_88, wheel->value_8C)), wheel->value_48), spec->values_318[pair]);
    float part;
    pitch_sum = r3b_add(pitch_sum, r3b_mul(change, spec->values_160[pair]));
    if (per_wheel)
      part = r3b_mul(r3b_neg(change), spec->values_168[pair]);
    else
      part = gt_fpu_div(change, spec->values_10[pair]);
    if (((s32) index) < 2)
    {
      heave = r3b_add(heave, part);
      load[index] = part;
    }
    else
    {
      heave = gt_fpu_sub(heave, part);
      load[index] = r3b_neg(part);
    }
  }

  if (gen_callee_0013a0f4(value) != 0)
    return;
  if (r3_fn_001517bc(value) == 0u)
  {
    float sum[2] = {0.0f, 0.0f};
    float pitch;
    float roll;
    const float quarter_turn = r3b_bitsf(0x3FC90FDBu);
    const float full_turn = r3b_bitsf(0x41490FDBu);
    for (index = 0u; ((s32) index) < 4; ++index)
    {
      R3WheelState *wheel = r3_fn_00151300(value, index);
      sum[index >> 1] = r3b_add(wheel->value_D8, sum[index >> 1]);
    }

    for (index = 0u; ((s32) index) < 4; ++index)
    {
      float damper = r3_fn_00151300(value, index)->value_E0;
      if (r3_fn_00151300(value, index)->value_54 == 0.0f)
        damper = 0.0f;
      sum[index >> 1] = r3b_add(damper, sum[index >> 1]);
    }

    pitch = r3b_add(physics->value_6F0, r3b_mul(dt, r3b_add(gt_fpu_sub(r3b_mul(sum[0], spec->values_150[0]), r3b_mul(sum[1], spec->values_150[1])), pitch_sum)));
    if (physics->mode_03 == 4)
      pitch = gen_callee_00155ac0(pitch, value);
    if (quarter_turn < pitch)
      pitch = quarter_turn;
    else
      if (pitch < gt_fpu_neg(quarter_turn))
      pitch = gt_fpu_neg(quarter_turn);
    physics->value_6F0 = pitch;
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    for (index = 0u; ((s32) index) < 4; ++index)
    {
      R3WheelState *wheel = r3_fn_00151300(value, index);
      u32 axle = index >> 1;
      float spring = wheel->value_D8;
      if ((index & 1u) == 0u)
        sum[axle] = r3b_add(spring, sum[axle]);
      else
        sum[axle] = gt_fpu_sub(sum[axle], spring);
      if (gen_u8_004da68d == 2)
      {
        float lift = r3b_add(r3b_add(gt_fpu_sub(wheel->value_C8, spec->rows_36C[axle].value_00), spec->values_318[axle]), spec->value_13F8);
        float product = r3b_mul(r3b_mul(r3b_mul(wheel->value_80, lift), wheel->value_D0), 0.5f);
        sum[axle] = gt_fpu_sub(sum[axle], product);
      }
    }

    for (index = 0u; ((s32) index) < 4; ++index)
    {
      u32 axle = index >> 1;
      float damper = r3_fn_00151300(value, index)->value_E0;
      if (r3_fn_00151300(value, index)->value_54 == 0.0f)
        damper = 0.0f;
      if ((index & 1u) == 0u)
        sum[axle] = r3b_add(damper, sum[axle]);
      else
        sum[axle] = gt_fpu_sub(sum[axle], damper);
    }

    roll = r3b_add(physics->value_6F4, r3b_mul(dt, r3b_add(r3b_mul(sum[0], spec->values_150[2]), r3b_mul(sum[1], spec->values_150[3]))));
    (void) r3_fn_0015149c(value);
    if (full_turn < roll)
      roll = full_turn;
    else
      if (roll < gt_fpu_neg(full_turn))
      roll = gt_fpu_neg(full_turn);
    if (physics->mode_03 == 4)
      roll = gen_callee_00155b0c(roll, value);
    physics->value_6F4 = roll;
  }
  gen_callee_00142598(value);
  physics->value_6FC = r3b_add(physics->value_6FC, r3b_mul(dt, physics->value_6E4));
  physics->value_700 = r3b_add(physics->value_700, r3b_mul(dt, physics->value_6E8));
  if (gen_callee_00148cb8() == 0)
  {
    const float tilt = r3b_bitsf(0x3F1C61AAu);
    for (index = 0u; ((s32) index) < 2; ++index)
    {
      float *angle = (&physics->value_6FC) + index;
      float *rate = (&physics->value_6E4) + index;
      if (tilt < (*angle))
      {
        *angle = tilt;
        *rate = 0.0f;
      }
      else
        if ((*angle) < gt_fpu_neg(tilt))
      {
        *angle = gt_fpu_neg(tilt);
        *rate = 0.0f;
      }
    }

  }
  r3_fn_001383e4(&physics->value_1C, &physics->value_28, &physics->values_34[0], &physics->value_6FC, &physics->value_700, &physics->value_704);
  {
    u8 push_mode = gen_u8_004da668;
    if (gen_u8_004da68e != 0u)
    {
      for (index = 0u; ((s32) index) < 4; ++index)
      {
        R3WheelState *wheel = r3_fn_00151300(value, index);
        u32 axle = index >> 1;
        float lift = r3b_add(r3b_add(gt_fpu_sub(wheel->value_C8, spec->rows_36C[axle].value_00), spec->values_318[axle]), spec->value_13F8);
        float part;
        lift = gt_fpu_div(lift, spec->values_20[2u + axle]);
        part = r3b_mul(r3b_mul(r3b_mul(lift, wheel->value_80), wheel->value_D0), 0.5f);
        if ((index & 1u) == 0u)
        {
          heave = r3b_add(heave, part);
          load[index] = r3b_add(part, load[index]);
        }
        else
        {
          heave = gt_fpu_sub(heave, part);
          load[index] = gt_fpu_sub(load[index], part);
        }
      }

    }
    if (push_mode == 0u)
    {
      float total = 0.0f;
      float accel;
      const float gravity = -9.8f;
      for (index = 0u; ((s32) index) < 4; ++index)
      {
        R3WheelState *wheel = r3_fn_00151300(value, index);
        total = r3b_add(total, wheel->value_D8);
      }

      for (index = 0u; ((s32) index) < 4; ++index)
      {
        float damper = r3_fn_00151300(value, index)->value_E0;
        if (r3_fn_00151300(value, index)->value_54 == 0.0f)
          damper = 0.0f;
        total = r3b_add(total, damper);
      }

      accel = gt_fpu_div(r3b_add(heave, total), physics->threshold_5DC);
      physics->value_6BC = r3b_add(accel, r3b_mul(physics->values_34[2], gravity));
      {
        float step = r3b_mul(dt, accel);
        physics->value_6CC = r3b_add(physics->value_6CC, r3b_mul(step, physics->values_34[0]));
        physics->value_6D0 = r3b_add(physics->value_6D0, r3b_mul(step, physics->values_34[1]));
        physics->value_6D4 = r3b_add(physics->value_6D4, r3b_mul(step, physics->values_34[2]));
      }
      physics->value_6D4 = r3b_add(physics->value_6D4, r3b_mul(dt, gravity));
      return;
    }
    else
    {
      float force[3] = {0.0f, 0.0f, 0.0f};
      float lift;
      float vertical = 0.0f;
      for (index = 0u; ((s32) index) < 4; ++index)
      {
        float own[3];
        const float *axis;
        R3WheelState *wheel;
        float along = 0.0f;
        float excess;
        float push;
        u32 k;
        if (push_mode == 2u)
        {
          R3WheelConfig *geometry = r3_fn_00138780(value, index);
          own[0] = geometry->value_18;
          own[1] = r3b_neg(geometry->value_20);
          own[2] = geometry->value_1C;
          axis = own;
        }
        else
        {
          for (k = 0u; ((s32) k) < 3; ++k)
            own[k] = physics->values_64[k];

          axis = own;
        }
        for (k = 0u; ((s32) k) < 3; ++k)
          along = r3b_add(along, r3b_mul(axis[k], physics->values_34[k]));

        wheel = r3_fn_00151300(value, index);
        excess = gt_fpu_sub(wheel->value_54, spec->rows_36C[index >> 1].value_38);
        if (excess < 0.0f)
          excess = 0.0f;
        push = r3b_mul(excess, along);
        for (k = 0u; ((s32) k) < 3; ++k)
          force[k] = r3b_add(force[k], r3b_mul(push, axis[k]));

      }

      lift = gt_fpu_sub(heave, r3b_add(physics->value_688, physics->field_68C));
      if (spec->kind_140F == 7)
      {
        float gap = gt_fpu_sub(gt_fpu_sub(physics->value_18, physics->value_48), r3b_add(spec->value_5C, 0.1f));
        float ride = spec->value_141C;
        if (gap <= 0.0f)
          lift = gt_fpu_sub(lift, ride);
        else
          if (gap <= 0.1f)
          lift = gt_fpu_sub(lift, r3b_mul(ride, r3b_add(r3b_mul(gap, -10.0f), 1.0f)));
      }
      for (index = 0u; ((s32) index) < 3; ++index)
        force[index] = r3b_add(force[index], r3b_mul(lift, physics->values_34[index]));

      for (index = 0u; ((s32) index) < 3; ++index)
        force[index] = gt_fpu_div(force[index], physics->threshold_5DC);

      force[2] = gt_fpu_sub(force[2], 9.8f);
      physics->value_6CC = r3b_add(physics->value_6CC, r3b_mul(dt, force[0]));
      physics->value_6D0 = r3b_add(physics->value_6D0, r3b_mul(dt, force[1]));
      physics->value_6D4 = r3b_add(physics->value_6D4, r3b_mul(dt, force[2]));
      vertical = r3b_add(vertical, r3b_mul(force[0], physics->values_34[0]));
      vertical = r3b_add(vertical, r3b_mul(force[1], physics->values_34[1]));
      vertical = r3b_add(vertical, r3b_mul(force[2], physics->values_34[2]));
      physics->value_6BC = vertical;
      if (physics->mode_03 == 4)
        physics->value_6D4 = gen_callee_001559f0(physics->value_6D4, value);
      if (!per_wheel)
        return;
      for (index = 0u; ((s32) index) < 4; ++index)
      {
        R3WheelState *wheel = r3_fn_00151300(value, index);
        float val = r3b_add(wheel->value_54, load[index]);
        wheel->value_54 = val;
        if (val < 0.0f)
        {
          val = 0.0f;
          wheel->value_54 = val;
        }
        if (val < r3b_bitsf(0x3C20902Fu))
          wheel->value_54 = 0.0f;
      }

    }
  }
}

