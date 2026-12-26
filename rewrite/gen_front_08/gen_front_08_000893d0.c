/* GT PSP EBOOT 0x000893d0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000893d0(GenObj_front_08_arg0_cc111a *object, u32 value2, u16 *object3, s32 value4)
{
  GenFrame_000893d0 frame;
  u16 result;
  s32 *handle;
  GenObj_front_08_000893d0_ptr2 *entry;
  s32 kind;
  s32 offset;
  float fvalue2;
  u32 result2;
  u32 result3;
  frame.f_4c = value2;
  handle = gen_callee_3d5bf8_0009014c(GT_LOAD_P(s32, object->f_c));
  frame.f_50 = gen_callee_cd0247_000d75c4(GT_LOAD_P(GenObj_front_08_000893d0_ptr2, object->f_4));
  if (0 < value4)
  {
    offset = 0;
    do
    {
      result = *object3;
      entry = gen_callee_98e7f1_000d6788(GT_LOAD_P(GenObj_front_08_000893d0_ptr2, object->f_4), result);
      kind = *handle;
      result2 = entry->f_0;
      result3 = entry->f_4;
      if (kind == 1)
      {
        kind = (s32) (gen_callee_d9b6ea_000d72c8(GT_LOAD_P(GenObj_front_08_000893d0_ptr2, object->f_4), result));
        if (kind == 0)
        {
          kind = *handle;
        }
        else
        {
          kind = (s32) (gen_callee_630cd4_fix659e44_000d2218(frame.f_4c, 1));
          fvalue2 = gen_callee_e4d2fb_000f70c8((float) kind, frame.f_50);
          kind = (s32) gen_callee_d7a0a1_000f7144(fvalue2, gt_fpu_from_bits(result3), gt_fpu_from_bits(result2), frame.f_50);
          if (kind < 1)
          {
            kind = *handle;
          }
          else
          {
            (*(u8 *) (void *) &GT_LOAD_P(GenObj_front_08_GenObjNest_000893d0_2, GT_LOAD_P(GenObj_front_08_000893d0_ptr2, object->f_4)->f_618)->f_0) = 0;
            frame.f_60[0] = result;
            GT_LOAD_FN(GenVfn_000893d0_1, GT_LOAD_P(GenVt_000893d0_object, object->f_0)->f_70)(object, frame.f_4c, frame.f_60, 1, 0, 0);
            kind = *handle;
          }
        }
      }
      if (kind == 2)
      {
        kind = (s32) gen_callee_3833cc_fix79cf32_000d2218(frame.f_4c, 0);
        fvalue2 = gen_callee_e4d2fb_000f70c8((float) kind, frame.f_50);
        kind = (s32) gen_callee_d7a0a1_000f7144(fvalue2, gt_fpu_from_bits(result3), gt_fpu_from_bits(result2), frame.f_50);
        if (0 < kind)
        {
          result2 = entry->f_184;
          frame.f_60[0] = result;
          kind = (s32) gen_callee_e08f5e_000d72c8(GT_LOAD_P(GenObj_front_08_000893d0_ptr2, object->f_4), result);
          gen_callee_d97b19_00088228(object, entry, result2, kind);
          if (kind == 0)
          {
            GT_LOAD_FN(GenVfn_000893d0_1, GT_LOAD_P(GenVt_000893d0_object, object->f_0)->f_6c)(object, frame.f_4c, frame.f_60, 1, 0, 1);
          }
          else
          {
            gen_callee_473d0c_00089088(object, frame.f_4c, result, result2, 1);
          }
        }
      }
      offset = offset + 1;
      object3 = ((void *) object3) + 2;
    }
    while (value4 != offset);
  }
  return;
}
