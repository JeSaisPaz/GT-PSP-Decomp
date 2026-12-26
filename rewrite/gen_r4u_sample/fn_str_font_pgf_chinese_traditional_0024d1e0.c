/* GT PSP EBOOT 0x0024d1e0 - leaf helper */
#include "gen_r4u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_font_pgf_chinese_traditional_0024d1e0(GenObj_r4u_sample_arg0_08a1c6 *object, u32 value2)
{
  GenFrame_0024d1e0 frame;
  u8 word;
  s8 offset;
  void *handle;
  u32 result;
  u32 word2;
  void *handle2;
  u32 offset2;
  gen_callee_00332018(frame.f_1dc, 0, 0xa8);
  gen_callee_003304e0(gen_arru8_004f2d34);
  if (gen_data_00565524 == 0xb)
  {
    handle = gen_callee_00476c90(value2, gen_str_004ab38c, 0, frame.f_1f0);
    GT_STORE_P(object->f_0 , handle);
    if (frame.f_1f0[0] != 0)
    {
      GT_STORE_P(object->f_0 , 0);
    }
    handle = GT_LOAD_P(void, object->f_0);
  }
  else
  {
    handle = GT_LOAD_P(void, object->f_0);
  }
  if (handle == 0)
  {
    frame.f_1c2 = 1;
    frame.f_1c8 = 0;
    frame.f_1c6 = 0;
    result = gen_callee_00476c70(value2, frame.f_1dc, frame.f_1f0);
    if (frame.f_1f0[0] != 0)
      goto label_1;
    handle = gen_callee_00476ca0(value2, result, 0, frame.f_1f0);
    GT_STORE_P(object->f_0 , handle);
    if (frame.f_1f0[0] != 0)
      goto label_1;
  }
  frame.f_1c2 = 3;
  frame.f_1c8 = 0;
  frame.f_1c6 = 0;
  result = gen_callee_00476c70(value2, frame.f_1dc, frame.f_1f0);
  if (frame.f_1f0[0] == 0)
  {
    handle = gen_callee_00476ca0(value2, result, 0, frame.f_1f0);
    GT_STORE_P(object->f_4 , handle);
    if ((frame.f_1f0[0] == 0) && (((handle2 = GT_LOAD_P(void, object->f_0), (GT_LOAD_P(void, object->f_0) == 0) && ((handle2 = handle, handle == 0)))) || ((frame.f_1f0[0] = gen_callee_00476c78(handle2, frame.f_134), frame.f_1f0[0] == 0))))
    {
      gen_callee_0033057c(gen_arru8_004f2d34);
      frame.f_1f0[0] = gen_callee_00476cb8(value2, 5);
      if (frame.f_1f0[0] != 0)
      {
        return;
      }
      object->f_9 = frame.f_e2;
      object->f_8_u8 = frame.f_e4;
      object->f_a = ((s8) ((s32) frame.f_104)) + '\x01';
      offset = ((s8) ((s32) (-frame.f_100))) + '\x01';
      object->f_b = offset;
      object->f_15 = frame.f_e2 - offset;
      object->f_14 = 0;
      object->f_16 = (s8) object->f_8;
      object->f_18 = frame.f_114;
      object->f_17 = object->f_9_u8;
      object->f_1a = 0;
      offset2 = (u32) object->f_8_u8;
      if ((object->f_8_u8 & 3) == 0)
      {
        word = object->f_9_u8;
      }
      else
      {
        do
        {
          word2 = offset2 + 1;
          offset2 = word2 & 0xff;
        }
        while ((word2 & 3) != 0);
        object->f_8_s8 = (s8) word2;
        word = object->f_9_u8;
      }
      offset2 = (((offset2 >> 1) * ((u32) word)) + 0xf) & 0xfff0;
      object->f_1e = (s16) offset2;
      handle = gen_callee_00331840(0x10, offset2 * object->f_1c_u16);
      GT_STORE_P(object->f_c , handle);
      if (handle == 0)
      {
        return;
      }
      handle = gen_callee_00331840(0x10, ((u32) object->f_1c_u16) << 1);
      GT_STORE_P(object->f_10 , handle);
      if (handle == 0)
      {
        return;
      }
      gen_callee2_00332018(handle, 0, ((u32) object->f_1c_u16) << 1);
      object->f_20 = 0;
      object->f_24 = object->f_1c_u16 - 1;
      handle = gen_callee2_00331840(0x10, gt_ptr_from_u32(object->f_1c_u16));
      GT_STORE_P(object->f_28 , handle);
      if (handle == 0)
      {
        return;
      }
      gen_callee2_00332018(handle, 1, (s16) object->f_1c);
      frame.f_1f0[2] = 0x4000;
      GT_STORE_P(frame.f_1e4 , (void *) gen_func_0024d76c);
      frame.f_1f0[1] = 0;
      GT_STORE_P(frame.f_1e0 , object);
      result = gen_callee_0032a314(1, 0);
      result = gen_callee_0032a134(result);
      handle = gen_callee_0032a7dc((s32 *) &frame.f_1e4, frame.f_1f0 + 1, result);
      GT_STORE_P(object->f_2c , handle);
      gen_callee_0032a214(handle);
      return;
    }
  }
  label_1:
  gen_callee2_0033057c(gen_arru8_004f2d34);

  return;
}
