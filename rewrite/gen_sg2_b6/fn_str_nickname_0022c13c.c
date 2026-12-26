/* GT PSP EBOOT 0x0022c13c - leaf helper */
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

s32 fn_str_nickname_0022c13c(s32 *object)
{
  GenFrame_0022c13c frame;
  u32 result;
  s32 offset;
  u32 *handle;
  u8 *handle2;
  s32 offset2;
  GenObj_sg2_b6_0022c13c_ptr3 *entry;
  s32 offset3;
  u8 *handle3;
  GT_STORE_P(frame.f_60 , frame.f_a00);
  entry = (void *) frame.f_9e0;
  GT_STORE_P(frame.f_58 , object);
  result = gen_callee_ee708e_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
  offset = gen_callee_9f62cc_0032bc48(result, entry, 0x10, 1, 1);
  if (0 < offset)
  {
    gen_callee_0f94bd_00294c1c(&frame.f_9e4, offset);
    frame.f_5c = (offset + (-1)) * 4;
    offset3 = (s32) ((u8 *) __builtin_alloca((frame.f_5c + 0x22U) & 0xfffffff0) - (u8 *) frame.f_a00);
    GT_STORE_P(frame.f_54 , (void *) ((u8 *) (((u8 *) frame.f_a00) + offset3)));
    handle2 = (u8 *) (((u8 *) frame.f_a00) + offset3);
    if ((offset + (-1)) != (-1))
    {
      offset2 = 0;
      GT_STORE_P(frame.f_54 , (void *) ((u8 *) (((u8 *) frame.f_a00) + offset3)));
      do
      {
        offset2 = offset2 + 1;
        gen_callee_5d08f7_00267a44(handle2);
        handle2 = (u8 *) (((u8 *) handle2) + 4);
      }
      while (offset != offset2);
    }
    offset3 = 0;
    handle3 = frame.f_9d0;
    handle2 = (void *) GT_LOAD_P(GenObj_sg2_b6_0022c13c_ptr3, frame.f_54);
    do
    {
      handle = gen_callee_b63ae2_00267be8(handle2, gen_str_004a87bc);
      frame.f_50 = offset3 << 2;
      gen_callee_e90c9d_00259ee8(&frame.f_9e8, 0, ((u32 *) entry)[0], ((u32 *) entry)[1]);
      if (handle != (&frame.f_9e8))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_9e8);
      }
      gen_callee_3403e7_002579ec(&frame.f_9e8);
      handle = gen_callee_b63ae2_00267be8(handle2, gen_str_004a87c4);
      gen_callee_fedb89_00381eb8(&frame.f_9f0, handle3, (u8 *) (((u8 *) frame.f_a00) + 1));
      gen_callee_90caa8_002692d4(&frame.f_9ec, &frame.f_9f0);
      if (handle != (&frame.f_9ec))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_9ec);
      }
      gen_callee_3403e7_002579ec(&frame.f_9ec);
      handle = (void *) (GT_LOAD_P(u8, frame.f_9f0) + (-0xc));
      if ((handle != gen_arru32_00570fd0) && ((offset2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_9f0) + (-4), 0xffffffff), offset2 < 1)))
      {
        gen_callee_dfb6e0_0038142c(handle, frame.f_a00);
      }
      handle = gen_callee_b63ae2_00267be8(handle2, gen_str_004a87d0);
      gen_callee_be5e01_00281b1c(&frame.f_9f4, entry->f_8);
      if (handle != (&frame.f_9f4))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_9f4);
      }
      gen_callee_3403e7_002579ec(&frame.f_9f4);
      handle = gen_callee_b63ae2_00267be8(handle2, gen_arru8_004a87d8);
      gen_callee_b0778a_00293a6c(&frame.f_9f8, entry->f_90);
      if (handle != (&frame.f_9f8))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_9f8);
      }
      gen_callee_3403e7_002579ec(&frame.f_9f8);
      handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0022c13c_1, frame.f_9e4)->f_14_ptr) + frame.f_50;
      gen_callee_0ea806_00272abc(&frame.f_9fc, handle2);
      if (handle != (&frame.f_9fc))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_9fc);
      }
      offset3 = offset3 + 1;
      gen_callee_3403e7_002579ec(&frame.f_9fc);
      handle3 = (u8 *) (((u8 *) handle3) + 0x98);
      handle2 = (u8 *) (((u8 *) handle2) + 4);
      entry = ((void *) entry) + 0x98;
    }
    while (offset != offset3);
    if (((void *) GT_LOAD_P(s32, frame.f_58)) != (&frame.f_9e4))
    {
      gen_callee_05ffee_00257ad8(GT_LOAD_P(s32, frame.f_58), GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0022c13c_1, frame.f_9e4));
    }
    entry = (GenObj_sg2_b6_0022c13c_ptr3 *) (((u8 *) ((u8 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b6_0022c13c_ptr3, frame.f_54)) + frame.f_5c))) + 4);
    if (GT_LOAD_P(GenObj_sg2_b6_0022c13c_ptr3, frame.f_54) != entry)
    {
      do
      {
        entry = ((void *) entry) + (-4);
        gen_callee_3403e7_002579ec(entry);
      }
      while (GT_LOAD_P(GenObj_sg2_b6_0022c13c_ptr3, frame.f_54) != entry);
    }
    return gen_callee_3403e7_002579ec(&frame.f_9e4);
  }
  return offset;
}
