/* GT PSP EBOOT 0x000daa1c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r2_rem_000daa1c_op(GenObj_rem_arg0_b0bcbe *value, u32 value2, u32 value3, GenObj_rem_arg3_9d3597 *value4)
{
  GenFrame_000daa1c frame;
  s32 state;
  GenObj_rem_000daa1c_tmp2 *entry;
  GenObj_rem_000daa1c_tmp3 *entry2;
  GenFp_000daa1c_ptr state2;
  s32 state3;
  s32 offset;
  state2 = GT_LOAD_FN(GenFp_000daa1c_ptr, value->f_118);
  if (state2 == 0)
  {
    return 0;
  }
  state = gen_callee_f3cee1_000d64c8(value, 0);
  frame.f_48 = value2;
  frame.f_44 = value3;
  if (state == 0)
  {
    frame.f_4c = value->f_124;
  }
  else
  {
    state = gen_callee_7de2b6_000d5f80(value);
    if (((s32) (__INTPTR_TYPE__) (gen_callee_d3e426_000d6168(value))) < ((s32) (__INTPTR_TYPE__) state))
    {
      state = gen_callee_051f17_000da9cc(value);
      entry = (GenObj_rem_000daa1c_tmp2 *) (void *) ((char *) value + 4);
      if (state == 0)
      {
        state = gen_callee_f73e4b_000d0c9c(entry);
        if (state == 0)
        {
          state = gen_callee_f5a4e9_000da5f4(value);
          if (state != (-1))
          {
            entry2 = gen_callee_92f128_000d0d9c(entry);
            state3 = -1;
            if ((entry2 != 0) && (state == 0))
            {
              state3 = gen_callee_f5a4e9_000da5f4(value);
            }
            frame.f_4c = value->f_124;
            offset = state * 0x2f8;
            frame.f_50 = 0;
            frame.f_3c = 0;
            frame.f_38 = 0;
            frame.f_40 = state3;
            gen_callee_158c4a_000e3e94(value->f_c0 + offset, value2, value3);
            entry2 = (GenObj_rem_000daa1c_tmp3 *) (void *) ((char *) GT_LOAD_P(void, value->f_c0_ptr) + offset);
            entry2->f_13 = 0;
            entry2->f_1fc = state3;
            if (value4 != 0)
            {
              gen_callee_97b543_000e4a24(offset + value->f_c0, value4->f_10);
            }
            if (state3 != (-1))
            {
              entry2 = (GenObj_rem_000daa1c_tmp3 *) (void *) ((char *) GT_LOAD_P(void, value->f_c0_ptr) + state3 * 0x2f8);
              entry2->f_1fc_u32 = 0xfffffffe;
              entry2->f_13 = 0;
            }
            entry = gen_callee_92f128_000d0d9c(entry);
            if (entry == 0)
            {
              state2 = GT_LOAD_FN(GenFp_000daa1c_ptr, value->f_118);
            }
            else
              if (state == 2)
            {
              entry = (void *) GT_LOAD_P(void, value->f_c0_ptr);
              entry->f_7ec = 0xfffffffd;
              entry->f_603 = 0;
              state2 = GT_LOAD_FN(GenFp_000daa1c_ptr, value->f_118);
            }
            else
            {
              state2 = GT_LOAD_FN(GenFp_000daa1c_ptr, value->f_118);
            }
            (*state2)(state, &frame.f_50);
            return 1;
          }
          state2 = GT_LOAD_FN(GenFp_000daa1c_ptr, value->f_118);
        }
        else
        {
          state2 = GT_LOAD_FN(GenFp_000daa1c_ptr, value->f_118);
        }
      }
      else
      {
        state = gen_callee_da7554_000e1e60(GT_LOAD_P(s32, value->f_640), value2, value3, value4);
        if (state != 0)
        {
          return 1;
        }
        state2 = GT_LOAD_FN(GenFp_000daa1c_ptr, value->f_118);
      }
      frame.f_4c = value->f_124;
    }
    else
    {
      frame.f_4c = value->f_124;
    }
  }
  frame.f_40 = 0xffffffff;
  frame.f_50 = 0;
  frame.f_3c = 0;
  frame.f_38 = 0;
  (*state2)(0xffffffff, &frame.f_50);
  return 0;
}
