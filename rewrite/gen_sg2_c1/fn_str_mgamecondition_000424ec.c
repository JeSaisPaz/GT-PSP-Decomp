/* GT PSP EBOOT 0x000424ec - leaf helper */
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

void fn_str_mgamecondition_000424ec(s32 *object, u32 value2, s32 value3, u32 value4)
{
  GenFrame_000424ec frame;
  u8 word;
  void *handle;
  u32 *cursor;
  u32 offset;
  s32 offset2;
  GenObj_sg2_c1_000424ec_tmp4 *entry;
  s32 offset3;
  GenObj_sg2_c1_000424ec_ptr2 *entry2;
  u32 *handle2;
  s32 offset4;
  if (value3 != 0)
  {
    gen_callee_4b1528_00294674(&frame.f_44, value4);
    gen_callee_f59803_000418d0(&frame.f_50, value2);
    if (frame.f_50 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498a90);
    }
    handle = gen_callee_427d09_00041798(frame.f_50);
    gen_callee_5725f3_002579ec(&frame.f_50);
    offset4 = gen_callee_b69adf_0009017c(handle);
    if (GT_LOAD_P(GenObj_sg2_c1_GenObjNest_000424ec_2, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_000424ec_1, frame.f_44)->f_14)->f_0 != 0)
    {
      gen_callee_d2b878_00294674(frame.f_40, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_000424ec_2, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_000424ec_1, frame.f_44)->f_14));
      offset2 = 0;
      while (1)
      {
        entry = (void *) GT_LOAD_P(GenObj_sg2_c1_000424ec_ptr2, frame.f_40[0]);
        if (GT_LOAD_P(GenObj_sg2_c1_000424ec_ptr2, frame.f_40[0]) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_00498b60);
        }
        offset3 = offset2 * 4;
        word = ((entry->f_18 - entry->f_14) >> 2) <= offset2;
        offset2 = offset2 + 1;
        if (word)
          break;
        entry2 = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) (((u32) GT_LOAD_P(GenObj_sg2_c1_000424ec_ptr2, frame.f_40[0])->f_14) + offset3))));
        if (entry2 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_00498a54);
          entry = 0;
        }
        else
        {
          (void) entry;
        }
        offset = GT_LOAD_FN(GenVfn_000424ec_1, GT_LOAD_P(GenVt_000424ec_ptr2, entry2->f_0)->f_3c)(entry2);
        if ((-1) < ((s32) offset))
        {
          cursor = (u32 *)(__INTPTR_TYPE__) (((((s32) offset) >> 5) * 4) + offset4);
          if (((s32) offset) < 0xf)
          {
            *cursor = (*cursor) | (1 << (offset & 0x1f));
          }
        }
      }

      gen_callee_3403e7_002579ec(frame.f_40);
    }
    gen_callee_3403e7_002579ec(&frame.f_44);
    return;
  }
  gen_callee_f59803_000418d0(&frame.f_48, value2);
  if (frame.f_48 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00498a90);
  }
  handle = gen_callee_427d09_00041798(frame.f_48);
  gen_callee_5725f3_002579ec(&frame.f_48);
  cursor = gen_callee_6d55cd_00090170(handle);
  gen_callee_0f94bd_00294c1c(frame.f_40, 2);
  offset = *cursor;
  gen_callee_0f94bd_00294c1c(&frame.f_44, ((gen_arru8_004bac60[(offset & 0xffffff) >> 0x10] + gen_arru8_004bac60[offset >> 0x18]) + gen_arru8_004bac60[offset & 0xff]) + gen_arru8_004bac60[(offset & 0xffff) >> 8]);
  offset = 0;
  offset4 = 0;
  do
  {
    if (((((s32) cursor[((s32) offset) >> 5]) >> (offset & 0x1f)) & 1U) != 0)
    {
      offset2 = offset4 * 4;
      offset4 = offset4 + 1;
      handle2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_000424ec_2, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_000424ec_1, frame.f_44)->f_14)) + (offset2 * 4));
      gen_callee_be5e01_00281b1c(&frame.f_4c, offset);
      if (handle2 != (&frame.f_4c))
      {
        gen_callee_a4acde_00257ad8(handle2, frame.f_4c);
      }
      gen_callee_3403e7_002579ec(&frame.f_4c);
    }
    do
    {
      offset = offset + 1;
      if (0xe < ((s32) offset))
      {
        if (GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_000424ec_ptr2, frame.f_40[0])->f_14_ptr) != (&frame.f_44))
        {
          gen_callee_05ffee_00257ad8(GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_000424ec_ptr2, frame.f_40[0])->f_14_ptr), GT_LOAD_P(GenObj_sg2_c1_GenObjNest_000424ec_1, frame.f_44));
        }
        if (((void *) object) != frame.f_40)
        {
          gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_c1_000424ec_ptr2, frame.f_40[0]));
        }
        gen_callee_3403e7_002579ec(&frame.f_44);
        gen_callee_3403e7_002579ec(frame.f_40);
        return;
      }
    }
    while (((s32) offset) < 0);
  }
  while (1);
}
