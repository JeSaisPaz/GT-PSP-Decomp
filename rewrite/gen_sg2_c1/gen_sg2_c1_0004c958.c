/* GT PSP EBOOT 0x0004c958 - leaf helper */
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

u32 gen_sg2_c1_0004c958(s32 *object, u32 value2, u32 value3, GenObj_sg2_c1_arg3_acb3b0 *object4)
{
  GenFrame_0004c958 frame;
  u16 result;
  u32 result2;
  GenObj_sg2_c1_0004c958_ptr *entry;
  u32 *handle;
  u8 *handle2;
  void *cursor;
  u8 *cursor2;
  (void) value2;
  (void) value3;
  entry = GT_LOAD_P(GenObj_sg2_c1_0004c958_ptr, object4->f_0);
  GT_STORE_P(frame.f_40 , object);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00499394);
  }
  result2 = GT_LOAD_FN(GenVfn_0004c958_1, GT_LOAD_P(GenVt_0004c958_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_297b82_00294674(&frame.f_98, ((void *) object4) + 4);
  frame.f_88 = 0;
  cursor2 = 0;
  do
  {
    entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) cursor2) * 2) + GT_LOAD_P(GenObj_sg2_c1_0004c958_ptr, frame.f_98)->f_14))));
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499394);
    }
    result = GT_LOAD_FN(GenVfn_0004c958_1, GT_LOAD_P(GenVt_0004c958_ptr, entry->f_0)->f_3c)(entry);
    cursor = cursor2 + 2;
    *((u16 *) (((s32)(__INTPTR_TYPE__) frame.f_86) + cursor2)) = result;
    cursor2 = cursor;
  }
  while (cursor != ((void *) 0x16));
  gen_callee_06b2a4_00145730(result2, &frame.f_88, frame.f_70, frame.f_58);
  gen_callee_0f94bd_00294c1c(&frame.f_94, 0xc);
  gen_callee_0f94bd_00294c1c(&frame.f_90, 0xc);
  cursor2 = 0;
  do
  {
    handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004c958_1, frame.f_94)->f_14_ptr) + (((s32)(__INTPTR_TYPE__) cursor2) * 2);
    gen_callee_be5e01_00281b1c(&frame.f_9c, (s32) (*((s16 *) (((s32)(__INTPTR_TYPE__) frame.f_6e) + cursor2))));
    if (handle != (&frame.f_9c))
    {
      gen_callee_a4acde_00257ad8(handle, frame.f_9c);
    }
    gen_callee_3403e7_002579ec(&frame.f_9c);
    cursor = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004c958_1, frame.f_90)->f_14_ptr);
    gen_callee_be5e01_00281b1c(&frame.f_a0, (s32) (*((s16 *) (((s32)(__INTPTR_TYPE__) frame.f_56) + cursor2))));
    handle2 = cursor + (((s32)(__INTPTR_TYPE__) cursor2) * 2);
    cursor2 = cursor2 + 2;
    if (((void *) handle2) != (&frame.f_a0))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_a0);
    }
    gen_callee_3403e7_002579ec(&frame.f_a0);
  }
  while (cursor2 != ((void *) 0x16));
  gen_callee_0f94bd_00294c1c(&frame.f_8c, 2);
  if (GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004c958_4, frame.f_8c)->f_14) == (&frame.f_94))
  {
    cursor2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004c958_4, frame.f_8c)->f_14);
  }
  else
  {
    gen_callee_05ffee_00257ad8(GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004c958_4, frame.f_8c)->f_14), GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004c958_1, frame.f_94));
    cursor2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004c958_4, frame.f_8c)->f_14);
  }
  if (((void *) (cursor2 + 4)) != (&frame.f_90))
  {
    gen_callee_05ffee_00257ad8((void *) (cursor2 + 4), GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004c958_1, frame.f_90));
  }
  if (((void *) GT_LOAD_P(s32, frame.f_40)) != (&frame.f_8c))
  {
    gen_callee_05ffee_00257ad8(GT_LOAD_P(s32, frame.f_40), GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0004c958_4, frame.f_8c));
  }
  gen_callee_3403e7_002579ec(&frame.f_8c);
  gen_callee_3403e7_002579ec(&frame.f_90);
  gen_callee_3403e7_002579ec(&frame.f_94);
  return gen_callee_3403e7_002579ec(&frame.f_98);
}
