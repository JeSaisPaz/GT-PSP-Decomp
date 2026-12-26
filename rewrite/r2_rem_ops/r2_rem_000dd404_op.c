/* GT PSP EBOOT 0x000dd404 - leaf helper */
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
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000dd404_op(GenObj_rem_arg0_95d9cc *value)
{
  GenFrame_000dd404 frame;
  s8 state;
  GenObj_rem_000dd404_ptr *entry;
  s32 offset;
  s32 offset2;
  s32 state2;
  void *cursor;
  GenObj_rem_000dd404_tmp5 *entry2;
  s32 offset3;
  u64 result;
  u32 ref;
  cursor = (void *) GT_LOAD_P(void, value->f_65c_ptr);
  offset = gen_callee_2b338b_000d6a8c(value);
  offset3 = 0;
  if (((s32) (__INTPTR_TYPE__) offset) <= (((s32) (((u8 *) GT_LOAD_P(void, value->f_660_ptr)) - ((u8 *) cursor))) >> 4))
  {
    offset2 = 0;
    offset = 0;
    for (; ((s32) (__INTPTR_TYPE__) offset3) < ((s32) (__INTPTR_TYPE__) (gen_callee_7de2b6_000d5f80(value))); offset3 = offset3 + 1)
    {
      cursor = (void *) GT_LOAD_P(void, value->f_c0_ptr);
      entry2 = ((GenObj_rem_000dd404_tmp5 *)(void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000dd404_tmp5, value->f_77c))) + (offset)));
      gen_callee_a875ed_003304e0(((void *) value) + 0xc8);
      state2 = entry2->f_20;
      state = entry2->f_2c;
      gen_callee_bdf83c_0033057c(((void *) value) + 0xc8);
      if ((state == '\0') && (state2 != (-1)))
      {
        if ((entry2->f_30 == (-1)) && (entry2->f_34 == (-1)))
        {
          result = gen_callee_bf6ff2_0032a05c();
          entry2->f_30_u64 = result;
        }
        cursor = gen_callee_cf7804_000e4348(cursor + offset2);
        if (cursor == 0)
        {
          gen_callee_6bb695_0032a05c();
        }
        else
        {
          GT_STORE_P(frame.f_38 , (GenCode ) gen_func_000d8fd0);
          GT_STORE_P(frame.f_34 , entry2);
          gen_callee_660620_00316338(frame.f_40, ((void *) value) + 0x718, &frame.f_38);
          entry = GT_LOAD_P(GenObj_rem_000dd404_ptr, frame.f_3c);
          if (GT_LOAD_P(GenObj_rem_000dd404_ptr, frame.f_3c) == 0)
          {
            label_1:
            entry2->f_2c_u8 = 1;

          }
          else
          {
            ref = GT_LOAD_P(GenObj_rem_000dd404_ptr, frame.f_3c)->f_4;
            GT_LOAD_P(GenObj_rem_000dd404_ptr, frame.f_3c)->f_4 = ref - 1;
            if (ref == 1)
            {
              GT_LOAD_FN(GenVfn_000dd404_1, GT_LOAD_P(GenVt_000dd404_obj1, ((GenObj_rem_000dd404_obj1 *) GT_LOAD_P(GenObj_rem_000dd404_ptr, frame.f_3c))->f_0)->f_8)(GT_LOAD_P(GenObj_rem_000dd404_ptr, frame.f_3c));
              ref = entry->f_8;
              entry->f_8 = ref - 1;
              if (ref == 1)
              {
                GT_LOAD_FN(GenVfn_000dd404_1, GT_LOAD_P(GenVt_000dd404_ptr, entry->f_0)->f_c)(entry);
                goto label_1;
              }
              entry2->f_2c_u8 = 1;
            }
            else
            {
              entry2->f_2c_u8 = 1;
            }
          }
        }
      }
      offset2 = offset2 + 0x2f8;
      offset = offset + 0x38;
    }

  }
  return;
}
