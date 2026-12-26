/* GT PSP EBOOT 0x0023a02c - leaf helper */
#include "gen_sg2_b6.h"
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

u32 gen_sg2_b6_0023a02c(s32 *object, void *object2)
{
  GenFrame_0023a02c frame;
  s32 state;
  u32 state2;
  s32 *handle;
  u32 result;
  u32 *handle2;
  u32 offset;
  GenObj_sg2_b6_0023a02c_ptr3 *entry;
  GT_STORE_P(frame.f_40 , object);
  gen_callee_d79b62_002398b0(&frame.f_50, object2);
  if (GT_LOAD_P(GenObj_sg2_b6_0023a02c_ptr3, frame.f_50) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_arru8_004a98cc);
    entry = 0;
  }
  else
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_0023a02c_ptr3, frame.f_50)->f_14_ptr1);
  }
  gen_callee_3403e7_002579ec(&frame.f_50);
  if (GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_2, entry->f_0) == 0)
  {
    state2 = GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_2, entry->f_4)->f_c;
    state2 = (((state2 << 0x18) | (((state2 >> 8) & 0xff) << 0x10)) | (((state2 >> 0x10) & 0xff) << 8)) | (state2 >> 0x18);
  }
  else
  {
    state2 = GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_2, entry->f_0)->f_c;
  }
  gen_callee_0f94bd_00294c1c(&frame.f_4c, state2);
  if (0 < ((s32) state2))
  {
    offset = 0;
    do
    {
      gen_callee_0f94bd_00294c1c(frame.f_48, 2);
      handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_1, frame.f_48[0])->f_14);
      if (GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_2, entry->f_0) == 0)
      {
        result = *((u32 *) ((GenObj_sg2_b6_GenObjNest_0023a02c_2 *) (((u8 *) ((GenObj_sg2_b6_GenObjNest_0023a02c_2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_2, entry->f_4)) + (offset * 0x10)))) + 0x20)));
        result = (((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18);
      }
      else
      {
        result = *((u32 *) ((GenObj_sg2_b6_GenObjNest_0023a02c_2 *) (((u8 *) ((GenObj_sg2_b6_GenObjNest_0023a02c_2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_2, entry->f_0)) + (offset * 0x10)))) + 0x10)));
      }
      gen_callee_d63559_00381eb8(&frame.f_58, result, frame.f_5f);
      gen_callee_90caa8_002692d4(&frame.f_54, &frame.f_58);
      if (handle2 != (&frame.f_54))
      {
        gen_callee_a4acde_00257ad8(handle2, frame.f_54);
      }
      gen_callee_3403e7_002579ec(&frame.f_54);
      handle2 = (void *) (GT_LOAD_P(u8, frame.f_58) + (-0xc));
      if ((handle2 != gen_arru32_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_58) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(handle2, &frame.f_60);
      }
      handle2 = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_1, frame.f_48[0])->f_14)) + 4);
      if (GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_2, entry->f_0) == 0)
      {
        result = *((u32 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_2, entry->f_4)) + (offset * 0x10) + 0x28));
        result = __builtin_bswap32(result);
      }
      else
      {
        result = *((u32 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_2, entry->f_0)) + (offset * 0x10) + 0x18));
      }
      gen_callee_b5d1dd_0027f160(&frame.f_5c, (u64) (s64) (s32) result);
      if (handle2 != (&frame.f_5c))
      {
        gen_callee_a4acde_00257ad8(handle2, frame.f_5c);
      }
      gen_callee_3403e7_002579ec(&frame.f_5c);
      handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_5, frame.f_4c)->f_14_ptr) + (offset * 4);
      if (((void *) handle) != frame.f_48)
      {
        gen_callee_05ffee_00257ad8(handle, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_1, frame.f_48[0]));
      }
      offset = offset + 1;
      gen_callee_3403e7_002579ec(frame.f_48);
    }
    while (state2 != offset);
  }
  if (((void *) GT_LOAD_P(s32, frame.f_40)) != (&frame.f_4c))
  {
    gen_callee_05ffee_00257ad8(GT_LOAD_P(s32, frame.f_40), GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0023a02c_5, frame.f_4c));
  }
  return gen_callee_3403e7_002579ec(&frame.f_4c);
}
