/* GT PSP EBOOT 0x001399ac - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_001399ac(GenObj_r3_rows_arg0_1577f0 *value)
{
  GenFrame_001399ac frame;
  GenObj_r3_rows_001399ac_tmp6 *params;
  GenObj_r3_rows_001399ac_tmp9 *params_b;
  GenObj_r3_rows_001399ac_tmp8 *state;
  GenObj_r3_rows_001399ac_tmp7 *state_b;
  GenObj_r3_rows_001399ac_tmp2 *wheel;
  GenObj_r3_rows_001399ac_tmp2 *geom;
  GenObj_r3_rows_001399ac_fval *axle;
  GenObj_r3_rows_001399ac_tmp *axle_view;
  GenObj_r3_rows_001399ac_tmp2 *pair_state;
  s32 i;
  s32 pair;
  s32 odd_wheel;
  s32 even_wheel;
  float speed_delta;
  float accel;
  float accel_sum;
  float speed;
  float prev_speed;
  float side_accel;
  float limit_speed;
  float lateral_speed;
  float traction;
  float force;
  float pair_mix;
  float diff;
  float deccel;
  float load_force;
  pair_mix = 0.0f;
  frame.f_60[0] = 0.0f;
  frame.f_60[1] = 0.0f;
  params = (GenObj_r3_rows_001399ac_tmp6 *) GT_LOAD_P(GenObj_r3_rows_001399ac_tmp9, value->f_8);
  params_b = (GenObj_r3_rows_001399ac_tmp9 *) GT_LOAD_P(GenObj_r3_rows_001399ac_tmp9, value->f_8);
  state = (GenObj_r3_rows_001399ac_tmp8 *) GT_LOAD_P(GenObj_r3_rows_001399ac_tmp7, value->f_c);
  state_b = (GenObj_r3_rows_001399ac_tmp7 *) GT_LOAD_P(GenObj_r3_rows_001399ac_tmp7, value->f_c);
  for (i = 0; i != 4; i++)
  {
    wheel = (GenObj_r3_rows_001399ac_tmp2 *) gen_callee3_00151300(value, i);
    pair_state = (GenObj_r3_rows_001399ac_tmp2 *) ((void *) (((u8 *) state) + ((i >> 1) * 4)));
    accel_sum = gt_fpu_mul(pair_state->f_28, params->f_6f4);
    accel = gt_fpu_mul(pair_state->f_10, params->f_6f0);
    if ((i & 1) == 0)
    {
      accel_sum = gt_fpu_add(accel_sum, pair_mix);
    }
    else
    {
      accel_sum = gt_fpu_sub(pair_mix, accel_sum);
    }
    lateral_speed = gt_fpu_add(accel_sum, accel);
    if (1 < i)
    {
      lateral_speed = gt_fpu_sub(accel_sum, accel);
    }
    geom = (GenObj_r3_rows_001399ac_tmp2 *) gen_callee_00138780(value, i);
    wheel->f_e4 = gt_fpu_add(gt_fpu_sub(gt_fpu_mul(gt_fpu_add(params->f_6cc, gt_fpu_mul(lateral_speed, params->f_34)), geom->f_18), gt_fpu_mul(geom->f_20, gt_fpu_add(params->f_6d0, gt_fpu_mul(lateral_speed, params->f_38)))), gt_fpu_mul(gt_fpu_add(params->f_6d4, gt_fpu_mul(lateral_speed, params->f_3c)), geom->f_1c));
  }

  for (i = 0; i != 4; i++)
  {
    wheel = (GenObj_r3_rows_001399ac_tmp2 *) gen_callee3_00151300(value, i);
    pair = i >> 1;
    axle = (GenObj_r3_rows_001399ac_fval *) ((void *) ((((u8 *) state) + (pair * 0x74)) + 0x360));
    params = (GenObj_r3_rows_001399ac_tmp6 *) GT_LOAD_P(GenObj_r3_rows_001399ac_tmp9, value->f_8);
    limit_speed = axle->f_8;
    traction = wheel->f_c8;
    prev_speed = wheel->f_54;
    side_accel = axle->f_14;
    speed_delta = gen_callee_0015149c(value);
    accel = gt_fpu_add(gt_fpu_div(gt_fpu_add(wheel->f_dc, wheel->f_e0), axle->f_40), gt_fpu_mul(params->f_3c, 9.8f));
    speed = gt_fpu_add(wheel->f_cc, gt_fpu_mul(speed_delta, gt_fpu_add(wheel->f_d4, gt_fpu_mul(speed_delta, gt_fpu_mul(accel, 0.5f)))));
    if (limit_speed < speed)
    {
      speed = limit_speed;
    }
    else
      if (speed < axle->f_4)
    {
      speed = axle->f_4;
    }
    if (speed < traction)
    {
      wheel->f_dc = gt_fpu_mul(side_accel, gt_fpu_neg(speed));
      if (speed == limit_speed)
      {
        accel = 0.0f;
        wheel->f_d4 = 0.0f;
      }
      else
      {
        accel = gt_fpu_add(wheel->f_d4, gt_fpu_add(speed_delta, accel));
        wheel->f_d4 = accel;
        if (1.0f < accel)
        {
          accel = 1.0f;
          wheel->f_d4 = 1.0f;
        }
        else
          if (accel < (-1.0f))
        {
          accel = -1.0f;
          wheel->f_d4 = -1.0f;
        }
      }
      wheel->f_e0 = gen_callee_001396a4(accel, axle, pair);
      wheel->f_cc = speed;
      wheel->f_54 = 0.0f;
      force = 0.0f;
    }
    else
    {
      force = axle->f_4;
      if (axle->f_4 <= traction)
      {
        force = traction;
      }
      diff = gt_fpu_sub(force, axle->f_0);
      side_accel = gt_fpu_mul(side_accel, gt_fpu_neg(force));
      if (diff < 0.0f)
      {
        side_accel = gt_fpu_add(side_accel, gt_fpu_mul(gt_fpu_mul(diff, diff), axle->f_3c));
      }
      accel_sum = gt_fpu_mul(params_b->f_4f8, gt_fpu_sub(traction, wheel->f_cc));
      wheel->f_d4 = accel_sum;
      speed_delta = gen_callee_001396a4(accel_sum, axle, pair);
      if (accel_sum < 0.0f)
      {
        if (diff < 0.0f)
        {
          if (accel_sum < (-1.0f))
          {
            accel_sum = -1.0f;
          }
          speed_delta = gt_fpu_sub(speed_delta, gt_fpu_mul(accel_sum, axle->f_48));
        }
      }
      if (state_b->f_140e == 0)
      {
        wheel->f_cc = force;
      }
      else
      {
        accel = gen_callee_001544f4(force, value, i);
        speed_delta = gt_fpu_add(speed_delta, accel);
        wheel->f_cc = force;
      }
      wheel->f_dc = side_accel;
      wheel->f_e0 = speed_delta;
      force = gt_fpu_add(gt_fpu_add(speed_delta, side_accel), axle->f_44);
      wheel->f_54 = force;
      if (force < 0.0f)
      {
        wheel->f_54 = 0.0f;
      }
      force = wheel->f_54;
      if (force < 0.009800001f)
      {
        wheel->f_54 = 0.0f;
        force = 0.0f;
      }
    }
    if (prev_speed <= 0.0f)
    {
      wheel->f_e8 = 2;
      if (force <= 0.0f)
      {
        wheel->f_e8 = 0;
      }
    }
    else
    {
      wheel->f_e8 = 3;
      if (force != 0.0f)
      {
        wheel->f_e8 = 1;
      }
    }
    speed = gt_fpu_sub(wheel->f_cc, axle->f_10);
    wheel->f_c = gen_callee_00139064(params->f_520, speed, state, (u32) i);
    wheel->f_1c = gen_callee_001390f4(params->f_520, speed, state, (u32) i);
  }

  for (pair = 0; pair != 2; pair++)
  {
    odd_wheel = (pair << 1) ^ 1;
    frame.f_60[pair] = 0.0f;
    if (odd_wheel != 0x7f)
    {
      even_wheel = odd_wheel ^ 1;
      wheel = (GenObj_r3_rows_001399ac_tmp2 *) gen_callee3_00151300(value, even_wheel);
      geom = (GenObj_r3_rows_001399ac_tmp2 *) gen_callee3_00151300(value, odd_wheel);
      diff = gt_fpu_sub(wheel->f_cc, geom->f_cc);
      load_force = params->f_720;
      axle_view = (GenObj_r3_rows_001399ac_tmp *) ((void *) ((((u8 *) state) + (pair * 0x74)) + 0x360));
      if (axle_view->f_5c == 1)
      {
        diff = gt_fpu_mul(diff, axle_view->f_38);
        if (0.0f < axle_view->f_50)
        {
          if (load_force <= 4.9f)
          {
            if (load_force < (-4.9f))
            {
              load_force = -4.9f;
            }
          }
          else
          {
            load_force = 4.9f;
          }
          diff = gt_fpu_sub(diff, gt_fpu_mul(load_force, axle_view->f_50));
        }
      }
      else
        if (0.0f <= diff)
      {
        diff = gt_fpu_mul(diff, gt_fpu_mul(diff, axle_view->f_38));
      }
      else
      {
        diff = gt_fpu_mul(diff, gt_fpu_mul(diff, gt_fpu_neg(axle_view->f_38)));
      }
      frame.f_60[pair] = diff;
    }
  }

  force = 0.0f;
  if (gen_u8_004da68d == 0)
  {
    force = gt_fpu_mul(state->f_54, gt_fpu_neg(params->f_6b8));
  }
  deccel = gt_fpu_mul(params->f_6a4, state->f_58);
  for (i = 0; i != 4; i++)
  {
    wheel = (GenObj_r3_rows_001399ac_tmp2 *) gen_callee3_00151300(value, i);
    pair = i >> 1;
    speed = wheel->f_dc;
    axle = (GenObj_r3_rows_001399ac_fval *) ((void *) ((((u8 *) state) + (pair * 0x74)) + 0x360));
    if (wheel->f_54 == 0.0f)
    {
      speed = gt_fpu_neg(axle->f_44);
    }
    if ((i & 1) != 0)
    {
      speed = gt_fpu_add(speed, frame.f_60[pair]);
    }
    else
    {
      speed = gt_fpu_sub(speed, frame.f_60[pair]);
    }
    if (i < 2)
    {
      speed = gt_fpu_add(deccel, gt_fpu_sub(speed, gt_fpu_mul(params->f_688, 0.5f)));
    }
    else
    {
      speed = gt_fpu_sub(gt_fpu_sub(speed, gt_fpu_mul(params->f_68c, 0.5f)), deccel);
    }
    if (gen_u8_004da68d == 1)
    {
      state_b = (GenObj_r3_rows_001399ac_tmp7 *) ((void *) (((u8 *) state) + (pair * 4)));
      accel = gt_fpu_mul(gt_fpu_div(gt_fpu_add(gt_fpu_add(gt_fpu_sub(wheel->f_c8, axle->f_c), state_b->f_318), state->f_13f8), state_b->f_28), wheel->f_80);
      if ((i & 1) != 0)
      {
        speed = gt_fpu_add(speed, accel);
      }
      else
      {
        speed = gt_fpu_sub(speed, accel);
      }
    }
    else
      if (gen_u8_004da68d != 2)
    {
      if ((i & 1) != 0)
      {
        speed = gt_fpu_sub(speed, force);
      }
      else
      {
        speed = gt_fpu_add(speed, force);
      }
    }
    wheel->f_d8 = speed;
  }

}

