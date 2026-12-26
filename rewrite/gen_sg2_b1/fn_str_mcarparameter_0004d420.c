/* GT PSP EBOOT 0x0004d420 - leaf helper */
#include "gen_sg2_b1.h"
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

u32 fn_str_mcarparameter_0004d420(s32 *object, void *object2)
{
  GenFrame_0004d420 frame;
  s16 word;
  void *handle;
  s32 *handle2;
  s32 offset;
  u32 *handle3;
  u8 *handle4;
  u8 *cursor;
  s16 *cursor2;
  GT_STORE_P(frame.f_40 , object);
  gen_callee_cc26a2_000507c4(&frame.f_a0, object2);
  if (frame.f_a0 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004993bc);
  }
  handle = gen_callee_c5c541_00050678(frame.f_a0);
  gen_callee_5725f3_002579ec(&frame.f_a0);
  gen_callee_b08b9d_000a1c18(handle, &frame.f_8c);
  gen_callee_0f94bd_00294c1c(&frame.f_9c, 0xc);
  gen_callee_0f94bd_00294c1c(&frame.f_98, 0xc);
  gen_callee_0f94bd_00294c1c(&frame.f_94, 0xc);
  cursor = 0;
  cursor2 = frame.f_58;
  do
  {
    offset = GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_1, frame.f_9c)->f_14;
    gen_callee_be5e01_00281b1c(&frame.f_a4, (s32) cursor2[-0x18]);
    handle3 = (void *) (offset + cursor);
    if (handle3 != (&frame.f_a4))
    {
      gen_callee_a4acde_00257ad8(handle3, frame.f_a4);
    }
    gen_callee_3403e7_002579ec(&frame.f_a4);
    offset = GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_1, frame.f_98)->f_14;
    gen_callee_be5e01_00281b1c(&frame.f_a8, (s32) cursor2[-0xc]);
    handle3 = (void *) (offset + cursor);
    if (handle3 != (&frame.f_a8))
    {
      gen_callee_a4acde_00257ad8(handle3, frame.f_a8);
    }
    gen_callee_3403e7_002579ec(&frame.f_a8);
    word = *cursor2;
    offset = GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_1, frame.f_94)->f_14;
    cursor2 = (s16 *) (((u8 *) cursor2) + 2);
    gen_callee_be5e01_00281b1c(&frame.f_ac, (s32) word);
    handle3 = (void *) (offset + cursor);
    cursor = cursor + 4;
    if (handle3 != (&frame.f_ac))
    {
      gen_callee_a4acde_00257ad8(handle3, frame.f_ac);
    }
    gen_callee_3403e7_002579ec(&frame.f_ac);
  }
  while (cursor != ((void *) 0x30));
  gen_callee_0f94bd_00294c1c(&frame.f_90, 4);
  handle4 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_4, frame.f_90)->f_14);
  gen_callee_be5e01_00281b1c(&frame.f_b0, frame.f_8c);
  if (((void *) handle4) != (&frame.f_b0))
  {
    gen_callee_a4acde_00257ad8(handle4, frame.f_b0);
  }
  gen_callee_3403e7_002579ec(&frame.f_b0);
  handle2 = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_4, frame.f_90)->f_14)) + 4);
  if (((void *) handle2) == (&frame.f_9c))
  {
    cursor = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_4, frame.f_90)->f_14);
  }
  else
  {
    gen_callee_05ffee_00257ad8(handle2, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_1, frame.f_9c));
    cursor = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_4, frame.f_90)->f_14);
  }
  if (((void *) (cursor + 8)) == (&frame.f_98))
  {
    cursor = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_4, frame.f_90)->f_14);
  }
  else
  {
    gen_callee_05ffee_00257ad8((void *) (cursor + 8), GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_1, frame.f_98));
    cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) ((GenObj_sg2_b1_GenObjNest_0004d420_4 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_4, frame.f_90)) + 0x14))));
  }
  if (((void *) (cursor + 0xc)) != (&frame.f_94))
  {
    gen_callee_05ffee_00257ad8((void *) (cursor + 0xc), GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_1, frame.f_94));
  }
  if (((void *) GT_LOAD_P(s32, frame.f_40)) != (&frame.f_90))
  {
    gen_callee_05ffee_00257ad8(GT_LOAD_P(s32, frame.f_40), GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0004d420_4, frame.f_90));
  }
  gen_callee_3403e7_002579ec(&frame.f_90);
  gen_callee_3403e7_002579ec(&frame.f_94);
  gen_callee_3403e7_002579ec(&frame.f_98);
  return gen_callee_3403e7_002579ec(&frame.f_9c);
}
