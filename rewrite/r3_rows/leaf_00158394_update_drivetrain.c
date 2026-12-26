/* GT PSP EBOOT 0x00158394 - engine torque into the differentials for one step. */
#include "r3_rows.h"

static void r3_drive_flag_axle(R3CarHolder *car, u32 axle, u8 bit)
{
    u32 index;

    for (index = axle * 2u; index < axle * 2u + 2u; ++index) {
        R3WheelState *wheel = r3_fn_00151300(car, index);

        wheel->byte_53 = (u8)(wheel->byte_53 | bit);
    }
}

R3GearDyno *leaf_00158394_update_drivetrain(R3CarHolder *car)
{
  const float kLocked = gt_fpu_from_bits(0x47BF6800u);
  const float kNegLocked = gt_fpu_from_bits(0xC7BF6800u);
  const float kZero = gt_fpu_from_bits(0u);
  const float kHalf = gt_fpu_from_bits(0x3F000000u);
  const float kOne = gt_fpu_from_bits(0x3F800000u);
  const float kPointSevenFive = gt_fpu_from_bits(0x3F400000u);
  const float kPointTwo = gt_fpu_from_bits(0x3E4CCCCDu);
  const float kPointNineNine = gt_fpu_from_bits(0x3F7D70A4u);
  const float kRampLow = gt_fpu_from_bits(0x3D9374BCu);
  const float kRampBand = gt_fpu_from_bits(0x3E4CCCD0u);
  const float kRampScale = gt_fpu_from_bits(0x3E99999Au);
  const float kFour = gt_fpu_from_bits(0x40800000u);
  const float kThousand = gt_fpu_from_bits(0x447A0000u);
  const float kNegFifty = gt_fpu_from_bits(0xC2480000u);
  R3CarPhysics *settings = GT_LOAD_P(R3CarPhysics, car->car);
  R3CarSpec *state = GT_LOAD_P(R3CarSpec, car->spec);
  R3GearProfile *profile = &state->gear_profile;
  R3GearDyno *drive = (R3GearDyno *) ((void *) profile);
  R3WheelState *wheel;
  float dt;
  u32 layout;
  u32 driven;
  u32 other;
  u32 mode;
  u32 kind;
  u32 i;
  u32 axle;
  u32 gear_index;
  int coupled;
  int use_lock;
  int free_spin;
  int locked_state;
  int done;
  int locked;
  int one_way;
  int use_ramp;
  float torque;
  float reaction[2];
  float front;
  float rear;
  float total;
  float axle_torque;
  float lock;
  float viscous;
  float lock_torque;
  float input;
  float spin_gap;
  float ratio;
  float result;
  float share;
  float sense;
  float model;
  float preload;
  float spin;
  float yaw;
  float signed_torque;
  float yaw_lock;
  float sum;
  float limit;
  float slip;
  float coupling;
  float engage;
  float split;
  float threshold;
  float floor_value;
  float open;
  float steer;
  float scaled;
  float over;
  float ramp;
  float half_split;
  float delta;
  float mean;
  float shared;
  float split_spin;
  float couple;
  float d8;
  float dc;
  float drag;
  float position;
  float velocity;
  float sixtieth;
  float engage_slot;
  float inertia[2];
  R3GearDyno *ret;
  dt = r3_fn_0015149c(car);
  if (settings->coasting_5F9 != 0u)
  {
    driven = drive->driven_02;
    r3_drive_flag_axle(car, driven, 8u);
    if (drive->mode_03 == 2u)
      r3_drive_flag_axle(car, 1u - driven, 4u);
  }
  torque = 0.0f;
  if (r3_fn_0013ab40(profile) != 0u)
  {
    if (settings->coasting_5F9 != 0u)
      torque = r3_fn_0013b088(car);
  }
  else
    if (settings->coasting_5F9 != 0u)
  {
    float produced;
    if (leaf_00157bc4_is_byte11_one_or_two(profile) != 0u)
    {
      produced = r3_fn_00157d2c(car);
    }
    else
      if (drive->kind_00 == 7u)
    {
      float boost = batch_00143ad8_ratio_from_steer(car);
      float drive_a = r3_fn_001451a0(car, boost);
      float drive_b = r3_fn_00143f70(car);
      produced = gt_fpu_add(drive_a, drive_b);
    }
    else
      if (drive->kind_12 == 4u)
    {
      float throttle = settings->throttle_534;
      float clutch = r3_fn_001451a0(car, throttle);
      float power = batch_001439ec_power_factor(throttle, (s32) settings->half_58E);
      produced = gt_fpu_add(clutch, power);
    }
    else
    {
      produced = r3_fn_001451a0(car, settings->throttle_534);
    }
    torque = produced;
    if (settings->coasting_5F9 != 1u)
    {
      float load;
      if (settings->coasting_5F9 == 3u)
      {
        u32 box = drive->mode_11;
        if (box == 6u)
        {
          load = (settings->throttle_534 == 0.0f) ? (settings->value_57C) : (settings->value_580);
        }
        else
          if ((box == 8u) || (box == 9u))
        {
          load = (settings->throttle_534 == 0.0f) ? (settings->value_57C) : (0.0f);
        }
        else
        {
          load = 0.0f;
        }
      }
      else
      {
        load = gt_fpu_mul(settings->value_57C, gt_fpu_from_bits(0x3D4CCCCDu));
        if (0.0f < produced)
        {
          float gap = gt_fpu_sub(settings->value_5E4, settings->value_5E8);
          float boost = 0.0f;
          if (gap < 0.0f)
            gap = gt_fpu_neg(gap);
          over = gt_fpu_sub(gap, gt_fpu_from_bits(0x42517084u));
          if (!(over < 0.0f))
            boost = gt_fpu_div(over, gt_fpu_from_bits(0x44517084u));
          {
            float factor = gt_fpu_add(boost, kOne);
            if (gt_fpu_from_bits(0x3F900000u) <= factor)
              factor = gt_fpu_from_bits(0x3F900000u);
            load = gt_fpu_add(load, gt_fpu_mul(produced, factor));
          }
        }
      }
      if (settings->value_5E4 < settings->value_5E8)
        load = gt_fpu_neg(load);
      {
        float rpm = gt_fpu_add(settings->value_590, gt_fpu_mul(dt, gt_fpu_mul(gt_fpu_sub(produced, load), drive->value_E4)));
        settings->value_590 = rpm;
        {
          float idle = gt_fpu_mul(gt_fpu_cvt_s_w((s32) state->half_23E), gt_fpu_from_bits(0x3DD67750u));
          if (rpm < idle)
            settings->value_590 = idle;
        }
        torque = load;
      }
    }
  }
  if (drive->kind_00 != 7u)
  {
    float abs_torque = torque;
    if (abs_torque < 0.0f)
      abs_torque = gt_fpu_neg(abs_torque);
    settings->value_5F4 = abs_torque;
  }
  gear_index = settings->gear_5F8;
  if ((leaf_00157bb4_is_byte11_two(profile) != 0u) && (gear_index > 1u))
    gear_index = 1u;
  axle_torque = gt_fpu_mul(torque, drive->values_58[gear_index]);
  reaction[0] = 0.0f;
  reaction[1] = 0.0f;
  for (i = 0u; i < 4u; ++i)
  {
    axle = i >> 1;
    wheel = r3_fn_00151300(car, i);
    reaction[axle] = gt_fpu_add(reaction[axle], wheel->value_9C);
  }

  if (drive->flag_04 != 0u)
  {
    driven = drive->driven_02;
    other = 1u - driven;
    reaction[(s32) other] = gt_fpu_mul(reaction[(s32) other], gt_fpu_mul(drive->values_A8[(s32) other], drive->values_B0[driven]));
  }
  front = reaction[0];
  rear = reaction[1];
  total = gt_fpu_add(front, rear);
  layout = drive->kind_00;
  lock = 0.0f;
  viscous = 0.0f;
  coupled = 0;
  mode = 0u;
  use_lock = 0;
  lock_torque = 0.0f;
  switch (layout)
  {
    case 0u:

    case 7u:
      total = rear;
      break;

    case 1u:
      total = front;
      break;

    case 2u:
      mode = 1u;
      break;

    case 3u:
      mode = 2u;
      break;

    case 10u:
    {
      engage_slot = 0.0f;
      if (leaf_0015760c_get_float_77c(car, &engage_slot) != 0u)
      {
        engage = engage_slot;
      }
      else
      {
        float cut;
        float brake;
        float pedal;
        steer = settings->value_520;
        if (steer < 0.0f)
          steer = gt_fpu_neg(steer);
        cut = gt_fpu_mul(steer, gt_fpu_from_bits(0x40747645u));
        if (1.0f < cut)
          cut = kOne;
        brake = settings->value_530;
        pedal = settings->field_538;
        engage_slot = brake;
        if (brake < pedal)
          engage_slot = pedal;
        engage = gt_fpu_sub(engage_slot, cut);
        engage_slot = engage;
        if (engage < 0.0f)
        {
          engage = 0.0f;
          engage_slot = 0.0f;
        }
      }
      viscous = gt_fpu_mul(drive->weight_0C, engage);
      coupled = 1;
      if (settings->byte_5FA == 0u)
      {
        mode = 2u;
      }
      else
      {
        split = gt_fpu_sub(front, rear);
        if (split < 0.0f)
          split = gt_fpu_neg(split);
        if (viscous < split)
        {
          mode = 2u;
          settings->byte_5FA = 0u;
        }
        else
        {
          mode = 3u;
        }
      }
      break;
    }

    case 4u:

    case 5u:

    case 6u:

    case 8u:

    case 9u:

    case 11u:
    {
      use_lock = 1;
      ratio = drive->factor_08;
      result = kLocked;
      if (layout == 4u)
      {
        share = leaf_001408d4_steering_ratio(ratio, car);
        if (share == 1.0f)
        {
          result = kLocked;
        }
        else
          if (!(settings->value_53C <= kPointTwo))
        {
          result = 0.0f;
        }
        else
          if (axle_torque <= 0.0f)
        {
          result = kLocked;
        }
        else
          if (settings->half_5F8 != 0x100u)
        {
          result = gt_fpu_mul(axle_torque, share);
        }
      }
      else
        if (layout == 5u)
      {
        kind = drive->flag_01;
        model = (float) r3_rows_data_004da0c8[kind];
        if (r3_rows_data_004da0c8[kind] == 1u)
        {
          sense = settings->float_6C0;
        }
        else
          if (r3_rows_data_004da0c8[kind] == 0u)
        {
          sense = gt_fpu_mul(settings->value_6B8, kFour);
          sense = gt_fpu_div(sense, r3_fn_00146520(car));
        }
        else
          if (r3_rows_data_004da0c8[kind] == 2u)
        {
          sense = gt_fpu_mul(gt_fpu_mul(settings->value_6C4, settings->value_560), kFour);
          sense = gt_fpu_div(sense, r3_fn_00146520(car));
        }
        else
          if (r3_rows_data_004da0c8[kind] == 3u)
        {
          sense = gt_fpu_mul(gt_fpu_mul(settings->value_6C4, settings->value_560), kFour);
          sense = gt_fpu_div(sense, r3_fn_00146520(car));
          sense = gt_fpu_add(gt_fpu_mul(settings->float_6C0, r3_rows_data_004da0b0[kind]), gt_fpu_mul(sense, r3_rows_data_004da0a8[kind]));
        }
        else
        {
          sense = 0.0f;
        }
        one_way = (gt_fpu_mul(sense, settings->value_520) < 0.0f) && (r3_rows_data_004eef84[kind] != 0u);
        if (sense < 0.0f)
          sense = gt_fpu_neg(sense);
        threshold = (&r3_rows_data_004da0c0)[kind];
        preload = kOne;
        if ((!(sense <= threshold)) && (!one_way))
        {
          floor_value = r3_rows_data_004da0b8[kind];
          if (1.0f <= sense)
          {
            preload = floor_value;
          }
          else
          {
            preload = gt_fpu_sub(kOne, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(kOne, floor_value), gt_fpu_sub(sense, threshold)), gt_fpu_sub(kOne, threshold)));
          }
        }
        spin = gt_fpu_sub(settings->value_600, settings->value_5FC);
        if (spin < 0.0f)
          spin = gt_fpu_neg(spin);
        yaw = gt_fpu_mul(spin, drive->factor_08);
        signed_torque = (settings->gear_5F8 == 0u) ? (gt_fpu_neg(axle_torque)) : (axle_torque);
        yaw_lock = drive->weight_0C;
        locked = 0;
        done = 0;
        result = gt_fpu_mul(preload, yaw);
        if ((r3_rows_data_004da0cc[kind] != 0u) && (signed_torque < 0.0f))
        {
          result = kNegLocked;
          done = 1;
        }
        if ((!done) && (yaw_lock != 0.0f))
        {
          sum = gt_fpu_add(rear, gt_fpu_add(signed_torque, front));
          if ((settings->half_5F8 == 0x100u) || (settings->coasting_5F9 == 0u))
          {
            locked = 1;
          }
          else
            if (preload == 1.0f)
          {
            u8 clutch = settings->coasting_5F9;
            if ((clutch == 2u) || (kPointSevenFive < settings->field_538))
              locked = 1;
            else
              if (0.0f < signed_torque)
              locked = 0.0f < sum;
            else
              if (signed_torque < 0.0f)
              locked = sum < 0.0f;
          }
          if (locked)
          {
            result = kLocked;
            done = 1;
          }
        }
        if (!done)
        {
          if (1.0f <= result)
          {
            if (yaw_lock != 0.0f)
            {
              result = kLocked;
            }
            else
            {
              result = gt_fpu_mul(gt_fpu_mul(axle_torque, kOne), kHalf);
            }
          }
          else
            if ((result == kLocked) || (result == kNegLocked))
          {
          }
          else
          {
            result = gt_fpu_mul(gt_fpu_mul(axle_torque, result), kHalf);
          }
        }
      }
      else
        if (layout == 6u)
      {
        if (!(settings->value_53C <= kPointTwo))
        {
          result = gt_fpu_mul(gt_fpu_mul(kZero, axle_torque), kHalf);
        }
        else
          if (settings->half_5F8 == 0x100u)
        {
          result = kLocked;
        }
        else
        {
          steer = settings->value_520;
          if (steer < 0.0f)
            steer = gt_fpu_neg(steer);
          open = gt_fpu_sub(kOne, gt_fpu_mul(steer, ratio));
          if (open < 0.0f)
          {
            result = gt_fpu_mul(gt_fpu_mul(kZero, axle_torque), kHalf);
          }
          else
            if (!(open < kPointNineNine))
          {
            result = kLocked;
          }
          else
            if ((open == kLocked) || (open == kNegLocked))
          {
            result = open;
          }
          else
          {
            result = gt_fpu_mul(gt_fpu_mul(open, axle_torque), kHalf);
          }
        }
      }
      else
        if ((layout == 8u) || (layout == 9u))
      {
        result = gt_fpu_mul(axle_torque, ratio);
      }
      else
      {
        slip = gt_fpu_sub(settings->value_564, kRampLow);
        scaled = gt_fpu_mul(axle_torque, ratio);
        if (slip < 0.0f)
          slip = 0.0f;
        slip = gt_fpu_sub(slip, settings->throttle_534);
        ramp = 0.0f;
        use_ramp = 1;
        if (slip < 0.0f)
        {
          ramp = kOne;
        }
        else
          if (1.0f < slip)
        {
          float band_over = gt_fpu_sub(slip, kOne);
          use_ramp = 0;
          result = (kRampBand <= band_over) ? (0.0f) : (gt_fpu_mul(scaled, gt_fpu_div(gt_fpu_sub(kRampBand, band_over), kRampBand)));
        }
        else
        {
          ramp = gt_fpu_sub(kOne, slip);
        }
        if (use_ramp)
        {
          share = gt_fpu_div(ramp, kRampScale);
          if (1.0f <= share)
          {
            result = kLocked;
          }
          else
          {
            result = gt_fpu_mul(axle_torque, gt_fpu_add(gt_fpu_mul(ratio, gt_fpu_sub(kOne, share)), gt_fpu_mul(share, kHalf)));
          }
        }
      }
      lock_torque = result;
      break;
    }

    default:
      break;

  }

  if (use_lock)
  {
    driven = drive->driven_02;
    locked_state = settings->byte_5FA != 0u;
    free_spin = 0;
    if (locked_state)
    {
      if (lock_torque == kLocked)
      {
        mode = 3u;
        r3_drive_flag_axle(car, 1u - driven, 4u);
        free_spin = 1;
      }
      else
        if (lock_torque == kNegLocked)
      {
        settings->byte_5FA = 0u;
        locked_state = 0;
      }
      else
      {
        slip = gt_fpu_sub(gt_fpu_sub(reaction[(s32) (1u - driven)], reaction[driven]), axle_torque);
        if (slip < 0.0f)
          slip = gt_fpu_neg(slip);
        limit = (lock_torque < 0.0f) ? (gt_fpu_neg(lock_torque)) : (lock_torque);
        if (limit < slip)
        {
          settings->byte_5FA = 0u;
          locked_state = 0;
        }
        else
        {
          mode = 3u;
          r3_drive_flag_axle(car, 1u - driven, 4u);
          free_spin = 1;
        }
      }
    }
    if (!free_spin)
    {
      coupling = 0.0f;
      if (!(lock_torque == kNegLocked))
      {
        if (lock_torque == kLocked)
          coupling = drive->weight_0C;
        else
          coupling = (lock_torque < 0.0f) ? (gt_fpu_neg(lock_torque)) : (lock_torque);
      }
      if ((!(lock_torque == kNegLocked)) && (!(coupling == 0.0f)))
      {
        mode = 1u;
        r3_drive_flag_axle(car, 1u - drive->driven_02, 4u);
      }
      else
      {
        total = reaction[drive->driven_02];
        mode = 0u;
      }
      lock = coupling;
    }
    viscous = 0.0f;
    coupled = 0;
  }
  input = 0.0f;
  if ((r3_fn_0013ab40(profile) == 0u) && (settings->coasting_5F9 == 1u))
  {
    gear_index = settings->gear_5F8;
    if ((leaf_00157bb4_is_byte11_two(profile) != 0u) && (gear_index >= 2u))
      gear_index = 1u;
    input = gt_fpu_mul(drive->value_18, drive->values_58[gear_index]);
    if (settings->gear_5F8 == 0u)
      input = gt_fpu_neg(input);
    if (leaf_00157bc4_is_byte11_one_or_two(profile) != 0u)
      input = gt_fpu_mul(input, settings->value_5F0);
  }
  spin_gap = 0.0f;
  if (mode == 3u)
  {
    float spin_value = settings->value_5FC;
    float inertia_value2 = gt_fpu_add(input, gt_fpu_add(drive->values_D8[0], drive->values_D8[1]));
    float value = gt_fpu_add(gt_fpu_mul(dt, gt_fpu_div(gt_fpu_add(rear, gt_fpu_add(axle_torque, front)), inertia_value2)), spin_value);
    settings->value_5FC = value;
    if (leaf_001580c8_wheels_nonzero(car) != 0u)
    {
      value = settings->value_5FC;
      if ((gt_fpu_mul(spin_value, value) < 0.0f) || (spin_value == 0.0f))
      {
        value = 0.0f;
        settings->value_5FC = 0.0f;
      }
    }
    else
    {
      value = settings->value_5FC;
    }
    {
      float half_torque = gt_fpu_mul(axle_torque, kHalf);
      settings->value_600 = value;
      settings->values_604[1] = half_torque;
      settings->values_604[0] = half_torque;
    }
  }
  else
    if (mode == 2u)
  {
    float inertia_value2 = gt_fpu_add(input, gt_fpu_add(drive->values_D8[0], drive->values_D8[1]));
    mean = gt_fpu_mul(gt_fpu_add(settings->value_5FC, settings->value_600), kHalf);
    shared = gt_fpu_add(mean, gt_fpu_mul(dt, gt_fpu_div(gt_fpu_add(rear, gt_fpu_add(axle_torque, front)), inertia_value2)));
    split_spin = 0.0f;
    if (leaf_001580c8_wheels_nonzero(car) != 0u)
    {
      if ((gt_fpu_mul(mean, shared) < 0.0f) || (mean == 0.0f))
        shared = 0.0f;
    }
    split_spin = gt_fpu_sub(settings->value_5FC, settings->value_600);
    if (coupled)
      couple = (0.0f < split_spin) ? (viscous) : (gt_fpu_neg(viscous));
    else
      couple = gt_fpu_mul(split_spin, drive->factor_08);
    half_split = gt_fpu_mul(split_spin, kHalf);
    delta = gt_fpu_add(gt_fpu_mul(dt, gt_fpu_mul(gt_fpu_sub(gt_fpu_sub(front, rear), couple), drive->value_E0)), half_split);
    {
      float half_torque = gt_fpu_mul(axle_torque, kHalf);
      if (gt_fpu_mul(half_split, delta) < 0.0f)
      {
        delta = 0.0f;
        settings->byte_5FA = 1u;
      }
      settings->values_604[1] = half_torque;
      settings->value_5FC = gt_fpu_add(shared, delta);
      settings->value_600 = gt_fpu_sub(shared, delta);
      settings->values_604[0] = half_torque;
    }
  }
  else
  {
    d8 = drive->values_D8[0];
    dc = drive->values_D8[1];
    if (layout < 12u)
    {
      switch (layout)
      {
        case 1u:
          inertia[1] = 0.0f;
          inertia[0] = gt_fpu_add(input, d8);
          settings->values_604[0] = axle_torque;
          settings->values_604[1] = 0.0f;
          break;

        case 2u:
        {
          float couple2;
          inertia[0] = gt_fpu_add(input, d8);
          inertia[1] = dc;
          couple2 = gt_fpu_mul(drive->factor_08, gt_fpu_sub(settings->value_5FC, settings->value_600));
          settings->values_604[1] = couple2;
          settings->values_604[0] = gt_fpu_sub(axle_torque, couple2);
          break;
        }

        case 0u:

        case 7u:
          inertia[0] = 0.0f;
          inertia[1] = gt_fpu_add(input, dc);
          settings->values_604[1] = axle_torque;
          settings->values_604[0] = 0.0f;
          break;

        case 4u:

        case 5u:

        case 6u:

        case 8u:
          inertia[0] = d8;
          inertia[1] = gt_fpu_add(input, dc);
          if (settings->value_600 < settings->value_5FC)
        {
          settings->values_604[1] = gt_fpu_add(lock, axle_torque);
          settings->values_604[0] = gt_fpu_neg(lock);
        }
        else
        {
          settings->values_604[0] = lock;
          settings->values_604[1] = gt_fpu_sub(axle_torque, lock);
        }
          break;

        case 9u:

        case 11u:
          inertia[0] = gt_fpu_add(input, d8);
          inertia[1] = dc;
          if (settings->value_600 < settings->value_5FC)
        {
          settings->values_604[1] = lock;
          settings->values_604[0] = gt_fpu_sub(axle_torque, lock);
        }
        else
        {
          settings->values_604[0] = gt_fpu_add(lock, axle_torque);
          settings->values_604[1] = gt_fpu_neg(lock);
        }
          break;

        default:
          break;

      }

    }
    if (mode == 1u)
      spin_gap = gt_fpu_sub(settings->value_5FC, settings->value_600);
    for (axle = 0u; axle < 2u; ++axle)
    {
      float spin_addr_old;
      float inertia_axle;
      float spin_step;
      u32 first_wheel;
      if (drive->bytes_14[axle] == 0u)
        continue;
      inertia_axle = inertia[axle];
      spin_addr_old = (axle == 0u) ? (settings->value_5FC) : (settings->value_600);
      spin_step = 0.0f;
      if (!(inertia_axle == 0.0f))
      {
        spin_step = gt_fpu_mul(dt, gt_fpu_div(gt_fpu_add(settings->values_604[axle], reaction[axle]), inertia_axle));
      }
      if (axle == 0u)
        settings->value_5FC = gt_fpu_add(spin_step, spin_addr_old);
      else
        settings->value_600 = gt_fpu_add(spin_step, spin_addr_old);
      first_wheel = axle * 2u;
      if ((r3_fn_00151300(car, first_wheel)->value_90 == 0.0f) && (r3_fn_00151300(car, first_wheel + 1u)->value_90 == 0.0f))
        continue;
      {
        float new_spin = (axle == 0u) ? (settings->value_5FC) : (settings->value_600);
        if ((gt_fpu_mul(spin_addr_old, new_spin) < 0.0f) || (spin_addr_old == 0.0f))
        {
          if (axle == 0u)
            settings->value_5FC = 0.0f;
          else
            settings->value_600 = 0.0f;
        }
      }
    }

    if (mode == 1u)
    {
      float now_value = gt_fpu_sub(settings->value_5FC, settings->value_600);
      int crossed;
      crossed = (spin_gap <= 0.0f) ? ((spin_gap < 0.0f) && (0.0f <= now_value)) : (now_value <= 0.0f);
      if (crossed)
      {
        float own;
        float far;
        float merged;
        float closed;
        float gear_ratio_val;
        driven = drive->driven_02;
        other = 1u - driven;
        gear_ratio_val = drive->values_58[settings->gear_5F8];
        own = gt_fpu_add(drive->values_D8[driven], gt_fpu_mul(gear_ratio_val, drive->value_18));
        far = drive->values_D8[(s32) other];
        if (drive->flag_04 != 0u)
        {
          far = gt_fpu_div(gt_fpu_mul(far, drive->values_A8[(s32) other]), drive->values_A8[driven]);
        }
        closed = gt_fpu_add(gt_fpu_mul(own, settings->values_5FC[driven]), gt_fpu_mul(far, settings->values_5FC[(s32) other]));
        merged = gt_fpu_div(closed, gt_fpu_add(far, own));
        settings->value_5FC = merged;
        settings->value_600 = merged;
        kind = drive->kind_00;
        if ((((((kind - 4u) & 0xFFu) < 3u) || (kind == 9u)) || (kind == 10u)) || (kind == 11u))
          settings->byte_5FA = 1u;
      }
    }
  }
  drag = 0.0f;
  ret = (R3GearDyno *) 0;
  if (((settings->coasting_5F9 - 1u) & 0xFFu) < 2u)
  {
    float drag_ratio;
    gear_index = settings->gear_5F8;
    if (leaf_00157bc4_is_byte11_one_or_two(profile) != 0u)
    {
      if ((leaf_00157bb4_is_byte11_two(profile) != 0u) && (gear_index > 1u))
        gear_index = 1u;
      drag_ratio = gt_fpu_mul(drive->values_58[gear_index], settings->value_5F0);
    }
    else
    {
      drag_ratio = drive->values_58[gear_index];
    }
    ret = (R3GearDyno *) ((void *) (((u8 *) ((void *) drive)) + (gear_index * 4u)));
    drag = gt_fpu_div(gt_fpu_neg(total), drag_ratio);
    if (gt_fpu_mul(drag, settings->value_5A8) < 0.0f)
      drag = 0.0f;
  }
  position = settings->value_5AC;
  velocity = settings->value_5B0;
  sixtieth = gt_fpu_from_bits(0x3C88AB7Cu);
  velocity = gt_fpu_add(velocity, gt_fpu_mul(gt_fpu_add(gt_fpu_mul(gt_fpu_sub(drag, position), kThousand), gt_fpu_mul(velocity, kNegFifty)), sixtieth));
  settings->value_5B0 = velocity;
  settings->value_5AC = gt_fpu_add(position, gt_fpu_mul(velocity, sixtieth));
  (void) lock;
  (void) model;
  return ret;
}

