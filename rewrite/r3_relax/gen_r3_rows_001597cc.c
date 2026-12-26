/* GT PSP EBOOT 0x001597CC - update the two ackermann wheel pairs' slip accumulator. */
#include "r3_relax.h"

void gen_r3_rows_001597cc(R3CarHolder *value)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, value->car);
  R3GearProfile *profile = &GT_LOAD_P(R3CarSpec, value->spec)->gear_profile;
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, value->spec);
  float dt = r3_fn_0015149c(value);
  u32 axle;
  for (axle = 0u; axle < 2u; ++axle)
  {
    u8 mode = profile->bytes_14[axle];
    u32 state = axle << 1;
    u32 other = state ^ 1u;
    R3WheelState *first;
    R3WheelState *second;
    float diff;
    float blend;
    if (state == 0x7Eu)
      other = state;
    first = r3_fn_00151300(value, state);
    second = r3_fn_00151300(value, other);
    diff = r3_fn_00151300(value, state)->value_34 - r3_fn_00151300(value, other)->value_34;
    if (mode < 3u)
    {
      if (mode == 0u)
      {
        u32 pass;
        for (pass = 0u; pass < 2u; ++pass)
        {
          u32 which = (pass == 0u) ? (state) : (other);
          R3WheelState *wheel = r3_fn_00151300(value, which);
          R3WheelState *ref = (pass == 0u) ? (first) : (second);
          float next = r3b_add(r3b_mul(dt, r3b_mul(ref->value_9C, spec->values_330[4u + axle])), wheel->value_34);
          if (ref->value_90 != 0.0f)
          {
            if (wheel->value_34 <= 0.0f)
            {
              if (wheel->value_34 < 0.0f)
              {
                if (0.0f < next)
                  next = 0.0f;
              }
              else
              {
                next = 0.0f;
              }
            }
            else
              if (next < 0.0f)
            {
              next = 0.0f;
            }
          }
          wheel->value_34 = next;
        }

        goto next_axle;
      }
      if (mode != 1u)
      {
        blend = second->value_9C;
        goto table_common;
      }
    }
    else
    {
      if (mode < 5u)
      {
        float loss = car->values_604[axle];
        if (0.0f <= loss)
          loss = r3b_mul(loss, profile->values_1C[2u + axle]);
        else
          loss = r3b_mul(profile->values_1C[4u + axle], r3b_neg(loss));
        if (loss < profile->values_1C[axle])
          loss = profile->values_1C[axle];
        if (car->bytes_60C[axle] == 0u)
        {
          update_pair:
          if (0.0f < diff)
          {
            first->value_9C = gt_fpu_sub(first->value_9C, loss);
            second->value_9C = r3b_add(loss, second->value_9C);
          }
          else
            if (diff < 0.0f)
          {
            first->value_9C = r3b_add(loss, first->value_9C);
            second->value_9C = gt_fpu_sub(second->value_9C, loss);
          }

          blend = second->value_9C;
          goto table_common;
        }
        {
          float gap = gt_fpu_sub(first->value_9C, second->value_9C);
          float twice = r3b_add(loss, loss);
          if ((twice < gap) || (gap < r3b_neg(twice)))
          {
            car->bytes_60C[axle] = 0u;
            goto update_pair;
          }
        }
        goto table_pair;
      }
      if (mode != 5u)
      {
        blend = second->value_9C;
        goto table_common;
      }
      {
        float square = r3b_mul(diff, diff);
        float limit = profile->values_1C[axle];
        if (limit < square)
          square = limit;
        square = r3b_mul(square, profile->values_1C[2u + axle]);
        if (0.0f < diff)
        {
          first->value_9C = gt_fpu_sub(first->value_9C, square);
          blend = r3b_add(square, second->value_9C);
          second->value_9C = blend;
        }
        else
          if (diff < 0.0f)
        {
          first->value_9C = r3b_add(square, first->value_9C);
          blend = gt_fpu_sub(second->value_9C, square);
          second->value_9C = blend;
        }
        else
        {
          blend = second->value_9C;
        }
        goto table_common;
      }
    }
    table_pair:
    {
      R3WheelState *wstate;
      R3WheelState *wother;
      float table = spec->values_318[axle];
      if (profile->byte_04 != 0)
        table = spec->values_318[profile->kind_02];
      wstate = r3_fn_00151300(value, state);
      wother = r3_fn_00151300(value, other);
      table = r3b_mul(table, car->values_5FC[axle]);
      wother->value_34 = table;
      wstate->value_34 = table;
    }

    continue;
    table_common:
    blend = r3b_mul(gt_fpu_sub(first->value_9C, blend), spec->values_330[4u + axle]);
    blend = r3b_mul(dt, r3b_mul(blend, 0.5f));
    blend = r3b_add(blend, r3b_mul(diff, 0.5f));
    if (r3b_mul(diff, blend) < 0.0f)
    {
      blend = 0.0f;
      if ((mode >= 3u) && (mode < 5u))
        car->bytes_60C[axle] = 1u;
    }
    {
      float table = spec->values_318[axle];
      R3WheelState *wstate;
      R3WheelState *wother;
      if (profile->byte_04 != 0)
        table = spec->values_318[profile->kind_02];
      table = r3b_mul(table, car->values_5FC[axle]);
      wstate = r3_fn_00151300(value, state);
      wstate->value_34 = r3b_add(blend, table);
      wother = r3_fn_00151300(value, other);
      wother->value_34 = gt_fpu_sub(table, blend);
    }

    next_axle:
    ;

  }

}

