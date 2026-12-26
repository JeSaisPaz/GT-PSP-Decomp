/* GT PSP EBOOT 0x00142EC0 - update wheel slip indicators, forces, steering and curves. */
#include "r3_relax.h"

u32 gen_r3_rows_00142ec0(R3CarHolder *self)
{
  R3CarSettingsOwner *owner = (R3CarSettingsOwner *) GT_LOAD_P(struct R3RaceGroup, self->group_00);
  R3CarSetupFlags *setup = &owner->settings_64;
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
  const R3CarPhysics *physics = car;
  float toe = gt_fpu_sub(physics->value_700, physics->value_70C);
  u32 grip_scaled = 0u;
  u32 use_side = 0u;
  u32 index;
  if ((r3_fn_0015aa38(setup) != 0u) || (r3_fn_0015aa44(setup) != 0u))
  {
    if ((car->byte_0C & 0x10u) == 0u)
    {
      if (r3_fn_0015aa38(setup) != 0u)
      {
        const float fine = r3b_bitsf(0x427F999Au);
        const float coarse = r3b_bitsf(0x41FF3333u);
        for (index = 0u; index < 4u; ++index)
        {
          R3WheelState *wheel = r3_fn_00151300(self, index);
          float slip = wheel->value_B4;
          float top = setup->values_08[4];
          if (top <= slip)
          {
            wheel->value_B4 = top;
            wheel->value_5C = gt_fpu_sub(1.0f, setup->values_08[5]);
            if (r3_fn_0015aa44(setup) == 0u)
              wheel->byte_B9 = 0x7Fu;
          }
          else
            if (setup->values_08[2] <= slip)
          {
            float from = setup->values_08[2];
            float t = gt_fpu_div(gt_fpu_sub(slip, from), gt_fpu_sub(top, from));
            wheel->value_5C = gt_fpu_sub(gt_fpu_sub(1.0f, setup->values_08[3]), r3b_mul(t, gt_fpu_sub(setup->values_08[5], setup->values_08[3])));
            if (r3_fn_0015aa44(setup) == 0u)
            {
              if (1.0f <= t)
                wheel->byte_B9 = 0x7Fu;
              else
                wheel->byte_B9 = (u8) (r3b_trunc(r3b_mul(t, fine)) + 0x40);
            }
          }
          else
            if (setup->values_08[0] <= slip)
          {
            float from = setup->values_08[0];
            float t = gt_fpu_div(gt_fpu_sub(slip, from), gt_fpu_sub(setup->values_08[2], from));
            wheel->value_5C = gt_fpu_sub(gt_fpu_sub(1.0f, setup->values_08[1]), r3b_mul(t, gt_fpu_sub(setup->values_08[3], setup->values_08[1])));
            if (r3_fn_0015aa44(setup) == 0u)
            {
              if (1.0f <= t)
                wheel->byte_B9 = 0x40u;
              else
                wheel->byte_B9 = (u8) (r3b_trunc(r3b_mul(t, coarse)) + 0x20);
            }
          }
          else
            if (0.0f <= slip)
          {
            float t = gt_fpu_div(slip, setup->values_08[0]);
            wheel->value_5C = gt_fpu_sub(1.0f, r3b_mul(t, setup->values_08[1]));
            if (r3_fn_0015aa44(setup) == 0u)
            {
              if (1.0f <= t)
                wheel->byte_B9 = 0x20u;
              else
                wheel->byte_B9 = (u8) r3b_trunc(r3b_mul(t, coarse));
            }
          }
          else
            if (slip < setup->value_00)
          {
            wheel->value_5C = 1.0f;
            if (r3_fn_0015aa44(setup) == 0u)
              wheel->byte_B9 = 0x80u;
          }
          else
          {
            if (r3_fn_0015aa44(setup) == 0u)
            {
              float t = gt_fpu_div(slip, setup->value_00);
              float factor = gt_fpu_sub(1.0f, r3b_mul(t, setup->value_04));
              wheel->value_5C = factor;
              if (1.0f <= t)
                wheel->byte_B9 = 0xC1u;
              else
                wheel->byte_B9 = (u8) (-r3b_trunc(r3b_mul(t, fine)));
            }
            else
            {
              wheel->value_5C = 1.0f;
              if (r3_fn_0015aa44(setup) == 0u)
                wheel->byte_B9 = 0x80u;
            }
          }
        }

      }
      if (r3_fn_0015aa44(setup) != 0u)
      {
        const float fine = r3b_bitsf(0x427F999Au);
        for (index = 0u; index < 4u; ++index)
        {
          R3WheelState *wheel = r3_fn_00151300(self, index);
          float slip = wheel->value_B0;
          float start = setup->values_58[0];
          float factor;
          s32 indicator;
          if (start < slip)
          {
            float t = gt_fpu_div(gt_fpu_sub(slip, start), gt_fpu_sub(setup->values_58[2], start));
            float scaled;
            if (1.0f < t)
            {
              scaled = fine;
              t = 1.0f;
            }
            else
            {
              scaled = r3b_mul(t, fine);
            }
            factor = gt_fpu_sub(gt_fpu_sub(1.0f, setup->values_58[1]), r3b_mul(t, gt_fpu_sub(setup->values_58[3], setup->values_58[1])));
            indicator = r3b_trunc(scaled) + 0x40;
          }
          else
            if (0.0f <= slip)
          {
            float t = gt_fpu_div(slip, start);
            factor = gt_fpu_sub(1.0f, r3b_mul(t, setup->values_58[1]));
            indicator = r3b_trunc(r3b_mul(t, fine));
          }
          else
          {
            factor = 1.0f;
            indicator = -128;
            if (setup->value_50 <= slip)
            {
              float t = gt_fpu_div(slip, setup->value_50);
              factor = gt_fpu_sub(1.0f, r3b_mul(t, setup->value_54));
              indicator = -r3b_trunc(r3b_mul(t, fine));
            }
          }
          wheel->byte_B9 = (u8) indicator;
          if (r3_fn_0015aa38(setup) == 0u)
            wheel->value_5C = factor;
          else
            wheel->value_5C = r3b_mul(factor, wheel->value_5C);
        }

      }
      for (index = 0u; index < 4u; ++index)
      {
        R3WheelState *wheel = r3_fn_00151300(self, index);
        R3TyreSlot *slot = r3_fn_0013e68c(spec, (s32) index, (s32) wheel->kind_E9);
        float least = slot->values_08[24];
        if (wheel->value_5C < least)
          wheel->value_5C = least;
      }

      grip_scaled = 1u;
    }
  }
  if (car->byte_09 == 1u)
    use_side = gen_callee_0015ab5c(self);
  for (index = 0u; index < 4u; ++index)
  {
    u32 axle = index >> 1;
    R3WheelState *wheel = r3_fn_00151300(self, index);
    R3WheelVectorData *contact = r3_fn_001514a8(self, index);
    R3TyreSlot *slot;
    R3TyreSlotBytes *slot_bytes;
    const R3CurveHeader *curve;
    const R3CurveHeader *steer_curve;
    R3WheelConfig *geometry;
    u8 slot_index = spec->tyre_index[axle][wheel->kind_E9];
    float force = wheel->value_54;
    float shaped = leaf_00142c58_ratio_328(force, spec, (s32) index);
    float camber;
    float shift;
    float curve_out;
    u32 odd = index & 1u;
    float steer;
    contact->byte_20 = (u8) (slot_index % 3u);
    slot = &spec->slots_4A8[slot_index];
    slot_bytes = (R3TyreSlotBytes *) slot;
    contact->flag_21 = (u8) ((slot_bytes->byte_251 << 1) | slot_bytes->byte_250);
    curve = (const R3CurveHeader *) ((const void *) (((const u8 *) slot) + 0x224));
    force = r3b_mul(force, leaf_001427ac_curve_interp(curve, shaped));
    geometry = r3_fn_00138780(self, index);
    if ((geometry->flags_2F & 0x40u) != 0u)
      force = r3b_mul(force, owner->value_228);
    if (grip_scaled != 0u)
      force = r3b_mul(force, wheel->value_5C);
    if (use_side != 0u)
      force = r3b_mul(force, wheel->value_A8);
    force = r3b_mul(force, spec->values_1350[axle]);
    steer = (odd != 0u) ? (toe) : (r3b_neg(toe));
    steer = r3b_add(steer, wheel->value_1C);
    if (index < 2u)
    {
      float turn = r3b_mul(wheel->value_10, spec->value_1394);
      if (odd == 0u)
        steer = r3b_add(steer, turn);
      else
        steer = gt_fpu_sub(steer, turn);
    }
    camber = r3b_mul(steer, spec->values_4A0[axle]);
    if (1.0f < camber)
      camber = 1.0f;
    else
      if (camber < (-1.0f))
      camber = -1.0f;
    shift = r3b_mul(camber, r3b_mul(spec->pair_ratio_328[axle], 0.5f));
    if (odd == 0u)
      contact->value_14 = gt_fpu_sub(contact->value_14, shift);
    else
      contact->value_14 = r3b_add(shift, contact->value_14);
    steer_curve = (const R3CurveHeader *) ((const void *) ((axle == 0u) ? (spec->rows_36C[1].curve_448) : (spec->curve_454)));
    curve_out = leaf_001427ac_curve_interp(steer_curve, steer);
    wheel->value_58 = r3b_mul(curve_out, r3b_mul(force, slot->values_08[wheel->kind_E9]));
  }

  return 4u;
}

