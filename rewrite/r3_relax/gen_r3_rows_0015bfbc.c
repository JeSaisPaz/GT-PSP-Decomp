/* GT PSP EBOOT 0x0015BFBC - apply assist grip/cut/lock factors to wheels. */
#include "r3_relax.h"

void gen_r3_rows_0015bfbc(R3CarHolder *object, R3DriverAids *aids, u32 value3)
{
  R3SetupTable *course = (R3SetupTable *) ((void *) GT_LOAD_P(struct R3RaceGroup, object->group_00));
  R3CarPhysics *constants = GT_LOAD_P(R3CarPhysics, object->car);
  R3CarSpec *state = GT_LOAD_P(R3CarSpec, object->spec);
  u32 active = value3 & 0xFFu;
  u32 index;
  if (r3_fn_00140588(object) == 0u)
  {
    for (index = 0u; index < 4u; ++index)
    {
      R3WheelState *wheel = r3_fn_00151300(object, index);
      float factor = wheel->value_84;
      float value = r3b_mul(factor, leaf_00140768_grip_scale(1.0f, object, index >> 1));
      wheel->value_84 = value;
      if (1.0f < value)
        wheel->value_84 = 1.0f;
    }

    return;
  }
  if (r3_fn_001517bc(object) != 0u)
    return;
  {
    float steer_axle[2] = {1.0f, 1.0f};
    float grip_axle[2] = {1.0f, 1.0f};
    float cut[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float lock[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float brake[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float grip[4];
    for (index = 0u; index < 4u; ++index)
    {
      R3WheelState *wheel = r3_fn_00151300(object, index);
      R3TyreSlot *tyre = r3_fn_0013e68c(state, (s32) index, (s32) wheel->kind_E9);
      grip[index] = tyre->values_08[88];
    }

    for (index = 0u; index < 4u; ++index)
    {
      R3WheelState *wheel = r3_fn_00151300(object, index);
      R3TyreSlot *tyre = r3_fn_0013e68c(state, (s32) index, (s32) wheel->kind_E9);
      R3TyreSlotBytes *tyre_bytes = (R3TyreSlotBytes *) tyre;
      if (tyre_bytes->byte_250 != 1u)
        continue;
      {
        float target = 0.0f;
        u32 source = 2u;
        if ((constants->mode_03 == 2) || (constants->byte_0E != 0u))
        {
          source = 1u;
          target = r3b_mul(leaf_00142b38_curve_interp_swap((const R3CurveHeaderSwap *) ((const void *) (((const u8 *) tyre) + 0x1ac)), wheel->value_6C), course->value_3B4);
        }
        if (!(target < grip[index]))
          continue;
        {
          float blend = course->values_3B8[index >> 1];
          blend = r3b_add(blend, leaf_001406c0_result_by_slot(object, blend));
          if (source != 2u)
          {
            grip[index] = r3b_add(r3b_mul(target, blend), r3b_mul(gt_fpu_sub(1.0f, blend), grip[index]));
            continue;
          }
          if (blend == 0.0f)
            continue;
          {
            R3WheelVectorData *contact = r3_fn_001514a8(object, index);
            float speed = r3b_add(r3b_mul(contact->value_10, wheel->value_2C), r3b_mul(contact->value_0C, wheel->value_30));
            float amount;
            float keep;
            if (speed < 0.0f)
              speed = r3b_neg(speed);
            amount = r3b_mul(speed, r3b_bitsf(0x3D9374BCu));
            if (1.0f < amount)
              amount = 1.0f;
            keep = gt_fpu_sub(1.0f, r3b_mul(amount, blend));
            if (1.0f < keep)
              keep = 1.0f;
            else
              if (keep < 0.0f)
              keep = 0.0f;
            grip[index] = r3b_mul(keep, grip[index]);
          }
        }
      }
    }

    if ((r3_fn_00149050(GT_LOAD_P(struct R3RaceGroup, object->group_00)) != 0u) && (gen_u8_004da639 != 0u))
    {
      float steering = constants->value_520;
      float full = course->value_3C8;
      float share;
      u32 axle;
      if (steering < 0.0f)
        steering = r3b_neg(steering);
      share = (full <= steering) ? (1.0f) : (gt_fpu_div(steering, full));
      for (axle = 0u; axle < 2u; ++axle)
        steer_axle[axle] = r3b_mul(gt_fpu_sub(1.0f, r3b_mul(share, course->values_3C0[axle])), steer_axle[axle]);

    }
    {
      u32 axle;
      for (axle = 0u; axle < 2u; ++axle)
      {
        float value = state->values_13BC[axle];
        if (gen_u8_004eeb28 == 0u)
          value = leaf_00140768_grip_scale(value, object, axle);
        grip_axle[axle] = r3b_mul(value, grip_axle[axle]);
      }

    }
    if (active != 0u)
    {
      u32 assisted = 1u;
      u32 armed = 1u;
      float drive_slip = constants->value_558;
      float brake_slip = constants->value_550;
      u32 lead = (0.0f < constants->value_6F8) ? (0u) : (1u);
      u32 other = 1u - lead;
      u32 engaged = 0u;
      if (!((constants->mode_03 == 2) || (constants->byte_0E != 0u)))
      {
        assisted = 0u;
        armed = (((s32) (u32) r3_fn_001405d8(object, 3)) > 0) && (((s32) r3_fn_001404f8(object, 3, (u32 *) 0, (u32 *) 0)) > 0);
      }
      if (constants->field_538 == 0.0f)
      {
        float out784;
        float out788;
        u32 out5c4;
        u32 out5c8;
        if (leaf_00157668_get_car_state(object, &out784, &out788, &out5c4, &out5c8) != 0u)
        {
          brake[lead] = r3b_add(brake[lead], out784);
          if (out5c4 != 0u)
            brake[lead + 2u] = r3b_add(out784, brake[lead + 2u]);
          brake[(s32) other] = r3b_add(brake[(s32) other], out788);
          if (out5c8 != 0u)
            brake[(s32) (other + 2u)] = r3b_add(out788, brake[(s32) (other + 2u)]);
        }
        if ((aids->byte_30 != 0u) && armed)
        {
          float push = r3b_mul(gt_fpu_sub(drive_slip, aids->value_04), aids->value_00);
          if (0.0f < push)
          {
            if (aids->byte_0C != 0u)
              brake[(s32) other] = r3b_add(push, brake[(s32) other]);
            engaged = 1u;
            if (aids->byte_0D != 0u)
              brake[(s32) (other + 2u)] = r3b_add(push, brake[(s32) (other + 2u)]);
          }
        }
        if ((((gen_u8_004da70c != 0u) || (constants->value_530 == 0.0f)) && (aids->byte_32 != 0u)) && armed)
        {
          float push = r3b_mul(gt_fpu_sub(brake_slip, aids->value_14), aids->value_10);
          if (0.0f < push)
          {
            if (gen_u8_004da70d != 0u)
              engaged |= 2u;
            if (aids->byte_1C != 0u)
              brake[lead] = r3b_add(push, brake[lead]);
            if (aids->byte_1D != 0u)
              brake[lead + 2u] = r3b_add(push, brake[lead + 2u]);
          }
        }
      }
      else
      {
        if ((aids->byte_31 != 0u) && armed)
        {
          float keep = gt_fpu_sub(1.0f, r3b_mul(gt_fpu_sub(drive_slip, 0.1f), aids->value_08));
          u32 apply = 1u;
          if (keep < 0.0f)
            keep = 0.0f;
          else
            if (!(keep < 1.0f))
            apply = 0u;
          if (apply)
          {
            if (aids->byte_0E != 0u)
            {
              cut[lead] = r3b_mul(keep, cut[lead]);
              lock[lead] = r3b_mul(keep, lock[lead]);
            }
            engaged = 1u;
            if (aids->byte_0F != 0u)
            {
              cut[lead + 2u] = r3b_mul(cut[lead + 2u], keep);
              lock[lead + 2u] = r3b_mul(lock[lead + 2u], keep);
            }
          }
        }
        if ((aids->byte_33 != 0u) && armed)
        {
          float keep = gt_fpu_sub(1.0f, r3b_mul(gt_fpu_sub(brake_slip, 0.1f), aids->value_18));
          u32 apply = 1u;
          if (keep < 0.0f)
            keep = 0.0f;
          else
            if (!(keep < 1.0f))
            apply = 0u;
          if (apply)
          {
            if ((gen_u8_004da70d != 0u) && (gen_u8_004ef650 == 0u))
              engaged |= 2u;
            if (aids->byte_1E != 0u)
            {
              float old_lock = lock[(s32) other];
              cut[(s32) other] = r3b_mul(cut[(s32) other], keep);
              lock[(s32) other] = r3b_mul(old_lock, keep);
            }
            if (aids->byte_1F != 0u)
            {
              float old_lock = lock[(s32) (other + 2u)];
              cut[(s32) (other + 2u)] = r3b_mul(cut[(s32) (other + 2u)], keep);
              lock[(s32) (other + 2u)] = r3b_mul(old_lock, keep);
            }
          }
        }
      }
      if ((((engaged & 2u) != 0u) && (gen_u8_004da68c != 0u)) && (!assisted))
      {
        float keep = gt_fpu_sub(1.0f, r3b_mul(brake_slip, gen_f32_004eef90));
        if (keep < 0.0f)
          keep = 0.0f;
        constants->throttle_534 = r3b_mul(keep, constants->throttle_534);
      }
      if (engaged != 0u)
      {
        constants->byte_730 = 2u;
      }
      else
        if ((gen_callee_0015bf70(aids) != 0) && armed)
      {
        constants->byte_730 = 1u;
      }
    }
    for (index = 0u; index < 4u; ++index)
    {
      R3WheelState *wheel = r3_fn_00151300(object, index);
      u32 axle = index >> 1;
      float factor = r3b_mul(steer_axle[axle], wheel->value_84);
      float value;
      wheel->value_84 = factor;
      grip[index] = r3b_mul(r3b_mul(grip_axle[axle], grip[index]), cut[index]);
      value = r3b_add(r3b_mul(lock[index], wheel->value_84), brake[index]);
      wheel->value_84 = value;
      if (1.0f < value)
        wheel->value_84 = 1.0f;
    }

    for (index = 0u; index < 4u; ++index)
    {
      R3WheelState *wheel = r3_fn_00151300(object, index);
      u32 axle = index >> 1;
      float curve = state->values_13B4[axle];
      float limit = r3b_mul(wheel->value_58, state->values_13C4[axle]);
      float factor = wheel->value_84;
      R3TyreSlot *tyre;
      float slip;
      float value;
      if (gen_u8_004eeb28 == 1u)
        limit = leaf_00140768_grip_scale(limit, object, axle);
      if (factor == 0.0f)
        continue;
      slip = wheel->value_3C;
      tyre = r3_fn_0013e68c(state, (s32) index, (s32) wheel->kind_E9);
      if (((R3TyreSlotBytes *) tyre)->byte_250 != 0u)
      {
        float slide = r3b_mul(wheel->value_40, state->value_1348);
        if (slip < 0.0f)
          slip = r3b_neg(slide);
        else
          slip = slide;
      }
      value = r3b_mul(limit, gt_fpu_sub(1.0f, r3b_mul(r3b_mul(curve, wheel->value_38), gt_fpu_sub(slip, grip[index]))));
      if (value < 0.0f)
        value = 0.0f;
      else
        if (1.0f < value)
        value = 1.0f;
      {
        float result = r3b_mul(value, factor);
        wheel->value_84 = (result == 0.0f) ? (r3b_bitsf(0x3A83126Fu)) : (result);
      }
    }

  }
}

