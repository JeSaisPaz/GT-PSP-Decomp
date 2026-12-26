/* GT PSP EBOOT 0x00227a74 - leaf helper */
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

u32 fn_str_groupname_00227a74(s32 *object)
{
  GenFrame_00227a74 frame;
  s32 offset;
  u32 *handle;
  void *handle2;
  s32 offset2;
  u8 *handle3;
  GenObj_sg2_c5_00227a74_tmp4 *entry;
  u32 *handle4;
  s32 offset3;
  GT_STORE_P(frame.f_48 , &frame.f_70);
  GT_STORE_P(frame.f_4c , object);
  gen_callee_bfce32_00294a70(frame.f_58);
  handle4 = frame.f_300;
  offset = gen_callee_c8e61e_0032dfac(gen_arru8_00565170, frame.f_300, 0x20);
  if (offset < 1)
  {
    if (GT_LOAD_P(s32, frame.f_4c) != frame.f_58)
    {
      gen_callee_443aaf_00257ad8(GT_LOAD_P(s32, frame.f_4c), frame.f_58[0]);
    }
  }
  else
  {
    frame.f_50 = (offset + (-1)) * 4;
    offset3 = (s32) ((u8 *) __builtin_alloca((frame.f_50 + 0x22U) & 0xfffffff0) - (u8 *) frame.f_300);
    GT_STORE_P(frame.f_44 , (u8 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) frame.f_300) + offset3));
    handle3 = (u8 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) frame.f_300) + offset3);
    if ((offset + (-1)) != (-1))
    {
      entry = 0;
      GT_STORE_P(frame.f_44 , (u8 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) frame.f_300) + offset3));
      do
      {
        entry = ((void *) entry) + 1;
        gen_callee_5d08f7_00267a44(handle3);
        handle3 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + 4);
      }
      while (((u32) offset) != ((u32)(__INTPTR_TYPE__) entry));
    }
    offset3 = 0;
    handle3 = GT_LOAD_P(u8, frame.f_44);
    do
    {
      handle = gen_callee_b63ae2_00267be8(handle3, gen_str_004a8004);
      gen_callee_be5e01_00281b1c(&frame.f_5c, *handle4);
      if (handle != (&frame.f_5c))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_5c);
      }
      gen_callee_3403e7_002579ec(&frame.f_5c);
      handle = gen_callee_b63ae2_00267be8(handle3, gen_str_004a800c);
      gen_callee_fedb89_00381eb8(&frame.f_64, (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle4) + 4), frame.f_6f);
      gen_callee_90caa8_002692d4(&frame.f_60, &frame.f_64);
      if (handle != (&frame.f_60))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_60);
      }
      gen_callee_3403e7_002579ec(&frame.f_60);
      handle = (void *) (((GenObj_sg2_c5_00227a74_tmp4 *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00227a74_tmp4, frame.f_64) + (-0xc))));
      if ((handle != gen_arru32_00570fd0) && ((entry = gen_callee_4bdea5_0035c804(((GenObj_sg2_c5_00227a74_tmp4 *) ((void *) GT_LOAD_P(GenObj_sg2_c5_00227a74_tmp4, frame.f_64) + (-4))), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry) < 1)))
      {
        gen_callee_dfb6e0_0038142c(handle, &frame.f_70);
      }
      handle = gen_callee_b63ae2_00267be8(handle3, gen_str_004a8018);
      gen_callee_bf8b5e_002910d0(&frame.f_68, (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle4) + 12), 6, 0x10);
      if (handle != (&frame.f_68))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_68);
      }
      gen_callee_3403e7_002579ec(&frame.f_68);
      entry = (GenObj_sg2_c5_00227a74_tmp4 *)(__INTPTR_TYPE__) frame.f_58[0];
      if (frame.f_58[0] == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8044);
      }
      gen_callee_0ea806_00272abc(frame.f_6c, handle3);
      handle2 = (void *) GT_LOAD_P(void, entry->f_18_ptr);
      if (handle2 == GT_LOAD_P(void, entry->f_1c))
      {
        gen_callee_b5588e_0038603c(((void *) entry) + 0x14, GT_LOAD_P(void, entry->f_18_ptr), frame.f_6c);
      }
      else
      {
        offset2 = 0;
        if (handle2 != 0)
        {
          gen_callee_fdebd6_00272abc(handle2, frame.f_6c);
          offset2 = entry->f_18;
        }
        entry->f_18 = offset2 + 4;
      }
      offset3 = offset3 + 1;
      gen_callee_3403e7_002579ec(frame.f_6c);
      handle4 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle4) + 20);
      handle3 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + 4);
    }
    while (offset != offset3);
    if (GT_LOAD_P(s32, frame.f_4c) != frame.f_58)
    {
      gen_callee_443aaf_00257ad8(GT_LOAD_P(s32, frame.f_4c), frame.f_58[0]);
    }
    handle3 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(u8, frame.f_44)) + frame.f_50))) + 4);
    if (GT_LOAD_P(u8, frame.f_44) != handle3)
    {
      do
      {
        handle3 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + (-4));
        gen_callee_3403e7_002579ec(handle3);
      }
      while (GT_LOAD_P(u8, frame.f_44) != handle3);
    }
  }
  return gen_callee_5725f3_002579ec(frame.f_58);
}
