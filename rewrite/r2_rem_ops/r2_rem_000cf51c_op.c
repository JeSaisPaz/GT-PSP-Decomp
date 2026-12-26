/* GT PSP EBOOT 0x000cf51c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_rem_arg0_bbc5e5 *r2_rem_000cf51c_op(GenObj_rem_arg0_bbc5e5 *object, u32 *object2, GenObj_rem_arg2_c76783 *object3, GenObj_rem_arg2_c76783 *object4)
{
  GenFrame_000cf51c frame;
  s16 word;
  u8 word2;
  s32 state;
  u32 result;
  GenObj_rem_000cf51c_fval *entry;
  GenObj_rem_000cf51c_fval2 *entry2;
  s16 *handle;
  float *handle2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  handle2 = &object->f_c;
  object->f_0 = 0.0f;
  object->f_4 = 0.0f;
  object->f_8 = 0.0f;
  object->f_c = 0.0f;
  object->f_10 = 0.0f;
  object->f_14 = 0.0f;
  object->f_2c = 0;
  state = gen_callee_86db72_000d75c4(*object2);
  if (state != 0)
  {
    frame.f_d8 = object3->f_8;
    frame.f_e0 = object3->f_0;
    frame.f_dc = object3->f_4;
    frame.f_7c = 0xffffffff;
    frame.f_80 = 0;
    gen_callee_86a942_00346a34(&frame.f_e0, &frame.f_e0, object4);
    frame.f_d4 = frame.f_e0;
    frame.f_d0 = frame.f_dc;
    frame.f_cc = frame.f_d8;
    gen_callee_32a1c0_003465e8(GenBitsF32((u32) 0x3f000000), &frame.f_d4);
    frame.f_d0 = GenAddF(frame.f_d0, 2.0f);
    result = gen_callee_86db72_000d75c4(*object2);
    state = gen_callee_bf0ede_000f6b84(result, frame.f_b0, &frame.f_d4);
    if (state != 0)
    {
      result = gen_callee_86db72_000d75c4(*object2);
      gen_callee_dcf5b3_000f6d1c(&frame.f_70, result, &frame.f_80);
      GT_STORE_P(frame.f_60 , &object->f_18);
      GT_STORE_P(frame.f_c8 , GT_LOAD_P(void, frame.f_70));
      GT_STORE_P(frame.f_c4 , GT_LOAD_P(s16, frame.f_6c));
      GT_STORE_P(frame.f_c0 , GT_LOAD_P(s16, frame.f_68));
      handle = GT_LOAD_P(s16, frame.f_6c);
      do
      {
        word2 = handle < GT_LOAD_P(s16, frame.f_68);
        while (1)
        {
          if (!word2)
          {
            return object;
          }
          if (GT_LOAD_P(void, frame.f_70) == 0)
          {
            return object;
          }
          word = *handle;
          handle = ((void *) handle) + 2;
          entry2 = (GenObj_rem_000cf51c_fval2 *) (void *) (((u8 *) GT_LOAD_P(void, frame.f_70)) + (word * 0x10));
          entry = ((void *) entry2) + 0x10;
          if (entry2->f_c < 0)
          {
            entry = ((void *) entry) + ((entry2->f_c * 4) * 4);
          }
          frame.f_108 = GenSubF(object4->f_0, object3->f_0);
          frame.f_104 = GenSubF(object4->f_8, object3->f_8);
          frame.f_100 = GenSubF(entry->f_0, entry2->f_0);
          frame.f_fc = GenSubF(entry->f_8, entry2->f_8);
          fvalue = (float) gen_callee_561545_00346bec(&frame.f_108, &frame.f_100);
          if (fvalue == 0.0f)
            break;
          frame.f_110 = GenSubF(entry2->f_0, object3->f_0);
          frame.f_10c = GenSubF(entry2->f_8, object3->f_8);
          fvalue2 = (float) gen_callee_561545_00346bec(&frame.f_110, &frame.f_108);
          fvalue3 = (float) gen_callee_561545_00346bec(&frame.f_110, &frame.f_100);
          fvalue3 = GenDivF(fvalue3, fvalue);
          if (fvalue3 <= 0.0f)
            break;
          word2 = handle < GT_LOAD_P(s16, frame.f_68);
          if (((fvalue3 < 1.0f) && (0.0f < GenDivF(fvalue2, fvalue))) && (GenDivF(fvalue2, fvalue) < 1.0f))
          {
            object->f_2c = 1;
            frame.f_e4 = object4->f_8;
            frame.f_ec = object4->f_0;
            frame.f_e8 = object4->f_4;
            gen_callee_d4ddad_00346a68(&frame.f_ec, &frame.f_ec, object3);
            object->f_8 = frame.f_e4;
            object->f_4 = frame.f_e8;
            object->f_0 = frame.f_ec;
            gen_callee_5bf273_003465e8(fvalue3, object);
            object->f_28 = fvalue3;
            fvalue = (float) gen_callee_5996a8_00346720(object);
            object->f_24 = GenSqrtF(fvalue);
            gen_callee_dd9125_00346a34(object, object, object3);
            object->f_10 = 0.0f;
            object->f_14 = frame.f_100;
            *handle2 = GenNegF(frame.f_fc);
            fvalue = (float) gen_callee_8e4430_00346720(handle2);
            gen_callee_32a1c0_003465e8(GenDivF(1.0f, GenSqrtF(fvalue)), handle2);
            frame.f_bc = *handle2;
            frame.f_b8 = object->f_10;
            frame.f_b4 = object->f_14;
            gen_callee_8d6dfe_00346560(GenSubF(fvalue3, 1.0f), &frame.f_108);
            frame.f_f0 = object->f_14;
            frame.f_f8 = *handle2;
            frame.f_f4 = object->f_10;
            gen_callee_32a1c0_003465e8(GenAddF(GenMulF(frame.f_bc, frame.f_108), GenMulF(frame.f_b4, frame.f_104)), &frame.f_f8);
            object->f_18 = GenNegF(frame.f_f8);
            GT_LOAD_P(float, frame.f_60)[2] = GenNegF(frame.f_f0);
            GT_LOAD_P(float, frame.f_60)[1] = GenNegF(frame.f_f4);
            return object;
          }
        }

      }
      while (1);
    }
  }
  return object;
}
