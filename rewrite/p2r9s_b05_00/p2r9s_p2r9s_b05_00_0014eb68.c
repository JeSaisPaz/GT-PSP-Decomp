/* GT PSP EBOOT 0x0014eb68 - turn one pad sample into the car's steering and pedal state */
#include "p2r9s_b05_00.h"

#define IDX(i) ((void *) (__INTPTR_TYPE__) (i))
#define KMH10 GenBitsF32(0x4031c71dU) /* 10 km/h in m/s */
#define KMH20 GenBitsF32(0x40b1c71dU)

static float clamp_min_half(float x)
{
  return x < 0.5f ? 0.5f : x;
}

void p2r9s_p2r9s_b05_00_0014eb68(Arg0Object_07c702 *object, Arg1Object_cdc1a9 *object2)
{
  u32 flags = object2->u8_0;
  u32 analog = object2->u8_1;
  s32 byte2 = object2->s8_2;
  s32 shift = object2->s8_3;
  s32 stick = object2->s16_4;
  s32 pedal_08 = object2->s16_8;
  s32 pedal_0a = object2->s16_a;
  s32 pedal_0c = object2->s16_c;
  s32 pedal_0e = object2->s16_e;
  s32 shift_first = object2->s8_16;
  s32 shift_second = object2->s8_17;
  State_0014eb68 *state = GT_LOAD_P(State_0014eb68, object->state_8);
  Spec_0014eb68 *spec;
  Tune_0014eb68 *tune;
  const float *rates;
  const u8 *globals = (const u8 *) &gen_data_004da3f0;
  u32 held = 0;
  u32 mode4;
  u32 hold;
  s32 pad_mode;
  s32 side;
  s32 i;
  s32 gear;
  float sum;
  s32 wheels;
  float speed;
  float old_angle;
  float curve;
  float slip;
  float upper;
  float lower;
  float yaw_push;
  float lateral;
  float delta;
  float out4;
  float out8;
  float out12;
  u8 out0;
  float throttle;
  s32 p1;
  s32 p0;
  s32 p1_analog;
  s32 p0_analog;

  if (((flags & 8) != 0 ? (u32) pedal_0c : (u32) pedal_0c << 12) >= 1024)
    held = 1;
  if (((flags & 0x10) != 0 ? (u32) pedal_0e : (u32) pedal_0e << 12) >= 1024)
    held |= 2;
  if (((flags & 2) != 0 ? (u32) pedal_08 : (u32) pedal_08 << 12) >= 1024)
    held |= 4;
  mode4 = state->u8_4;
  state->u8_50f = (u8) (held & ~(u32) state->u8_50e);
  state->u8_50e = (u8) held;
  hold = mode4 == 6 && (byte2 != 0 || pedal_0c != 0);
  if (analog != 0)
    state->s16_508 = (s16) stick;
  else if (stick == 0)
    state->s16_508 = 0;
  else
    state->s16_508 = stick > 0 ? 8192 : -8192;
  if ((flags & 2) != 0 ? pedal_08 != 4096 : pedal_08 == 0)
    state->u8_50a = 0;

  rates = FUN_0013aca4(object) != 0 ? gen_arrfloat_004eefec : gen_arrfloat_004da10c;
  state = GT_LOAD_P(State_0014eb68, object->state_8);
  if (shift >= 2 && shift_first != 0)
    FUN_0014099c(object, shift_first, shift_second);
  state->u16_504 = state->u16_500;
  state->u16_506 = state->u16_502;
  if (analog == 4)
  {
    state->u8_50c = 0;
    state->u8_50d = 0;
  }
  else if (analog == 6 || analog == 7 || analog == 8)
  {
    state->u8_50c = 3;
    state->u8_50d = (u8) (analog - 6);
  }
  else if (stick != 0)
  {
    state->u8_50c = analog == 2 ? 2 : 1;
    state->u8_50d = 0;
  }
  else if (state->u8_50c == 3 || state->u8_50c == 0)
  {
    state->u8_50c = 1;
  }

  state = GT_LOAD_P(State_0014eb68, object->state_8);
  old_angle = state->f32_51c;
  spec = GT_LOAD_P(Spec_0014eb68, object->spec_c);
  pad_mode = analog == 0 || analog == 3 || analog == 2;
  sum = 0.0f;
  wheels = 0;
  for (i = 0; i < 2; i++)
  {
    Wheel_0014eb68 *wheel = (Wheel_0014eb68 *) FUN_00151300(object, IDX(i));
    wheels++;
    sum = GenAddF(sum, wheel->f32_28);
  }
  speed = state->f32_6c4;
  slip = GenDivF(sum, (float) wheels);
  for (i = 0; i < 2; i++)
    FUN_00151300(object, IDX(i));
  gear = (s32) (__INTPTR_TYPE__) FUN_00149048(object->u32_0) - 2;
  if (speed < 0.0f)
    speed = 0.0f;
  if ((u32) gear < 2)
  {
    curve = FUN_001427ac(speed, spec->curve_fc);
    tune = (Tune_0014eb68 *) gen_arrs8_004ef12c;
  }
  else
  {
    curve = FUN_001427ac(speed, spec->curve_84);
    tune = (Tune_0014eb68 *) gen_arrs8_004ef23c;
  }
  if (FUN_00145a08(spec) != 0)
    tune = (Tune_0014eb68 *) gen_arrs8_004ef01c;
  if (FUN_00154904(object) != 0)
    curve = GenMulF(curve, FUN_00154aa0(object));

  /* drift assist: limit the wheel slip by the angle towards the road or a target point */
  if (globals[14] != 0 && (state->u8_c & 1) == 0 && KMH10 < state->f32_6c4)
  {
    float dx = GenSubF(state->f32_764, state->f32_10);
    float dz = GenSubF(state->f32_768, state->f32_14);
    float angle = 0.0f;
    if (globals[14] == 1)
    {
      float d = state->f32_6dc;
      float ux = GenDivF(state->f32_6d0, d);
      float uz = GenDivF(state->f32_6cc, d);
      float k = GenMulF(d, -2.0f);
      float dist = GenAddF(GenMulF(dx, dx), GenMulF(dz, dz));
      float cross = GenSubF(GenMulF(dx, ux), GenMulF(dz, uz));
      float bend = GenMulF(GenDivF(GenMulF(k, cross), dist), spec->f32_10);
      angle = FUN_00346430(GenNegF(GenSubF(state->f32_6c8, bend)), state->f32_6c4);
    }
    else if (globals[14] == 2)
    {
      float ez = GenSubF(state->f32_76c, state->f32_18);
      float num = GenAddF(GenAddF(GenMulF(dx, state->f32_28), GenMulF(dz, state->f32_2c)),
                          GenMulF(ez, state->f32_30));
      float den = GenAddF(GenMulF(dx, state->f32_1c), GenMulF(dz, state->f32_20));
      num = GenSubF(num, spec->f32_10);
      den = GenAddF(den, GenMulF(ez, state->f32_24));
      angle = FUN_00346430(GenNegF(num), den);
    }
    if (!(angle <= 0.0f))
    {
      if (angle < slip)
        slip = angle;
    }
    else if (!(0.0f <= angle))
    {
      if (slip < angle)
        slip = angle;
    }
  }

  upper = curve;
  lower = GenNegF(curve);
  if (pad_mode)
  {
    if (tune->u8_0 != 0)
      slip = GenMulF(slip, tune->f32_4[(state->u8_7 >> 4) & 1]);
    if (tune->u8_c != 0 && KMH10 < state->f32_6c4)
    {
      float v = state->f32_6c4;
      float a = FUN_00346430(GenAddF(GenMulF(v, tune->f32_10), tune->f32_14), v);
      if (0.0f < slip)
      {
        slip = GenSubF(slip, a);
        if (slip < 0.0f)
          slip = 0.0f;
      }
      else
      {
        slip = GenAddF(slip, a);
        if (0.0f < slip)
          slip = 0.0f;
      }
    }
    if (tune->u8_18 != 0)
    {
      float accel = state->f32_60;
      float neg = GenNegF(curve);
      if (0.0f < accel)
      {
        float a = clamp_min_half(GenSubF(1.0f, GenMulF(accel, tune->f32_1c)));
        float b = clamp_min_half(GenSubF(1.0f, GenMulF(accel, tune->f32_20)));
        upper = GenMulF(curve, a);
        lower = GenMulF(b, neg);
        if (slip < 0.0f)
          slip = GenMulF(slip, clamp_min_half(GenSubF(1.0f, GenMulF(accel, tune->f32_24))));
      }
      else if (accel < 0.0f)
      {
        float a = clamp_min_half(GenAddF(GenMulF(accel, tune->f32_1c), 1.0f));
        float b = clamp_min_half(GenAddF(GenMulF(accel, tune->f32_20), 1.0f));
        lower = GenMulF(a, neg);
        upper = GenMulF(curve, b);
        if (0.0f < slip)
          slip = GenMulF(slip, clamp_min_half(GenAddF(GenMulF(accel, tune->f32_24), 1.0f)));
      }
    }
  }

  /* widen or narrow the range with the yaw rate, then keep the slip reachable */
  yaw_push = state->f32_568;
  lateral = state->f32_720;
  if (tune->s32_28 != 0 && pad_mode && KMH10 < state->f32_6c4)
  {
    float yaw = state->f32_6f8;
    if (0.0f < GenMulF(yaw_push, yaw))
    {
      float num = GenMulF(GenAddF(yaw, GenMulF(yaw_push, tune->f32_2c)), spec->f32_10);
      float side_force = GenAddF(state->f32_6c8, GenMulF(lateral, tune->f32_30));
      float d = GenSubF(FUN_00346430(GenNegF(GenSubF(side_force, num)), state->f32_6c4), slip);
      if (0.0f < state->f32_6f8)
      {
        upper = GenSubF(upper, d);
        if (tune->s32_28 < 2 && upper < 0.0f)
          upper = 0.0f;
      }
      else if (state->f32_6f8 < 0.0f)
      {
        lower = GenSubF(lower, d);
        if (tune->s32_28 < 2 && 0.0f < lower)
          lower = 0.0f;
      }
    }
  }
  {
    float aim = slip;
    s32 kind;
    if (tune->s32_34 != 0 && pad_mode)
    {
      float num = GenMulF(GenAddF(state->f32_6f8, GenMulF(yaw_push, tune->f32_38)), spec->f32_10);
      float side_force = GenAddF(state->f32_6c8, GenMulF(lateral, tune->f32_3c));
      float d = GenSubF(FUN_00346430(GenNegF(GenSubF(side_force, num)), state->f32_6c4), slip);
      aim = GenSubF(slip, d);
    }
    if (slip < lower || upper < slip)
    {
      kind = tune->s32_34;
      if (0.0f < slip)
      {
        upper = slip;
        if (kind != 0 && 0.0f < yaw_push && state->f32_6f8 < 0.0f)
        {
          if (kind == 2)
            upper = aim < 0.0f ? 0.0f : aim;
          else if (curve < aim)
            upper = aim;
        }
      }
      else if (slip < 0.0f)
      {
        lower = slip;
        if (kind != 0 && yaw_push < 0.0f && 0.0f < state->f32_6f8)
        {
          if (kind == 2)
            lower = 0.0f < aim ? 0.0f : aim;
          else if (aim < GenNegF(curve))
            lower = aim;
        }
      }
    }
  }
  if (spec->f32_78 < upper)
    upper = spec->f32_78;
  if (lower < GenNegF(spec->f32_78))
    lower = GenNegF(spec->f32_78);

  side = -1;
  if (gen_data_004ef018 < state->f32_6c4)
  {
    u32 flags7 = state->u8_7;
    if ((flags7 & 0x10) != 0 && pad_mode)
      side = globals[0] << 1;
    else if ((flags7 & 8) != 0 && !pad_mode)
      side = (globals[0] << 1) | 1;
  }
  if (FUN_0015759c(object) != 0)
    side = -1;

  if (pad_mode)
  {
    float dir;
    float want;
    s32 row;
    state->f32_52c = upper;
    state->f32_528 = lower;
    if (analog == 0)
    {
      if (stick > 0)
      {
        dir = 1.0f;
        want = upper;
      }
      else if (stick < 0)
      {
        dir = -1.0f;
        want = lower;
      }
      else
      {
        want = 0.0f;
        dir = 0.0f;
      }
    }
    else
    {
      dir = GenMulF((float) stick, 0.0001220703125f);
      if (0.0f <= dir)
        want = GenMulF(dir, upper);
      else
        want = GenMulF(dir, GenNegF(lower));
    }
    row = state->u8_50c == 2;
    if (tune->u8_a8 != 0)
    {
      State_0014eb68 *physics = GT_LOAD_P(State_0014eb68, object->state_8);
      float dt = FUN_0015149c(object);
      float cur = state->f32_51c;
      s32 mode = FUN_e14a_0014e400(cur, want, slip, 1, tune);
      s32 table = (0x42310 >> (mode * 4)) & 0xf; /* modes 0..4 use rate rows 0,1,3,2,4 */
      float divisor = tune->f32_ac[table][row];
      float accel = tune->f32_d4[table][row];
      float prev = physics->f32_524;
      float vel;
      float next;
      if (cur < want)
        vel = GenDivF(physics->f32_52c, divisor);
      else if (want < cur)
        vel = GenDivF(physics->f32_528, divisor);
      else
        vel = 0.0f;
      if (tune->u8_fc[row] != 0 && mode != 1 && mode != 3 && mode != 4)
      {
        float limit = tune->f32_100[row];
        if (dir < 0.0f)
          dir = GenNegF(dir);
        if (dir < limit)
        {
          float k = tune->f32_108[row];
          float ramp = GenDivF(GenMulF(dir, k), limit);
          vel = GenMulF(vel, GenAddF(GenSubF(1.0f, k), ramp));
        }
      }
      if (accel != 0.0f)
      {
        if (vel == 0.0f)
        {
          vel = 0.0f;
        }
        else
        {
          float mag;
          float reach;
          if (tune->u8_a9 != 0 && GenMulF(vel, prev) < 0.0f)
            prev = 0.0f;
          mag = GenAbsF(vel);
          if (prev < vel)
            reach = GenAddF(prev, GenMulF(dt, GenDivF(mag, accel)));
          else if (vel < prev)
            reach = GenSubF(prev, GenMulF(dt, GenDivF(mag, accel)));
          else
            reach = prev;
          if (!(GenMulF(GenSubF(vel, prev), GenSubF(vel, reach)) < 0.0f))
            vel = reach;
        }
      }
      next = GenAddF(cur, GenMulF(vel, dt));
      if (GenMulF(GenSubF(want, cur), GenSubF(want, next)) < 0.0f)
        next = want;
      state->f32_51c = next;
      physics->f32_524 = vel;
    }
    else
    {
      State_0014eb68 *physics = GT_LOAD_P(State_0014eb68, object->state_8);
      float prev = physics->f32_524;
      float dt = FUN_0015149c(object);
      float spring = tune->f32_44;
      float centre_k = tune->f32_48;
      float slip_k = tune->f32_4c;
      float damping = tune->f32_5c;
      float cur;
      float force;
      float limit;
      float fast;
      float vel;
      float next;
      s32 region;
      s32 pull = 0; /* 1: towards centre, 2: towards the slip angle */
      if (tune->u8_50 != 0)
      {
        float v = physics->f32_6c4;
        float high = tune->f32_58;
        if (high <= v)
        {
          damping = tune->f32_60;
        }
        else
        {
          float low = tune->f32_54;
          if (low < v)
          {
            float t = GenDivF(GenSubF(v, low), GenSubF(high, low));
            damping = GenAddF(damping, GenMulF(t, GenSubF(tune->f32_60, damping)));
          }
        }
      }
      damping = GenMulF(damping, prev);
      region = tune->s32_a0;
      cur = state->f32_51c;
      fast = tune->f32_88[row];
      limit = tune->f32_70[row];
      force = GenSubF(GenMulF(spring, GenSubF(want, cur)), damping);
      if (region != 0 && !(physics->f32_52c < cur) && !(cur < physics->f32_528))
        region = 0;
      if (tune->u8_40 != 0)
      {
        s32 mode = FUN_e14a_0014e400(cur, want, slip, 0, tune);
        if (mode == 2 || mode == 3)
          pull = 2;
        else if (mode == 1 || mode == 4)
          pull = 1;
      }
      else if (slip_k != 0.0f && region == 0 &&
               (want <= cur ? !(cur <= want) && slip < cur : cur < slip))
      {
        pull = 2;
      }
      else if ((!(cur <= 0.0f) && want < cur) || region > 0 || (!(0.0f <= cur) && cur < want))
      {
        pull = 1;
      }
      if (pull == 2)
      {
        fast = tune->f32_98[row];
        limit = tune->f32_80[row];
        force = GenAddF(force, GenMulF(slip_k, GenSubF(slip, cur)));
      }
      else if (pull == 1)
      {
        fast = tune->f32_90[row];
        limit = tune->f32_78[row];
        force = GenSubF(force, GenMulF(centre_k, cur));
      }
      vel = GenAddF(prev, GenMulF(force, dt));
      if (tune->u8_64 != 0)
      {
        float v = physics->f32_6c4;
        float low = tune->f32_68;
        if (low < v)
        {
          float high = tune->f32_6c;
          if (high <= v)
            limit = fast;
          else
            limit = GenAddF(limit, GenDivF(GenMulF(GenSubF(fast, limit), GenSubF(v, low)), GenSubF(high, low)));
        }
      }
      if (limit < vel)
        vel = limit;
      else if (vel < GenNegF(limit))
        vel = GenNegF(limit);
      next = GenAddF(cur, GenMulF(vel, dt));
      if ((!(want < cur) && want <= next) || (!(cur < want) && next <= want))
      {
        state->f32_51c = want;
        physics->f32_524 = 0.0f;
      }
      else
      {
        if (tune->s32_a0 == 2)
        {
          float edge = physics->f32_528;
          float extra = GenMulF(dt, tune->f32_a4);
          if (next < edge)
          {
            next = GenAddF(next, extra);
            if (edge < next)
              next = edge;
          }
          else
          {
            edge = physics->f32_52c;
            if (edge < next)
            {
              next = GenSubF(next, extra);
              if (next < edge)
                next = edge;
            }
          }
        }
        state->f32_51c = next;
        physics->f32_524 = vel;
      }
    }
    state->f32_520 = state->f32_51c;
  }

  delta = GenSubF(state->f32_51c, old_angle);
  FUN_0014be10(GenMulF(delta, state->f32_4f8), object, &out4, &out0, &out8, &out12);
  state->f32_560 = out4;
  if ((u32) side < 2)
  {
    float yaw = GenAddF(state->f32_6f8, GenMulF(state->f32_568, gen_data_004ef014));
    float angle = FUN_00346430(GenNegF(GenSubF(state->f32_6c8, GenMulF(yaw, spec->f32_10))), state->f32_6c4);
    float full = gen_data_004ef010;
    float v = state->f32_6c4;
    float factor = 1.0f;
    float out;
    if (v < full)
      factor = GenDivF(v, GenSubF(full, gen_data_004ef018));
    out = GenSubF(state->f32_520, GenMulF(factor, GenSubF(angle, slip)));
    state->f32_520 = out;
    if (spec->f32_78 < out)
      state->f32_520 = spec->f32_78;
    else if (out < GenNegF(spec->f32_78))
      state->f32_520 = GenNegF(spec->f32_78);
  }
  if ((u32) (side - 2) < 2)
  {
    s32 apply = 1;
    float out = 0.0f;
    if (out0 != 0 && globals[5] != 0 && side == 3)
    {
      out = out12;
    }
    else
    {
      float dead = gen_data_004ef00c;
      float a = 0.0f;
      float b = 0.0f;
      float yaw = state->f32_6f8;
      float push;
      if (dead < out4)
        a = GenSubF(out4, dead);
      else if (out4 < GenNegF(dead))
        a = GenAddF(out4, dead);
      if (dead < yaw)
        b = GenSubF(yaw, dead);
      else if (yaw < GenNegF(dead))
        b = GenAddF(yaw, dead);
      push = GenMulF(GenSubF(a, b), gen_data_004ef008);
      if (0.0f < GenMulF(b, push) ||
          ((state->u8_7 & 0x40) != 0 && lower < slip && slip < upper))
      {
        apply = 0;
      }
      else
      {
        float max = gen_data_004ef004;
        if (max < push)
          push = max;
        else if (push < GenNegF(max))
          push = GenNegF(max);
        out = GenAddF(push, state->f32_520);
      }
    }
    if (apply)
    {
      state->f32_520 = out;
      if (spec->f32_78 < out)
        state->f32_520 = spec->f32_78;
      else if (out < GenNegF(spec->f32_78))
        state->f32_520 = GenNegF(spec->f32_78);
    }
  }
  if ((u32) (state->u8_50c - 1) <= 1)
    state->f32_518 = FUN_0014e550(state->f32_520);

  /* pedals: p1 (+0x08) drives +0x530, p0 (+0x0c) marks +0x510 */
  p1_analog = (flags & 2) != 0;
  p1 = (u16) (p1_analog ? (u32) pedal_08 : (u32) pedal_08 << 12);
  p0_analog = (flags & 8) != 0;
  p0 = (u16) (p0_analog ? (u32) pedal_0c : (u32) pedal_0c << 12);
  if (KMH20 < state->f32_6c4)
    p0 = 0;
  if (mode4 < 3)
  {
    if (p0 < p1)
    {
      p0 = 0;
    }
    else
    {
      p1_analog = p0_analog;
      p1 = p0;
    }
  }
  else if (mode4 == 5)
  {
    p0 = 0;
  }
  state->u8_510 = p0 != 0;
  throttle = state->f32_530;
  if (p1 != 0)
  {
    if (!p1_analog)
    {
      throttle = GenAddF(throttle, rates[0]);
      if (1.0f < throttle)
        throttle = 1.0f;
      state->u8_50b = p0 != 0 ? 3 : 2;
    }
    else
    {
      float level = GenMulF((float) p1, 0.000244140625f);
      u32 mode = flags & 0x60;
      float current;
      if (mode == 32)
        level = FUN_e14a_0015cbe8(level, gen_arru8_004eefcc, 0);
      else if (mode == 64)
        level = FUN_e14a_0015cbe8(level, gen_arru8_004eefbc, 0);
      else if (mode == 0)
        level = FUN_e14a_0015cbe8(level, gen_arru8_004eefdc, 0);
      level = GenAddF(level, GenMulF(GenSubF(1.0f, level), gen_data_004da108));
      current = state->f32_530;
      if (current < level)
      {
        float up = GenAddF(current, rates[0]);
        if (!(level < up))
          level = up;
      }
      else if (!(level < current))
      {
        level = current;
      }
      else
      {
        float down = GenSubF(current, rates[1]);
        if (!(down < level))
          level = down;
      }
      throttle = level;
      state->u8_50b = p0 != 0;
    }
  }
  else if (p1_analog && state->u8_50b < 2)
  {
    throttle = 0.0f;
  }
  else
  {
    u32 phase = state->u8_50b;
    throttle = GenSubF(throttle, rates[1]);
    if (p1_analog ? throttle <= 0.0f : throttle < 0.0f)
    {
      throttle = 0.0f;
      if (phase == 2)
      {
        state->u8_50b = 0;
        phase = 0;
      }
      else if (phase == 3)
      {
        state->u8_50b = 1;
        phase = 1;
      }
    }
    if (phase == 3 || phase == 1)
      state->u8_510 = 1;
  }
  state->f32_530 = throttle;

  if ((flags & 4) == 0)
  {
    if (pedal_0a != 0)
    {
      float x = GenAddF(state->f32_538, rates[2]);
      state->f32_538 = x;
      if (1.0f < x)
        state->f32_538 = 1.0f;
    }
    else
    {
      float x = GenSubF(state->f32_538, rates[3]);
      state->f32_538 = x;
      if (x < 0.0f)
        state->f32_538 = 0.0f;
    }
  }
  else
  {
    float level = GenMulF((float) (u16) pedal_0a, 0.000244140625f);
    float cur;
    if (level != 0.0f)
      level = GenAddF(level, GenMulF(GenSubF(1.0f, level), gen_data_004da108));
    cur = state->f32_538;
    if (cur < level)
    {
      float up = GenAddF(cur, rates[2]);
      if (!(level < up))
        level = up;
    }
    else if (level < cur)
    {
      float down = GenSubF(cur, rates[3]);
      if (!(down < level))
        level = down;
    }
    else
    {
      level = cur;
    }
    state->f32_538 = level;
  }

  {
    u32 bits = state->u8_c;
    state->s8_511 = (s8) byte2;
    if ((bits & 2) != 0)
    {
      if ((state->u8_50f & 2) != 0 ||
          ((state->u8_50e & 2) == 0 && (state->u8_f == 0 || p1 > 1024)))
        state->u8_c = (u8) (bits & ~2u);
    }
    else if ((state->u8_50f & 2) != 0)
    {
      state->u8_c = (u8) (bits | 2);
    }
  }
  if ((flags & 0x10) == 0)
  {
    if (pedal_0e != 0)
    {
      float x = GenAddF(state->f32_53c, rates[4]);
      state->f32_53c = x;
      if (1.0f < x)
        state->f32_53c = 1.0f;
    }
    else if ((state->u8_c & 2) == 0)
    {
      float x = GenSubF(state->f32_53c, rates[5]);
      state->f32_53c = x;
      if (x < 0.0f)
        state->f32_53c = 0.0f;
    }
  }
  else
  {
    float level = GenMulF((float) pedal_0e, 0.000244140625f);
    float cur;
    if (level != 0.0f)
      level = GenAddF(level, GenMulF(GenSubF(1.0f, level), gen_data_004da108));
    cur = state->f32_53c;
    if (cur < level)
    {
      float up = GenAddF(cur, rates[4]);
      if (!(level < up))
        level = up;
    }
    else if (!(level < cur) || (state->u8_c & 2) != 0)
    {
      level = cur;
    }
    else
    {
      float down = GenSubF(cur, rates[5]);
      if (!(down < level))
        level = down;
    }
    state->f32_53c = level;
  }

  FUN_0014e5ec(object, mode4, IDX(pedal_08 == 0 && pedal_0c == 0), hold);
  state->f32_534 = state->f32_530;
  FUN_00152758(state->f32_538, object);
}
