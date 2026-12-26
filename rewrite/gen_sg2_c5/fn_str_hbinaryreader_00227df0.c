/* GT PSP EBOOT 0x00227df0 - leaf helper */
#include "gen_sg2_c5.h"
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

void fn_str_hbinaryreader_00227df0(s32 *object)
{
  GenFrame_00227df0 frame;
  s32 offset;
  GenObj_sg2_c5_00227df0_tmp2 *handle;
  u32 *handle2;
  s32 offset2;
  u8 *cursor;
  void *handle3;
  u8 *handle4;
  u32 *handle5;
  GenObj_sg2_c5_00227df0_tmp2 *entry;
  GT_STORE_P(frame.f_4c , frame.f_120);
  gen_callee_bfce32_00294a70(&frame.f_f4);
  if (((void *) object) != (&frame.f_f4))
  {
    gen_callee_10fe37_fixd404c4_00257ad8(object, GT_LOAD_P(void, frame.f_f4));
  }
  handle5 = frame.f_f0;
  offset = gen_callee_028a9a_004768f0(handle5, 0x40, &frame.f_f8);
  entry = GT_LOAD_P(void, frame.f_f8);
  if ((-1) < offset)
  {
    frame.f_48 = ((s32)(__INTPTR_TYPE__) (GT_LOAD_P(void, frame.f_f8) + (-1))) * 4;
    offset = (s32) ((u8 *) __builtin_alloca((frame.f_48 + 0x22U) & 0xfffffff0) - (u8 *) frame.f_120);
    cursor = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) frame.f_120) + offset);
    handle4 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) frame.f_120) + offset);
    if (((u32)(__INTPTR_TYPE__) (GT_LOAD_P(void, frame.f_f8) + (-1))) != (-1))
    {
      handle3 = 0;
      do
      {
        handle3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + 1);
        gen_callee_5d08f7_00267a44(cursor);
        cursor = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor) + 4);
      }
      while (entry != handle3);
    }
    if (0 < ((s32) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_f8)))))
    {
      GT_STORE_P(frame.f_50 , 0);
      do
      {
        frame.f_b0 = 0x60;
        entry = gen_callee_455e7d_004768f8(*handle5, &frame.f_b0);
        if (((s32)(__INTPTR_TYPE__) entry) < 0)
        {
          cursor = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) frame.f_120) + frame.f_48))) + offset))) + 4);
          if (((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) frame.f_120) + offset)) != cursor)
          {
            do
            {
              cursor = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor) + (-4));
              gen_callee_3403e7_002579ec(cursor);
            }
            while (((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) frame.f_120) + offset)) != cursor);
          }
          goto label_1;
        }
        handle2 = gen_callee_b63ae2_00267be8(handle4, gen_arru8_004a804c);
        gen_callee_be5e01_00281b1c(&frame.f_fc, *handle5);
        if (handle2 != (&frame.f_fc))
        {
          gen_callee_a4acde_00257ad8(handle2, frame.f_fc);
        }
        gen_callee_3403e7_002579ec(&frame.f_fc);
        handle2 = gen_callee_b63ae2_00267be8(handle4, gen_arru8_004a8050);
        gen_callee_be5e01_00281b1c(&frame.f_100, (s32) frame.f_ac);
        if (handle2 != (&frame.f_100))
        {
          gen_callee_a4acde_00257ad8(handle2, frame.f_100);
        }
        gen_callee_3403e7_002579ec(&frame.f_100);
        handle2 = gen_callee_b63ae2_00267be8(handle4, gen_str_004a8058);
        gen_callee_be5e01_00281b1c(&frame.f_104, frame.f_a8);
        if (handle2 != (&frame.f_104))
        {
          gen_callee_a4acde_00257ad8(handle2, frame.f_104);
        }
        gen_callee_3403e7_002579ec(&frame.f_104);
        handle2 = gen_callee_b63ae2_00267be8(handle4, gen_str_004a8060);
        gen_callee_be5e01_00281b1c(&frame.f_108, frame.f_a4);
        if (handle2 != (&frame.f_108))
        {
          gen_callee_a4acde_00257ad8(handle2, frame.f_108);
        }
        gen_callee_3403e7_002579ec(&frame.f_108);
        handle2 = gen_callee_b63ae2_00267be8(handle4, gen_str_004a8068);
        gen_callee_be5e01_00281b1c(&frame.f_10c, frame.f_98);
        if (handle2 != (&frame.f_10c))
        {
          gen_callee_a4acde_00257ad8(handle2, frame.f_10c);
        }
        gen_callee_3403e7_002579ec(&frame.f_10c);
        handle2 = gen_callee_b63ae2_00267be8(handle4, gen_str_004a8070);
        gen_callee_be5e01_00281b1c(&frame.f_110, frame.f_94);
        if (handle2 != (&frame.f_110))
        {
          gen_callee_a4acde_00257ad8(handle2, frame.f_110);
        }
        gen_callee_3403e7_002579ec(&frame.f_110);
        handle2 = gen_callee_b63ae2_00267be8(handle4, gen_arru8_004a8078);
        gen_callee_be5e01_00281b1c(&frame.f_114, frame.f_7c);
        if (handle2 != (&frame.f_114))
        {
          gen_callee_a4acde_00257ad8(handle2, frame.f_114);
        }
        gen_callee_3403e7_002579ec(&frame.f_114);
        handle2 = gen_callee_b63ae2_00267be8(handle4, gen_arru8_004a8080);
        gen_callee_be5e01_00281b1c(&frame.f_118, frame.f_78);
        if (handle2 != (&frame.f_118))
        {
          gen_callee_a4acde_00257ad8(handle2, frame.f_118);
        }
        gen_callee_3403e7_002579ec(&frame.f_118);
        handle2 = gen_callee_b63ae2_00267be8(handle4, gen_arru8_004a8088);
        gen_callee_be5e01_00281b1c(&frame.f_11c, frame.f_74);
        if (handle2 != (&frame.f_11c))
        {
          gen_callee_a4acde_00257ad8(handle2, frame.f_11c);
        }
        gen_callee_3403e7_002579ec(&frame.f_11c);
        entry = GT_LOAD_P(void, frame.f_f4);
        if (GT_LOAD_P(void, frame.f_f4) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a8044);
        }
        gen_callee_0ea806_00272abc(frame.f_120, handle4);
        handle3 = (void *) GT_LOAD_P(void, entry->f_18_ptr);
        if (handle3 == GT_LOAD_P(void, entry->f_1c))
        {
          gen_callee_8fff3f_0038603c(((void *) entry) + 0x14, handle3, frame.f_120);
        }
        else
        {
          offset2 = 0;
          if (handle3 != 0)
          {
            gen_callee_fdebd6_00272abc(handle3, frame.f_120);
            offset2 = entry->f_18;
          }
          entry->f_18 = offset2 + 4;
        }
        gen_callee_3403e7_002579ec(frame.f_120);
        handle4 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle4) + 4);
        GT_STORE_P(frame.f_50 , GT_LOAD_P(void, frame.f_50) + 1);
        handle5 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle5) + 4);
      }
      while (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, frame.f_50))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, frame.f_f8))));
    }
    if (((void *) object) != (&frame.f_f4))
    {
      gen_callee_10fe37_fixd404c4_00257ad8(object, GT_LOAD_P(void, frame.f_f4));
    }
    cursor = ((frame.f_120 + frame.f_48) + offset) + 4;
    if ((frame.f_120 + offset) != cursor)
    {
      do
      {
        cursor = cursor + (-4);
        gen_callee_3403e7_002579ec(cursor);
      }
      while ((frame.f_120 + offset) != cursor);
    }
  }
  label_1:
  gen_callee_49808a_fix90cea0_002579ec(&frame.f_f4);

  return;
}
