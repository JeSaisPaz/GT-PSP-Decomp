/* GT PSP EBOOT 0x002fa0c4 - leaf helper */
#include "gen_sg2_c6.h"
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

u32 gen_sg2_c6_002fa0c4(GenObj_sg2_c6_arg0_bc230e *value, u32 value2, u32 value3)
{
  GenFrame_002fa0c4 frame;
  u8 word;
  GenObj_sg2_c6_002fa0c4_fval *entry;
  void *handle;
  GenObj_sg2_c6_002fa0c4_tmp2 *entry2;
  GenObj_sg2_c6_002fa0c4_tmp3 *entry3;
  void *handle2;
  u32 *handle3;
  s32 offset;
  s32 offset2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  u64 pair;
  if (((value->f_e2 & 1) == 0) || (value->f_d0 < 0))
  {
    word = 0;
  }
  else
  {
    frame.f_90 = value->f_20;
    frame.f_8c = value->f_24;
    frame.f_88 = value->f_28;
    handle3 = (void *) (&value->f_b0);
    frame.f_84 = 0x3f800000;
    frame.f_50 = value2;
    frame.f_4c = value3;
    fvalue = (float) gen_callee_a26377_00442364(handle3, &frame.f_90);
    word = 0;
    if (fvalue <= GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp3, value->f_d8)->f_20)
    {
      frame.f_b8 = gen_callee_61d084_003a8230(value);
      /* a pair of pointers, the second in the upper half */
      pair = gen_callee_65cb48_00441f58(&frame.f_b8, handle3);
      entry = GT_LOAD_P(void, ((GenObj_sg2_c6_002fa0c4_fval *) gt_ptr_from_u32((u32) pair))->f_0_ptr);
      frame.f_70 = GenNegF(entry->f_0);
      frame.f_6c = GenNegF(entry->f_4);
      frame.f_68 = GenNegF(entry->f_8);
      frame.f_64 = entry->f_c;
      gen_callee_ad0d4c_0044224c(frame.f_80, &frame.f_70, (u32) (pair >> 32));
      frame.f_6c = value->f_b4;
      frame.f_68 = value->f_b8;
      frame.f_70 = value->f_b0;
      fvalue = (float) gen_callee_90cfa6_003b7ec4(&frame.f_70, &value->f_20);
      frame.f_74 = GenAddF(frame.f_74, fvalue);
      entry3 = GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp3, value->f_d8);
      GT_STORE_P(frame.f_b4 , 0);
      if (entry3->f_7e != 0)
      {
        offset = 0;
        offset2 = 0x80;
        do
        {
          GT_STORE_P(frame.f_b0 , ((void *) entry3) + offset2);
          handle2 = (GenObj_sg2_c6_GenObjNest_002fa0c4_3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c6_GenObjNest_002fa0c4_3, frame.f_b0)) + ((((GT_LOAD_P(GenObj_sg2_c6_GenObjNest_002fa0c4_3, frame.f_b0)->f_1fc & 0xfff) >> 8) * 0x10)));
          if (handle2 != GT_LOAD_P(GenObj_sg2_c6_GenObjNest_002fa0c4_3, frame.f_b0))
          {
            entry3 = 0;
            fvalue = 0.5f;
            do
            {
              handle = gen_callee_6e091f_00441d84(&frame.f_b0);
              fvalue2 = (float) gen_callee_3d1167_00442364(handle, frame.f_80);
              if (fvalue2 < 0.0f)
              {
                handle = gen_callee_86e7c7_00441d7c(&frame.f_b0);
                pair = gen_callee_bf3f74_003aa278(value, handle);
                gen_callee_720a70_003a8284(&frame.f_70, (u32) pair, (u32) (pair >> 32));
                frame.f_9c = *handle3;
                frame.f_98 = value->f_b4;
                frame.f_94 = value->f_b8;
                entry2 = gen_callee_d1ce73_002fdd1c(frame.f_50, &frame.f_b4, 0, frame.f_4c, offset, entry3, &frame.f_70, 0xffffffff, 0, 0, &frame.f_70, &frame.f_9c, handle3);
                if (entry2 == 0)
                {
                  return (u8) (GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp2, frame.f_b4) != 0);
                }
                entry2->f_30 = GenNegF(fvalue2);
                fvalue3 = value->f_c0;
                fvalue2 = GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp3, value->f_d8)->f_64;
                entry2->f_24 = GenMulF(GenAddF(GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp3, value->f_d8)->f_68, value->f_c4), fvalue);
                entry2->f_28 = GenMulF(GenAddF(fvalue2, fvalue3), fvalue);
                entry2->f_2c = GenMulF(GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp3, value->f_d8)->f_6c, value->f_c8);
              }
              entry3 = ((void *) entry3) + 1;
              GT_STORE_P(frame.f_b0 , (GenObj_sg2_c6_GenObjNest_002fa0c4_3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c6_GenObjNest_002fa0c4_3, frame.f_b0)) + 16));
            }
            while (handle2 != GT_LOAD_P(GenObj_sg2_c6_GenObjNest_002fa0c4_3, frame.f_b0));
            entry3 = GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp3, value->f_d8);
          }
          offset = offset + 1;
          offset2 = offset2 + 0x200;
        }
        while (offset < ((s32) ((u32) entry3->f_7e_u16)));
      }
      if (GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp2, frame.f_b4) != 0)
      {
        (*(u16 *) (void *) &GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp2, frame.f_b4)->f_0) = (*(u16 *) (void *) &GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp2, frame.f_b4)->f_0) | 1;
        gen_callee_d04885_002fd2d8(GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp2, frame.f_b4), frame.f_50);
      }
      word = GT_LOAD_P(GenObj_sg2_c6_002fa0c4_tmp2, frame.f_b4) != 0;
    }
  }
  return (u8) (word);
}
