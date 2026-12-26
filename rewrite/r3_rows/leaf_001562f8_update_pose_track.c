/* GT PSP EBOOT 0x001562F8 - advance one keyframe of the car pose track. */
#include "r3_rows.h"

static int r3_pose_jump_too_far(u32 current, u32 reference)
{
    s32 a = (s32)(current & 0xFFu);
    s32 b = (s32)(reference & 0xFFu);

    if (a == b)
        return 0;
    if (b > a)
        return (b - a) >= 3;
    return (a - b) == 1;
}

u32 leaf_001562f8_update_pose_track(R3CarHolder *car, u32 now_arg)
{
  const float kTwoPi = gt_fpu_from_bits(0x40C90FDBu);
  const float kPi = gt_fpu_from_bits(0x40490FDBu);
  const float kHalfPi3 = gt_fpu_from_bits(0x40060A92u);
  const float kStep = gt_fpu_from_bits(0x3CD6AE37u);
  const float kDegree = gt_fpu_from_bits(0x3C0EFA35u);
  const float kPiOver30 = gt_fpu_from_bits(0x3DD67750u);
  const float kRate = gt_fpu_from_bits(0x3C88AB7Cu);
  const float kGravity = gt_fpu_from_bits(0x411CCCCDu);
  const float kOne = gt_fpu_from_bits(0x3F800000u);
  const float kHalf = gt_fpu_from_bits(0x3F000000u);
  const float kTwoHundred = gt_fpu_from_bits(0x43480000u);
  const float kTwenty = gt_fpu_from_bits(0x41A00000u);
  const float kSmallStep = gt_fpu_from_bits(0x3C800000u);
  R3PoseFrame frame;
  R3CarPhysics *state;
  R3CarSpec *spec;
  R3PoseRecord *record;
  R3WheelConfig *cfg;
  R3PoseGroupView *group_view;
  R3PoseHolder *holder;
  R3WheelState *wheel;
  R3TyreSlot *slot;
  R3PoseSample *pose_a;
  R3PoseSample *pose_b;
  s32 now = (s32) now_arg;
  s32 range;
  s32 index;
  s32 elapsed;
  u32 fresh;
  u32 flag_9c;
  u32 flag_98;
  u32 next_state;
  u32 current;
  u32 reference;
  u32 lane_count;
  u32 kind;
  u32 lane;
  u32 i;
  u32 selector;
  u32 shown;
  int blend;
  int short_hop;
  int pose_valid;
  int direct;
  float f22;
  float f21;
  float f23;
  float f24;
  float f20;
  float f4;
  float f6;
  float f5;
  float value;
  float step;
  float height;
  float lateral;
  float dx;
  float dy;
  float ex;
  float ey;
  float near_distance;
  float far_distance;
  float sine;
  float cosine;
  float ahead;
  float side;
  float neg_sine;
  float turned;
  float gain;
  float spring;
  float pull;
  float spring_now;
  float drift;
  float limit;
  float wheel_speed;
  float ratio;
  float inverse;
  float angle;
  float difference;
  float turn;
  float share;
  float reach;
  float heading;
  float f3;
  float dip;
  float vertical;
  float bob;
  u32 first;
  u32 second;
  u32 answered;
  state = GT_LOAD_P(R3CarPhysics, car->car);
  spec = GT_LOAD_P(R3CarSpec, car->spec);
  record = (R3PoseRecord *) ((void *) r3_fn_00155180((const R3LeafArray4 *) ((void *) GT_LOAD_P(struct R3RaceGroup, car->group_00)), state->byte_00));
  pose_a = &frame.pose_a;
  pose_b = &frame.pose_b;
  if ((record->word_A0 == 2) && (record->word_A4 != 0))
  {
    elapsed = now - record->word_04;
    if (elapsed < 0)
      elapsed = 0;
    record->word_CC = elapsed;
  }
  if (record->word_9C != (-1))
  {
    if (record->word_9C < ((s32) record->word_3C))
      record->word_9C = -1;
  }
  if (record->word_04 == (-1))
  {
    if (((u8) record->byte_74) == 0)
      return 0u;
    r3_fn_001560d8(car, (u32 *) ((void *) (&record->word_04)), now_arg);
    record->byte_74 = 0;
  }
  current = record->byte_76;
  reference = record->byte_0B;
  if ((current != reference) && r3_pose_jump_too_far(current, reference))
  {
    if (state->byte_0D == 0u)
      return 0u;
    state->value_6F8 = 0.0f;
    state->value_6CC = 0.0f;
    state->value_6D0 = 0.0f;
    return (u32) state->byte_0D;
  }
  r3_fn_00155704(state, pose_a, &record->word_04, now - record->word_04);
  lane_count = r3_rows_data_004da1f6;
  kind = r3_rows_data_004da1f8;
  elapsed = now - ((s32) record->word_38);
  range = (elapsed < 0) ? (0) : (elapsed);
  if (((s32) (300u * lane_count)) < range)
    range = (s32) (300u * lane_count);
  if (kind != 0u)
  {
    u32 started = (u32) record->word_70;
    blend = started != 0xFFFFFFFFu;
    if (blend)
    {
      current = record->byte_76;
      reference = record->byte_43;
      if ((current != reference) && r3_pose_jump_too_far(current, reference))
      {
        blend = 0;
      }
      else
      {
        s32 window = ((s32) record->word_38) - ((s32) started);
        s32 span = 50 * ((s32) r3_rows_data_004da1f9);
        if (span < window)
        {
          blend = 0;
        }
        else
        {
          s32 idx = record->word_9C;
          short_hop = span < range;
          if (idx == (-1))
            blend = !short_hop;
          else
            blend = (idx < ((s32) record->word_3C)) && (!short_hop);
        }
      }
    }
    if (blend)
    {
      r3_fn_00155704(state, pose_b, &record->word_3C, now - ((s32) record->word_3C));
      ratio = gt_fpu_div(gt_fpu_cvt_s_w(range), (float) (50 * ((s32) r3_rows_data_004da1f9)));
      frame.f_e8 = ratio;
      if (r3_rows_data_004da1f8 == 2u)
        ratio = gt_fpu_add(ratio, kHalf);
      else
        if (r3_rows_data_004da1f8 == 3u)
        ratio = gt_fpu_add(ratio, kOne);
      frame.f_e8 = ratio;
      inverse = gt_fpu_sub(kOne, ratio);
      frame.f_e4 = inverse;
      for (i = 0u; i < 2u; ++i)
      {
        pose_a->values_08[i] = gt_fpu_add(gt_fpu_mul(pose_a->values_08[i], ratio), gt_fpu_mul(pose_b->values_08[i], inverse));
      }

      pose_a->value_18 = gt_fpu_add(gt_fpu_mul(pose_a->value_18, ratio), gt_fpu_mul(pose_b->value_18, inverse));
      pose_a->value_1C = gt_fpu_add(gt_fpu_mul(pose_a->value_1C, ratio), gt_fpu_mul(pose_b->value_1C, inverse));
      pose_a->values_08[2] = leaf_001386a8_blend_angle_pair(&frame.f_e8, &pose_a->values_08[2], &frame.f_e4, &pose_b->values_08[2]);
      pose_a->value_20 = gt_fpu_add(gt_fpu_mul(pose_a->value_20, frame.f_e8), gt_fpu_mul(pose_b->value_20, frame.f_e4));
    }
  }
  state = GT_LOAD_P(R3CarPhysics, car->car);
  spec = GT_LOAD_P(R3CarSpec, car->spec);
  record = (R3PoseRecord *) ((void *) r3_fn_00155180((const R3LeafArray4 *) ((void *) GT_LOAD_P(struct R3RaceGroup, car->group_00)), state->byte_00));
  fresh = (u32) ((u8) record->byte_75);
  index = record->word_9C;
  record->byte_75 = 1;
  flag_9c = (fresh < 1u) ? (1u) : (0u);
  flag_98 = 0u;
  if (index != (-1))
  {
    flag_98 = 1u;
    if (index < pose_a->word_00)
      flag_98 = 0u;
  }
  next_state = pose_a->bytes_04[3];
  pose_valid = 0;
  {
    current = record->byte_76;
    if ((current != next_state) && (!r3_pose_jump_too_far(current, next_state)))
    {
      record->byte_76 = (u8) next_state;
      step = state->values_10[2];
      first = state->field_690;
      second = state->field_694;
      (void) r3_fn_0013d06c(car, next_state, first, second, 0, pose_a->values_08[0], pose_a->values_08[1], step, pose_a->values_08[2]);
      cfg = r3_fn_00138780(car, 0u);
      if (cfg->byte_2C != 0u)
      {
        (void) r3_fn_0013d06c(car, 0u, first, second, 0, pose_a->values_08[0], pose_a->values_08[1], gt_fpu_add(100.0f, step), pose_a->values_08[2]);
      }
      spring = state->values_64[2];
      state->value_6CC = pose_a->values_08[3];
      state->value_6D0 = pose_a->value_18;
      pull = gt_fpu_add(gt_fpu_mul(state->values_64[0], state->value_6CC), gt_fpu_mul(state->values_64[1], state->value_6D0));
      value = gt_fpu_mul(spring, pull);
      if (0.5f <= spring)
      {
        state->value_6D4 = gt_fpu_div(gt_fpu_neg(value), gt_fpu_mul(spring, spring));
      }
      flag_9c = 1u;
      pose_valid = 1;
      state->value_6F8 = pose_a->value_1C;
      r3_fn_001527c0(car);
      r3_fn_00152b20(car);
    }
  }
  kind = (pose_a->bytes_04[0] >> 5) & 3u;
  state->coasting_5F9 = (u8) kind;
  if (kind == 1u)
    state->value_5EC = 1.0f;
  else
    state->value_5EC = 0.0f;
  leaf_00159cac_owner_store_5f8(car, (u32) (pose_a->bytes_04[0] & 0xFu));
  share = gt_fpu_div((float) (pose_a->bytes_04[1] >> 4), 15.0f);
  state->throttle_534 = share;
  state->value_530 = share;
  state->field_538 = gt_fpu_div((float) (pose_a->bytes_04[1] & 0xFu), 15.0f);
  limit = gt_fpu_mul(gt_fpu_cvt_s_w((s32) ((s8) pose_a->bytes_04[2])), kDegree);
  angle = state->value_520;
  if (angle < limit)
  {
    float shifted = gt_fpu_add(angle, kStep);
    angle = (limit < shifted) ? (limit) : (shifted);
  }
  else
    if (limit < angle)
  {
    float shifted = gt_fpu_sub(angle, kStep);
    angle = (shifted < limit) ? (limit) : (shifted);
  }
  state->value_520 = angle;
  state->value_518 = batch_0014e550_scale_clamp(angle);
  r3_fn_0014a9c0(car);
  frame.f_e0[0] = 0.0f;
  frame.f_e0[1] = 0.0f;
  {
    float squared = state->value_6C4;
    f20 = gt_fpu_mul(squared, squared);
    for (i = 0u; i < 4u; ++i)
    {
      u32 axle = i >> 1;
      wheel = r3_fn_00151300(car, i);
      slot = r3_fn_0013e68c(spec, (s32) i, (s32) wheel->kind_E9);
      frame.f_e0[axle] = gt_fpu_add(frame.f_e0[axle], gt_fpu_mul(slot->base_00, gt_fpu_add(spec->values_13D8[axle], gt_fpu_mul(f20, spec->values_1404[axle]))));
    }

  }
  for (i = 0u; i < 2u; ++i)
    frame.f_e0[2u + i] = pose_a->values_08[i];

  f22 = 0.0f;
  f21 = 0.0f;
  f23 = 0.0f;
  f24 = 0.0f;
  if (!pose_valid)
  {
    r3_fn_003458ac(pose_a->values_08[2], &frame.f_e8, &frame.f_e4);
    sine = frame.f_e4;
    cosine = frame.f_e8;
    ahead = pose_a->values_08[3];
    neg_sine = gt_fpu_neg(sine);
    side = pose_a->value_18;
    turned = gt_fpu_mul(ahead, cosine);
    turned = gt_fpu_add(turned, gt_fpu_mul(neg_sine, side));
    frame.f_e4 = neg_sine;
    turned = gt_fpu_mul(turned, r3_rows_data_004ef594);
    f22 = frame.f_e0[2];
    f21 = frame.f_e0[3];
    turned = gt_fpu_div(turned, r3_rows_data_004ef57c);
    lane = r3_rows_data_004da202;
    f21 = gt_fpu_add(f21, gt_fpu_mul(neg_sine, turned));
    f22 = gt_fpu_add(f22, gt_fpu_mul(cosine, turned));
    frame.f_e0[3] = f21;
    if ((lane != 0u) && (!(((s32) (300u * lane)) < range)))
    {
      float first_part = gt_fpu_mul(cosine, side);
      float second_part = gt_fpu_mul(sine, ahead);
      gain = gt_fpu_div(gt_fpu_mul(gt_fpu_add(second_part, first_part), r3_rows_data_004ef598), r3_rows_data_004ef580);
      f21 = gt_fpu_add(f21, gt_fpu_mul(cosine, gain));
      f22 = gt_fpu_add(f22, gt_fpu_mul(sine, gain));
      frame.f_e0[3] = f21;
      frame.f_e0[2] = f22;
    }
    else
    {
      frame.f_e0[2] = f22;
    }
  }
  else
  {
    f22 = frame.f_e0[2];
    f21 = frame.f_e0[3];
  }
  f4 = pose_a->values_08[2];
  frame.f_ec = f4;
  if (!pose_valid)
  {
    lane = r3_rows_data_004da203;
    if ((lane != 0u) && (!(((s32) (300u * lane)) < range)))
    {
      f4 = gt_fpu_add(f4, gt_fpu_div(gt_fpu_mul(r3_rows_data_004ef59c, pose_a->value_1C), r3_rows_data_004ef584));
      frame.f_ec = f4;
    }
  }
  {
    height = state->values_10[0];
    lateral = state->values_10[1];
    dx = gt_fpu_sub(f22, height);
    dy = gt_fpu_sub(f21, lateral);
    near_distance = r3_fn_00345d7c(gt_fpu_add(gt_fpu_mul(dx, dx), gt_fpu_mul(dy, dy)));
    ex = gt_fpu_sub(f21, record->value_10);
    ey = gt_fpu_sub(f22, record->value_0C);
    far_distance = r3_fn_00345d7c(gt_fpu_add(gt_fpu_mul(ey, ey), gt_fpu_mul(ex, ex)));
    direct = ((range != 0) || (near_distance <= 8.0f)) || (near_distance <= far_distance);
    selector = (pose_valid) ? (8u) : (0x08CF3570u);
    if (!direct)
    {
      step = state->values_10[2];
      first = state->field_690;
      second = state->field_694;
      (void) r3_fn_0013d06c(car, selector, first, second, 0, record->value_0C, record->value_10, step, record->value_14);
      cfg = r3_fn_00138780(car, 0u);
      if (cfg->byte_2C != 0u)
      {
        (void) r3_fn_0013d06c(car, 0u, first, second, 0, record->value_0C, record->value_10, gt_fpu_add(100.0f, step), record->value_14);
      }
      spring = state->values_64[2];
      state->value_6CC = pose_a->values_08[3];
      state->value_6D0 = pose_a->value_18;
      pull = gt_fpu_add(gt_fpu_mul(state->values_64[0], state->value_6CC), gt_fpu_mul(state->values_64[1], state->value_6D0));
      value = gt_fpu_mul(spring, pull);
      state->value_6F8 = record->value_20;
      if (0.5f <= spring)
      {
        state->value_6D4 = gt_fpu_div(gt_fpu_neg(value), gt_fpu_mul(spring, spring));
      }
      r3_fn_001527c0(car);
      r3_fn_00152b20(car);
    }
  }
  if (((s32) range) < ((s32) (300u * r3_rows_data_004da201)))
  {
    pose_valid = 0;
  }
  else
  {
    pose_valid = 0;
    group_view = (R3PoseGroupView *) ((void *) GT_LOAD_P(struct R3RaceGroup, car->group_00));
    holder = GT_LOAD_P(R3PoseHolder, group_view->holder_10);
    if ((holder == 0) || (state->byte_0D != 0u))
    {
      pose_valid = 1;
      frame.f_ec = state->value_704;
    }
    else
    {
      float direction;
      frame.point.point_x = state->values_10[0];
      frame.point.point_y = state->values_10[1];
      frame.point.point_z = gt_fpu_add(state->values_10[2], kOne);
      pose_valid = 1;
      answered = GT_LOAD_FN(GtFn_R3PoseHolderVtable_method_14, GT_LOAD_P(const R3PoseHolderVtable, holder->vtbl_00)->method_14)(holder, (u32) state->byte_00, &frame.pose_b, &frame.f_e0[4], &frame.f_e4);
      if (answered != 0u)
      {
        direction = r3_fn_00346430(gt_fpu_neg(frame.f_e0[4]), frame.f_e0[5]);
        frame.f_e8 = direction;
        difference = leaf_0013860c_angle_difference(&frame.f_e8, &state->value_704);
        if (difference < 0.0f)
          difference = gt_fpu_neg(difference);
        if (kHalfPi3 < difference)
        {
          frame.f_f0 = gt_fpu_add(frame.f_e8, kPi);
          frame.f_e8 = leaf_0013854c_angle_wrap(&frame.f_f0);
        }
        pose_valid = 1;
        frame.f_ec = frame.f_e8;
      }
    }
  }
  if (flag_9c != 0u)
  {
    state->value_6F8 = pose_a->value_1C;
    state->value_6CC = pose_a->values_08[3];
    state->value_6D0 = pose_a->value_18;
  }
  else
  {
    angle = leaf_0013860c_angle_difference(&frame.f_ec, &state->value_704);
    spring_now = state->value_6F8;
    drift = gt_fpu_sub(gt_fpu_mul(angle, r3_rows_data_004ef584), gt_fpu_mul(r3_rows_data_004ef59c, spring_now));
    lateral = spec->values_10[0];
    if (r3_rows_data_004da217 != 0u)
    {
      limit = gt_fpu_mul(gt_fpu_mul(frame.f_e0[0], lateral), gt_fpu_mul(spec->value_14C, r3_rows_data_004ef56c));
      if (limit < drift)
        drift = limit;
      else
        if (drift < gt_fpu_neg(limit))
        drift = gt_fpu_neg(limit);
    }
    f24 = gt_fpu_div(gt_fpu_mul(drift, spec->value_140), gt_fpu_mul(lateral, spec->value_68));
    if (flag_98 != 0u)
      f24 = 0.0f;
    state->value_6F8 = gt_fpu_add(spring_now, gt_fpu_mul(drift, kRate));
    r3_fn_003458ac(state->value_704, &frame.f_e8, &frame.f_e4);
    {
      float lane_x = state->value_6CC;
      float lane_y = state->value_6D0;
      float forward;
      float sideways;
      float neg_cosine;
      float dy_cos;
      float lane_a;
      float lane_b;
      float twice;
      float neg_lane;
      float lane_c;
      float dist;
      float clamp;
      sine = frame.f_e4;
      cosine = frame.f_e8;
      dx = gt_fpu_sub(f22, state->values_10[0]);
      dy = gt_fpu_sub(f21, state->values_10[1]);
      forward = gt_fpu_mul(dx, sine);
      sideways = gt_fpu_mul(dy, cosine);
      neg_cosine = gt_fpu_neg(cosine);
      dy_cos = gt_fpu_mul(dy, sine);
      f20 = gt_fpu_add(forward, sideways);
      dx = gt_fpu_mul(dx, neg_cosine);
      lane_a = gt_fpu_mul(sine, lane_x);
      lane_b = gt_fpu_mul(cosine, lane_y);
      twice = gt_fpu_add(f20, f20);
      f21 = gt_fpu_add(dx, dy_cos);
      neg_lane = gt_fpu_mul(neg_cosine, lane_x);
      lane_c = gt_fpu_mul(sine, lane_y);
      dist = r3_fn_00345d7c(gt_fpu_add(gt_fpu_mul(twice, twice), gt_fpu_mul(f21, f21)));
      f22 = gt_fpu_add(lane_a, lane_b);
      f23 = gt_fpu_add(neg_lane, lane_c);
      if (((u8) record->byte_77) == 0)
      {
        if (5.0f < dist)
          record->byte_77 = 1;
      }
      else
        if (dist < 1.0f)
      {
        record->byte_77 = 0;
      }
      clamp = r3_rows_data_004ef568;
      if (clamp < f20)
        f20 = clamp;
      else
        if (f20 < gt_fpu_neg(clamp))
        f20 = gt_fpu_neg(clamp);
      {
        float gain_lat = r3_rows_data_004ef598;
        float lateral_term = gt_fpu_mul(f22, gain_lat);
        float lateral_other = gt_fpu_mul(f20, r3_rows_data_004ef580);
        float term;
        float spring_term;
        float limit2;
        if (!pose_valid)
          term = gt_fpu_sub(lateral_other, lateral_term);
        else
          term = gt_fpu_mul(f22, gt_fpu_neg(gain_lat));
        spring_term = gt_fpu_mul(f24, r3_rows_data_004ef564);
        f6 = (flag_98 != 0u) ? (0.0f) : (gt_fpu_sub(term, spring_term));
        share = gt_fpu_div(gt_fpu_add(frame.f_e0[0], frame.f_e0[1]), spec->value_68);
        if (r3_rows_data_004da216 != 0u)
        {
          limit2 = gt_fpu_mul(share, r3_rows_data_004ef560);
          if (limit2 < f6)
            f6 = limit2;
          else
            if (f6 < gt_fpu_neg(limit2))
            f6 = gt_fpu_neg(limit2);
        }
        reach = r3_rows_data_004ef55c;
        turn = gt_fpu_mul(f6, state->value_60);
        f5 = gt_fpu_add(f22, gt_fpu_mul(f6, kRate));
        f6 = turn;
        if (reach < f21)
          heading = reach;
        else
          if (f21 < gt_fpu_neg(reach))
          heading = gt_fpu_neg(reach);
        else
          heading = f21;
        f3 = gt_fpu_sub(gt_fpu_mul(r3_rows_data_004ef57c, heading), gt_fpu_mul(f23, r3_rows_data_004ef594));
        if (pose_valid)
          f3 = 0.0f;
        if (flag_98 != 0u)
          f3 = 0.0f;
        side = gt_fpu_mul(f3, f23);
        if (0.0f < side)
        {
          if (r3_rows_data_004da214 != 0u)
          {
            limit2 = gt_fpu_mul(share, r3_rows_data_004ef558);
            if (limit2 < f3)
              f3 = limit2;
            else
              if (f3 < gt_fpu_neg(limit2))
              f3 = gt_fpu_neg(limit2);
          }
        }
        else
          if (r3_rows_data_004da215 != 0u)
        {
          limit2 = gt_fpu_mul(share, r3_rows_data_004ef554);
          if (limit2 < f3)
            f3 = limit2;
          else
            if (f3 < gt_fpu_neg(limit2))
            f3 = gt_fpu_neg(limit2);
        }
        ahead = gt_fpu_add(f23, gt_fpu_mul(f3, kRate));
        value = gt_fpu_sub(gt_fpu_mul(f5, frame.f_e4), gt_fpu_mul(frame.f_e8, ahead));
        state->value_6CC = value;
        f6 = gt_fpu_add(f6, gt_fpu_mul(f3, state->value_54));
        state->value_6D0 = gt_fpu_add(gt_fpu_mul(ahead, frame.f_e4), gt_fpu_mul(f5, frame.f_e8));
        if (f6 <= 0.0f)
        {
          state->value_6D4 = gt_fpu_add(state->value_6D4, gt_fpu_mul(f6, kRate));
        }
        state->value_6C4 = ahead;
        state->value_6C8 = f5;
      }
    }
  }
  height = pose_a->value_20;
  if (pose_valid && (state->byte_0D != 0u))
  {
    state->value_6CC = 0.0f;
    state->value_6D0 = 0.0f;
    state->value_6F8 = 0.0f;
  }
  state->value_6B4 = height;
  state->value_6B8 = pose_a->value_24;
  state->value_6A4 = gt_fpu_mul(height, spec->value_68);
  state->value_6E0 = pose_a->value_28;
  shown = pose_a->half_30;
  if (((leaf_00157bc4_is_byte11_one_or_two(&spec->gear_profile) == 0u) && (r3_fn_0013ab40(&spec->gear_profile) == 0u)) && (state->coasting_5F9 == 1u))
  {
    value = gt_fpu_mul(state->value_6C4, spec->values_2F0[state->gear_5F8]);
    state->value_590 = value;
    limit = gt_fpu_mul(gt_fpu_cvt_s_w((s32) spec->half_23E), kPiOver30);
    if (value < limit)
    {
      value = limit;
      state->value_590 = value;
    }
    state->half_58E = (s16) r3_trunc_f32(gt_fpu_div(gt_fpu_mul(value, 60.0f), kTwoPi));
    r3_fn_00145de0(car, 0u);
  }
  else
  {
    state->half_58E = (s16) shown;
    r3_fn_00145de0(car, 1u);
    value = gt_fpu_mul(state->value_594, kPiOver30);
    state->value_590 = value;
    state->half_58E = (s16) r3_trunc_f32(gt_fpu_div(gt_fpu_mul(value, 60.0f), kTwoPi));
  }
  (void) r3_fn_001451a0(car, state->throttle_534);
  dip = gt_fpu_cvt_s_w((s32) pose_a->byte_32);
  vertical = state->value_5AC;
  bob = state->value_5B0;
  bob = gt_fpu_add(bob, gt_fpu_mul(gt_fpu_sub(gt_fpu_mul(gt_fpu_sub(gt_fpu_mul(dip, kSmallStep), vertical), kTwoHundred), gt_fpu_mul(bob, kTwenty)), kRate));
  state->value_5B0 = bob;
  vertical = gt_fpu_add(vertical, gt_fpu_mul(bob, kRate));
  state->value_5AC = vertical;
  frame.f_e0[4] = gt_fpu_mul(gt_fpu_cvt_s_w((s32) pose_a->half_2C), kGravity);
  frame.f_e0[5] = gt_fpu_mul(gt_fpu_cvt_s_w((s32) pose_a->half_2E), kGravity);
  wheel_speed = gt_fpu_mul(gt_fpu_mul(gt_fpu_mul(spec->value_68, pose_a->value_24), kHalf), kHalf);
  for (i = 0u; i < 4u; ++i)
  {
    float slot_value = frame.f_e0[4u + (i >> 1)];
    wheel = r3_fn_00151300(car, i);
    wheel->value_8C = 0.0f;
    wheel->value_80 = wheel_speed;
    wheel->value_88 = gt_fpu_mul(slot_value, kHalf);
    if (pose_valid)
      wheel->byte_53 = 0u;
  }

  return gt_fpu_bits(frame.f_ec);
}

