/* GT PSP EBOOT 0x0001c404 - leaf helper */
#include "gen_sg2_c1.h"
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

void gen_sg2_c1_0001c404(s32 *object, s32 value2, GenObj_sg2_c1_arg2_cac4f4 *object3)
{
  GenFrame_0001c404 frame;
  GenObj_sg2_c1_0001c404_tmp *entry;
  s32 offset;
  s32 state;
  s32 word;
  GenObj_sg2_c1_0001c404_ptr *entry2;
  GenObj_sg2_c1_0001c404_ptr2 *entry3;
  u8 *handle;
  u32 result;
  u8 *handle2;
  if (2 < value2)
  {
    entry3 = GT_LOAD_P(GenObj_sg2_c1_0001c404_ptr2, object3->f_0);
    if (entry3 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00495294);
      entry = 0;
    }
    else
    {
      (void) entry;
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_0001c404_1, GT_LOAD_P(GenVt_0001c404_ptr2, entry3->f_0)->f_54)(entry3));
    entry = gen_callee_50f882_0001bc44(gt_fpu_from_bits(result));
    if (entry != 0)
    {
      entry3 = GT_LOAD_P(GenObj_sg2_c1_0001c404_ptr2, object3->f_4);
      if (entry3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00495294);
        offset = 0;
      }
      else
      {
        (void) offset;
      }
      offset = GT_LOAD_FN(GenVfn_0001c404_2, GT_LOAD_P(GenVt_0001c404_ptr2, entry3->f_0)->f_3c)(entry3);
      entry3 = GT_LOAD_P(GenObj_sg2_c1_0001c404_ptr2, object3->f_8);
      if (entry3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00495294);
      }
      state = GT_LOAD_FN(GenVfn_0001c404_2, GT_LOAD_P(GenVt_0001c404_ptr2, entry3->f_0)->f_3c)(entry3);
      gen_callee_0f94bd_00294c1c(frame.f_3c, state);
      offset = offset + entry->f_c;
      if (offset < 0)
      {
        offset = 0;
      }
      if (((s32) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_004dead0)))) <= ((s32) (((u32) offset))))
      {
        offset = (s32)(__INTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_004dead0) + (-1));
      }
      if (0 < state)
      {
        entry = 0;
        do
        {
          handle2 = ((void *) entry) + offset;
          word = (s32)(__INTPTR_TYPE__) handle2;
          if (((s32) (__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_004dead0)) <= ((s32) (__INTPTR_TYPE__) (((void *) entry) + offset)))
          {
            word = (s32)(__INTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_004dead0) + (-1));
          }
          entry2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_004deacc)) + (word * 0x10));
          handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0001c404_1, frame.f_3c[0])->f_14_ptr) + (((s32)(__INTPTR_TYPE__) entry) * 4);
          gen_callee_e06574_00259ee8(&frame.f_40, GT_LOAD_P(void, gen_ptr_004deacc), entry2->f_0, entry2->f_4);
          entry = ((void *) entry) + 1;
          if (((void *) handle) != (&frame.f_40))
          {
            gen_callee_a4acde_00257ad8(handle, frame.f_40);
          }
          gen_callee_3403e7_002579ec(&frame.f_40);
        }
        while (((u32) state) != ((u32)(__INTPTR_TYPE__) entry));
      }
      if (((void *) object) != frame.f_3c)
      {
        gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0001c404_1, frame.f_3c[0]));
      }
      gen_callee_3403e7_002579ec(frame.f_3c);
    }
  }
  return;
}
