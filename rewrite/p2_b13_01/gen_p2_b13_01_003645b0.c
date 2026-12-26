/* GT PSP EBOOT 0x003645b0 - leaf helper */
#include "p2_b13_01.h"
u64 gen_p2_b13_01_003645b0(u32 value, u32 value2, u32 value3, u32 value4)
{
  Frame_003645b0 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u32 word;
  s32 offset;
  u32 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  u32 op_result;
  u32 delta;
  u32 data_word;
  u32 computed;
  s32 distance;
  u32 response;
  u32 stride;
  s32 amount;
  u32 outcome;
  u32 return_value;
  u32 sum_value;
  u32 evaluation;
  u32 value_result;
  s32 state;
  u64 query_result;
  u64 api_result;
  u64 api_result_1;
  u64 api_result_2;
  s64 status;
  u64 api_result_3;
  u64 api_result_4;
  query_result = (((u64) value2) << 32) | ((u32) value);
  delta = value4 & 0x7fffffff;
  stride = value2 & 0x7fffffff;
  if ((value3 == 0) && (delta == 0))
  {
    return (((u64) gen_u64_004b26cc) << 32) | ((u32) gen_data_004b26c8);
  }
  if (((0x7ff00000 < ((s32) stride)) || (((stride == 0x7ff00000) && (value != 0)) || (0x7ff00000 < ((s32) delta)))) || ((delta == 0x7ff00000) && (value3 != 0)))
  {
    query_result = FUN_0036d328(value3, value4, value, value2);
    frame.slot_5c = (u32) (((u64) query_result) >> 0x20);
    frame.slot_60 = (u32) query_result;
    goto label_1;
  }
  if (((s32) value2) < 0)
  {
    state = 2;
    if (0x433fffff < ((s32) delta))
      goto label_2;
    if (((s32) delta) < 0x3ff00000)
    {
      state = 0;
      goto label_2;
    }
    offset = (((s32) delta) >> 0x14) + (-0x3ff);
    if (0x14 < offset)
    {
      word = value3 >> ((0x34U - offset) & 0x1f);
      if (value3 == (word << ((0x34U - offset) & 0x1f)))
      {
        state = 2 - (word & 1);
      }
      else
      {
        state = 0;
      }
      goto label_2;
    }
    state = 0;
    if (value3 == 0)
    {
      word = ((s32) delta) >> ((0x14U - offset) & 0x1f);
      if (delta == (word << ((0x14U - offset) & 0x1f)))
      {
        state = 2 - (word & 1);
      }
      goto label_3;
    }
  }
  else
  {
    state = 0;
    label_2:
    if (value3 == 0)
    {
      label_3:
      if (delta == 0x7ff00000)
      {
        if ((value == 0) && (stride == 0x3ff00000))
        {
          query_result = FUN_0036d2b0(value3, value4, value3, value4);
          frame.slot_5c = (u32) (((u64) query_result) >> 0x20);
          frame.slot_60 = (u32) query_result;
        }
        else
        {
          frame.slot_60 = value3;
          if (((s32) stride) < 0x3ff00000)
          {
            if (((s32) value4) < 0)
            {
              frame.slot_5c = value4 ^ 0x80000000;
              goto label_1;
            }
          }
          else
          {
            frame.slot_5c = value4;
            if ((-1) < ((s32) value4))
              goto label_1;
          }
          frame.slot_60 = 0;
          frame.slot_5c = 0;
        }
        goto label_1;
      }

      if (delta == 0x3ff00000)
      {
        frame.slot_60 = value;
        frame.slot_5c = value2;
        if (((s32) value4) < 0)
        {
          query_result = FUN_0036d720(gen_data_004b26c8, gen_data_004b26cc, value, value2);
          frame.slot_5c = (u32) (((u64) query_result) >> 0x20);
          frame.slot_60 = (u32) query_result;
        }
        goto label_1;
      }
      if (value4 == 0x40000000)
      {
        query_result = FUN_0036d394(value, value2, value, value2);
        frame.slot_5c = (u32) (((u64) query_result) >> 0x20);
        frame.slot_60 = (u32) query_result;
        goto label_1;
      }
      if ((value4 == 0x3fe00000) && ((-1) < ((s32) value2)))
      {
        query_result = FUN_00365ebc(value, value2);
        return query_result;
      }
    }

  }
  api_result = FUN_0036a268(value, value2);
  outcome = (u32) (((u64) api_result) >> 0x20);
  response = (u32) api_result;
  api_result_1 = ((((u64) value2) << 32) | ((u32) response)) & 0x7fffffffffffffff;
  if ((value != 0) || (((stride != 0x7ff00000) && (stride != 0)) && (stride != 0x3ff00000)))
  {
    if (!((((s32) value2) < 0) && (state == 0)))
    {
      if (((s32) delta) < 0x41e00001)
      {
        offset = 0;
        if (((s32) stride) < 0x100000)
        {
          api_result_1 = FUN_0036d394(response, outcome, gen_data_004b2708, gen_data_004b270c);
          offset = -0x35;
        }
        delta = (u32) (api_result_1 >> 0x20);
        response = (u32) api_result_1;
        offset = offset + (((s32) delta) >> 0x14);
        delta = delta & 0xfffff;
        stride = delta | 0x3ff00000;
        frame.slot_90 = offset + (-0x3ff);
        distance = 0;
        amount = 0;
        if (0x3988e < ((s32) delta))
        {
          distance = 1;
          amount = 0x40000;
          if (0xbb679 < ((s32) delta))
          {
            frame.slot_90 = offset + (-0x3fe);
            stride = stride - 0x100000;
            distance = 0;
            amount = 0;
          }
        }
        distance = distance * 8;
        return_value = *((u32 *) (((u8 *) gen_arru32_00492068) + distance));
        evaluation = *((u32 *) (((u8 *) gen_arru32_0049206c) + distance));
        query_result = FUN_0036d2b0(response, stride, return_value, evaluation);
        outcome = (u32) (((u64) query_result) >> 0x20);
        api_result = FUN_0036d328(response, stride, return_value, evaluation);
        api_result = FUN_0036d720(gen_data_004b26c8, gen_data_004b26cc, (s32) api_result, (s32) (((u64) api_result) >> 0x20));
        value_result = (u32) (((u64) api_result) >> 0x20);
        api_result_3 = FUN_0036d394((s32) query_result, outcome, (s32) api_result, value_result);
        result = (u32) (((u64) api_result_3) >> 0x20);
        sum_value = (u32) api_result_3;
        offset = (amount + ((((s32) stride) >> 1) | 0x20000000U)) + 0x80000;
        api_result_3 = FUN_0036d394(0, result, 0, offset);
        query_result = FUN_0036d2b0((s32) query_result, outcome, (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        api_result_3 = FUN_0036d2b0(0, offset, return_value, evaluation);
        api_result_3 = FUN_0036d2b0(response, stride, (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        api_result_3 = FUN_0036d394(0, result, (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        query_result = FUN_0036d2b0((s32) query_result, (s32) (((u64) query_result) >> 0x20), (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        query_result = FUN_0036d394((s32) api_result, value_result, (s32) query_result, (s32) (((u64) query_result) >> 0x20));
        value_result = (u32) (((u64) query_result) >> 0x20);
        api_result = FUN_0036d394(sum_value, result, sum_value, result);
        outcome = (u32) (((u64) api_result) >> 0x20);
        response = (u32) api_result;
        api_result = FUN_0036d394(response, outcome, response, outcome);
        api_result_3 = FUN_0036d394(response, outcome, gen_data_004b2710, gen_data_004b2714);
        api_result_3 = FUN_0036d328((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), gen_data_004b2718, gen_data_004b271c);
        api_result_3 = FUN_0036d394(response, outcome, (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        api_result_3 = FUN_0036d328((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), gen_data_004b2720, gen_data_004b2724);
        api_result_3 = FUN_0036d394(response, outcome, (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        api_result_3 = FUN_0036d328((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), gen_data_004b2728, gen_data_004b272c);
        api_result_3 = FUN_0036d394(response, outcome, (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        api_result_3 = FUN_0036d328((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), gen_data_004b2730, gen_data_004b2734);
        api_result_3 = FUN_0036d394(response, outcome, (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        api_result_3 = FUN_0036d328((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), gen_data_004b2738, gen_data_004b273c);
        api_result = FUN_0036d394((s32) api_result, (s32) (((u64) api_result) >> 0x20), (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        api_result_3 = FUN_0036d328(sum_value, result, 0, result);
        api_result_3 = FUN_0036d394((s32) query_result, value_result, (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        api_result = FUN_0036d328((s32) api_result, (s32) (((u64) api_result) >> 0x20), (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        return_value = (u32) (((u64) api_result) >> 0x20);
        api_result_3 = FUN_0036d394(0, result, 0, result);
        outcome = gen_data_004b2744;
        response = gen_data_004b2740;
        evaluation = (u32) (((u64) api_result_3) >> 0x20);
        api_result_4 = FUN_0036d328((s32) api_result_3, evaluation, gen_data_004b2740, gen_data_004b2744);
        call_result = (u32) (((u64) FUN_0036d328((s32) api_result, return_value, (s32) api_result_4, (s32) (((u64) api_result_4) >> 0x20))) >> 0x20); /* original passes v1 return high word at 0x364d18 into 0x364d20 */
        api_result_4 = FUN_0036d394(0, result, 0, call_result);
        out_value = (u32) (((u64) api_result_4) >> 0x20);
        query_result = FUN_0036d394((s32) query_result, value_result, 0, call_result);
        api_result_2 = FUN_0036d2b0(0, call_result, response, outcome);
        api_result_3 = FUN_0036d2b0((s32) api_result_2, (s32) (((u64) api_result_2) >> 0x20), (s32) api_result_3, evaluation);
        api_result = FUN_0036d2b0((s32) api_result, return_value, (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
        api_result = FUN_0036d394(sum_value, result, (s32) api_result, (s32) (((u64) api_result) >> 0x20));
        query_result = FUN_0036d328((s32) query_result, (s32) (((u64) query_result) >> 0x20), (s32) api_result, (s32) (((u64) api_result) >> 0x20));
        response = (u32) (((u64) query_result) >> 0x20);
        status_value = (u32) (((u64) FUN_0036d328((s32) api_result_4, out_value, (s32) query_result, response)) >> 0x20); /* original passes the v1 return high word */
        api_result = FUN_0036d394(0, status_value, gen_data_004b2748, gen_data_004b274c);
        outcome = (u32) (((u64) api_result) >> 0x20);
        api_result_3 = FUN_0036d394(0, status_value, gen_data_004b2750, gen_data_004b2754);
        api_result_4 = FUN_0036d2b0(0, status_value, (s32) api_result_4, out_value);
        query_result = FUN_0036d2b0((s32) query_result, response, (s32) api_result_4, (s32) (((u64) api_result_4) >> 0x20));
        query_result = FUN_0036d394((s32) query_result, (s32) (((u64) query_result) >> 0x20), gen_data_004b2758, gen_data_004b275c);
        query_result = FUN_0036d328((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), (s32) query_result, (s32) (((u64) query_result) >> 0x20));
        query_result = FUN_0036d328((s32) query_result, (s32) (((u64) query_result) >> 0x20), *((u32 *) (((u8 *) gen_arru32_00492058) + distance)), *((u32 *) (((u8 *) gen_arru32_0049205c) + distance)));
        api_result_3 = FUN_0036dce0(frame.slot_90);
        response = (u32) (((u64) api_result_3) >> 0x20);
        sum_value = *((u32 *) (((u8 *) gen_arru32_00492048) + distance));
        value_result = *((u32 *) (((u8 *) gen_arru32_0049204c) + distance));
        api_result_4 = FUN_0036d328((s32) api_result, outcome, (s32) query_result, (s32) (((u64) query_result) >> 0x20));
        api_result_4 = FUN_0036d328((s32) api_result_4, (s32) (((u64) api_result_4) >> 0x20), sum_value, value_result);
        op_result = (u32) (((u64) FUN_0036d328((s32) api_result_3, response, (s32) api_result_4, (s32) (((u64) api_result_4) >> 0x20))) >> 0x20); /* original passes the v1 return high word */
        api_result_3 = FUN_0036d2b0(0, op_result, (s32) api_result_3, response);
        api_result_3 = FUN_0036d2b0((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), sum_value, value_result);
        api_result = FUN_0036d2b0((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), (s32) api_result, outcome);
        frame.slot_74 = op_result;
        label_4:
        query_result = FUN_0036d2b0((s32) query_result, (s32) (((u64) query_result) >> 0x20), (s32) api_result, (s32) (((u64) api_result) >> 0x20));

        if ((((s32) value2) < 0) && (state == 1))
        {
          frame.slot_80 = gen_data_004b2760;
          frame.slot_7c = gen_data_004b2764;
        }
        else
        {
          frame.slot_80 = gen_data_004b26c8;
          frame.slot_7c = gen_data_004b26cc;
        }
        api_result = FUN_0036d2b0(value3, value4, 0, value4);
        api_result = FUN_0036d394(0, frame.slot_74, (s32) api_result, (s32) (((u64) api_result) >> 0x20));
        query_result = FUN_0036d394((s32) query_result, (s32) (((u64) query_result) >> 0x20), value3, value4);
        query_result = FUN_0036d328((s32) api_result, (s32) (((u64) api_result) >> 0x20), (s32) query_result, (s32) (((u64) query_result) >> 0x20));
        sum_value = (u32) (((u64) query_result) >> 0x20);
        response = (u32) query_result;
        query_result = FUN_0036d394(0, frame.slot_74, 0, value4);
        value_result = (u32) (((u64) query_result) >> 0x20);
        outcome = (u32) query_result;
        status = FUN_0036d328(response, sum_value, outcome, value_result);
        delta = (u32) (((u64) status) >> 0x20);
        if (status < 0x4090000000000000)
        {
          if ((delta & 0x7fffffff) < 0x4090cc00)
          {
            label_5:
            state = 0;

            frame.slot_8c = 0;
            if (0x3fe00000 < (delta & 0x7fffffff))
            {
              delta = delta + (0x100000 >> (((((s32) (delta & 0x7fffffff)) >> 0x14) - 0x3feU) & 0x1f));
              stride = ((delta & 0x7fffffff) >> 0x14) - 0x3ff;
              state = ((s32) ((delta & 0xfffff) | 0x100000)) >> ((0x14 - stride) & 0x1f);
              if (status < 0)
              {
                state = -state;
              }
              query_result = FUN_0036d2b0(outcome, value_result, 0, delta & (~(0xfffff >> (stride & 0x1f))));
              data_word = (u32) (((u64) FUN_0036d328(response, sum_value, (s32) query_result, (s32) (((u64) query_result) >> 0x20))) >> 0x20); /* original passes the v1 return high word */
              frame.slot_8c = state << 0x14;
              delta = data_word;
            }
            api_result = FUN_0036d394(0, delta, gen_data_004b2780, gen_data_004b2784);
            outcome = (u32) (((u64) api_result) >> 0x20);
            query_result = FUN_0036d2b0(0, delta, (s32) query_result, (s32) (((u64) query_result) >> 0x20));
            query_result = FUN_0036d2b0(response, sum_value, (s32) query_result, (s32) (((u64) query_result) >> 0x20));
            query_result = FUN_0036d394((s32) query_result, (s32) (((u64) query_result) >> 0x20), gen_data_004b2788, gen_data_004b278c);
            api_result_3 = FUN_0036d394(0, delta, gen_data_004b2790, gen_data_004b2794);
            query_result = FUN_0036d328((s32) query_result, (s32) (((u64) query_result) >> 0x20), (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
            sum_value = (u32) (((u64) query_result) >> 0x20);
            api_result_3 = FUN_0036d328((s32) api_result, outcome, (s32) query_result, sum_value);
            value_result = (u32) (((u64) api_result_3) >> 0x20);
            response = (u32) api_result_3;
            api_result = FUN_0036d2b0(response, value_result, (s32) api_result, outcome);
            query_result = FUN_0036d2b0((s32) query_result, sum_value, (s32) api_result, (s32) (((u64) api_result) >> 0x20));
            sum_value = (u32) (((u64) query_result) >> 0x20);
            api_result = FUN_0036d394(response, value_result, response, value_result);
            result = (u32) (((u64) api_result) >> 0x20);
            outcome = (u32) api_result;
            api_result = FUN_0036d394(outcome, result, gen_data_004b2798, gen_data_004b279c);
            api_result = FUN_0036d2b0((s32) api_result, (s32) (((u64) api_result) >> 0x20), gen_data_004b27a0, gen_data_004b27a4);
            api_result = FUN_0036d394(outcome, result, (s32) api_result, (s32) (((u64) api_result) >> 0x20));
            api_result = FUN_0036d328((s32) api_result, (s32) (((u64) api_result) >> 0x20), gen_data_004b27a8, gen_data_004b27ac);
            api_result = FUN_0036d394(outcome, result, (s32) api_result, (s32) (((u64) api_result) >> 0x20));
            api_result = FUN_0036d2b0((s32) api_result, (s32) (((u64) api_result) >> 0x20), gen_data_004b27b0, gen_data_004b27b4);
            api_result = FUN_0036d394(outcome, result, (s32) api_result, (s32) (((u64) api_result) >> 0x20));
            api_result = FUN_0036d328((s32) api_result, (s32) (((u64) api_result) >> 0x20), gen_data_004b27b8, gen_data_004b27bc);
            api_result = FUN_0036d394(outcome, result, (s32) api_result, (s32) (((u64) api_result) >> 0x20));
            api_result = FUN_0036d2b0(response, value_result, (s32) api_result, (s32) (((u64) api_result) >> 0x20));
            outcome = (u32) (((u64) api_result) >> 0x20);
            api_result_3 = FUN_0036d394(response, value_result, (s32) api_result, outcome);
            api_result = FUN_0036d2b0((s32) api_result, outcome, gen_data_004b27c0, gen_data_004b27c4);
            api_result = FUN_0036d720((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), (s32) api_result, (s32) (((u64) api_result) >> 0x20));
            api_result_3 = FUN_0036d394(response, value_result, (s32) query_result, sum_value);
            query_result = FUN_0036d328((s32) query_result, sum_value, (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
            query_result = FUN_0036d2b0((s32) api_result, (s32) (((u64) api_result) >> 0x20), (s32) query_result, (s32) (((u64) query_result) >> 0x20));
            query_result = FUN_0036d2b0((s32) query_result, (s32) (((u64) query_result) >> 0x20), response, value_result);
            api_result = FUN_0036d2b0(gen_data_004b26c8, gen_data_004b26cc, (s32) query_result, (s32) (((u64) query_result) >> 0x20));
            offset = (s32) (((u64) api_result) >> 0x20);
            frame.slot_8c = frame.slot_8c + offset;
            query_result = (((u64) frame.slot_8c) << 32) | ((u32) ((s32) api_result));
            if ((frame.slot_8c >> 0x14) < 1)
            {
              query_result = FUN_0036a74c((s32) api_result, offset, state);
            }
            query_result = FUN_0036d394((s32) query_result, (s32) (((u64) query_result) >> 0x20), frame.slot_80, frame.slot_7c);
            frame.slot_5c = (u32) (((u64) query_result) >> 0x20);
            frame.slot_60 = (u32) query_result;
            goto label_1;
          }
          if (status == (-0x3f6f340000000000))
          {
            api_result = FUN_0036d2b0(0, 0xc090cc00, outcome, value_result);
            state = FUN_0036dc58(response, sum_value, (s32) api_result, (s32) (((u64) api_result) >> 0x20));
            if (0 < state)
              goto label_5;
          }
          response = gen_data_004b2778;
          outcome = gen_data_004b277c;
        }
        else
        {
          if (status == 0x4090000000000000)
          {
            api_result = FUN_0036d328(response, sum_value, gen_data_004b2770, gen_data_004b2774);
            api_result_3 = FUN_0036d2b0(0, 0x40900000, outcome, value_result);
            state = FUN_0036da90((s32) api_result, (s32) (((u64) api_result) >> 0x20), (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
            if (state < 1)
              goto label_5;
          }
          response = gen_data_004b2768;
          outcome = gen_data_004b276c;
        }
        query_result = FUN_0036d394(frame.slot_80, frame.slot_7c, response, outcome);
        query_result = FUN_0036d394((s32) query_result, (s32) (((u64) query_result) >> 0x20), response, outcome);
        frame.slot_5c = (u32) (((u64) query_result) >> 0x20);
        frame.slot_60 = (u32) query_result;
        goto label_1;
      }
      if (((s32) delta) < 0x43f00001)
      {
        if (0x3feffffe < ((s32) stride))
        {
          if (((s32) stride) < 0x3ff00001)
          {
            query_result = FUN_0036d2b0(response, outcome, gen_data_004b26c8, gen_data_004b26cc);
            outcome = (u32) (((u64) query_result) >> 0x20);
            response = (u32) query_result;
            api_result = FUN_0036d394(response, outcome, gen_data_004b26d8, gen_data_004b26dc);
            sum_value = (u32) (((u64) api_result) >> 0x20);
            query_result = FUN_0036d394(response, outcome, gen_data_004b26e0, gen_data_004b26e4);
            api_result_3 = FUN_0036d394(response, outcome, response, outcome);
            api_result_4 = FUN_0036d394(response, outcome, gen_data_004b26e8, gen_data_004b26ec);
            api_result_4 = FUN_0036d328((s32) api_result_4, (s32) (((u64) api_result_4) >> 0x20), gen_data_004b26f0, gen_data_004b26f4);
            api_result_4 = FUN_0036d394(response, outcome, (s32) api_result_4, (s32) (((u64) api_result_4) >> 0x20));
            api_result_4 = FUN_0036d2b0(gen_data_004b26f8, gen_data_004b26fc, (s32) api_result_4, (s32) (((u64) api_result_4) >> 0x20));
            api_result_3 = FUN_0036d394((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), (s32) api_result_4, (s32) (((u64) api_result_4) >> 0x20));
            api_result_3 = FUN_0036d394((s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20), gen_data_004b2700, gen_data_004b2704);
            query_result = FUN_0036d328((s32) query_result, (s32) (((u64) query_result) >> 0x20), (s32) api_result_3, (s32) (((u64) api_result_3) >> 0x20));
            computed = (u32) (((u64) FUN_0036d328((s32) api_result, sum_value, (s32) query_result, (s32) (((u64) query_result) >> 0x20))) >> 0x20); /* original passes v1 return high word at 0x364ef8 into 0x364f0c */
            api_result = FUN_0036d2b0(0, computed, (s32) api_result, sum_value);
            frame.slot_74 = computed;
            goto label_4;
          }
          goto label_6;
        }
        label_7:
        frame.slot_60 = 0;

        frame.slot_5c = 0;
        if ((-1) < ((s32) value4))
          goto label_1;
      }
      else
      {
        if (((s32) stride) < 0x3ff00000)
          goto label_7;
        label_6:
        frame.slot_60 = 0;

        frame.slot_5c = 0;
        if (((s32) value4) < 1)
          goto label_1;
      }
      frame.slot_60 = gen_data_004b26d0;
      frame.slot_5c = gen_data_004b26d4;
      goto label_1;
    }
  }
  else
  {
    if (((s32) value4) < 0)
    {
      api_result = FUN_6f85_0036d720(gen_data_004b26c8, gen_data_004b26cc, value, value2);
    }
    frame.slot_5c = (u32) (((u64) api_result) >> 0x20);
    frame.slot_60 = (u32) api_result;
    if ((-1) < ((s32) value2))
      goto label_1;
    query_result = api_result;
    if (!((state == 0) && (stride == 0x3ff00000)))
    {
      if (state == 1)
      {
        frame.slot_5c = frame.slot_5c ^ 0x80000000;
      }
      goto label_1;
    }
  }
  response = (u32) (((u64) query_result) >> 0x20);
  query_result = FUN_0036d2b0((s32) query_result, response, (s32) query_result, response);
  response = (u32) (((u64) query_result) >> 0x20);
  query_result = FUN_0036d720((s32) query_result, response, (s32) query_result, response);
  frame.slot_5c = (u32) (((u64) query_result) >> 0x20);
  frame.slot_60 = (u32) query_result;
  label_1:
  return (((u64) frame.slot_5c) << 32) | ((u32) frame.slot_60);

}
