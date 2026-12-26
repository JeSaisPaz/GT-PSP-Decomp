/* GT PSP EBOOT 0x00034380 - leaf helper */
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

u32 *gen_sg2_c1_00034380(u32 *object, GenObj_sg2_c1_arg1_7ee473 *object2, u32 value3)
{
  GenFrame_00034380 frame;
  u8 result;
  u8 result2;
  GenObj_sg2_c1_00034380_tmp *entry;
  GenObj_sg2_c1_00034380_tmp *entry2;
  void *handle;
  GenFp_00034380_ptr2 word;
  u32 *handle2;
  GenObj_sg2_c1_00034380_ptr4 *entry3;
  GenObj_sg2_c1_00034380_obj1 *entry4;
  u8 *handle3;
  GenObj_sg2_c1_00034380_ptr7 *entry5;
  GenVt_00034380_ptr5 *entry6;
  GT_STORE_P(frame.f_38 , (void *) object);
  entry2 = (void *) GT_LOAD_FN(GenVfn_00034380_1, GT_LOAD_P(GenVt_00034380_object2, object2->f_0)->f_14)(object2, value3, gt_ptr_from_u32(value3), object2);
  GT_STORE_P(frame.f_3c , GT_LOAD_P(void, entry2->f_4));
  gen_callee_7bbc93_0027d3f4(GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_38));
  GT_STORE_P(frame.f_50 , GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_3c)->f_0_ptr));
  if (((void *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_50)) != ((void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_3c))[1]))
  {
    do
    {
      entry = (void *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_50);
      GT_STORE_P(frame.f_44 , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_50)) + 4));
      frame.f_40 = (u16) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_50)->f_0;
      gen_callee_7bbc93_0027d3f4(&frame.f_5c);
      if (GT_LOAD_P(void, entry->f_4) != GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_00034380_tmp, frame.f_44)->f_4))
      {
        GT_STORE_P(frame.f_4c , GT_LOAD_P(void, entry->f_4));
        do
        {
          entry3 = (void *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_4c);
          frame.f_48 = GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_4c)->f_0;
          gen_callee_7bbc93_0027d3f4(&frame.f_58);
          gen_callee_7bbc93_0027d3f4(&frame.f_54);
          entry4 = GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_58);
          if (GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_58) == 0)
          {
            gen_callee_c7890d_00257b7c(gen_arru8_00497b48);
            entry2 = 0;
          }
          else
          {
            entry6 = (void *) GT_LOAD_P(GenVt_00034380_ptr5, GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_58)->f_0);
          }
          word = GT_LOAD_FN(GenFp_00034380_ptr2, entry6->f_a0);
          gen_callee_fedb89_00381eb8(&frame.f_64, gen_str_00497b38, frame.f_8b);
          gen_callee_90caa8_002692d4(frame.f_60, &frame.f_64);
          (*word)(entry4, frame.f_60, &frame.f_54);
          gen_callee_3403e7_002579ec(frame.f_60);
          handle2 = (void *) (((GenObj_sg2_c1_00034380_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c1_00034380_tmp, frame.f_64) + (-0xc))));
          if ((handle2 != gen_arru32_00570fd0) && ((entry2 = gen_callee_4bdea5_0035c804(((GenObj_sg2_c1_00034380_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c1_00034380_tmp, frame.f_64) + (-4))), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry2) < 1)))
          {
            gen_callee_dfb6e0_0038142c(handle2, &frame.f_8e);
          }
          if (GT_LOAD_P(void, entry3->f_8) != GT_LOAD_P(GenObj_sg2_c1_00034380_ptr7, entry3->f_4))
          {
            entry5 = GT_LOAD_P(GenObj_sg2_c1_00034380_ptr7, entry3->f_4);
            do
            {
              entry4 = GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_54);
              handle3 = ((void *) entry5) + 2;
              result = entry5->f_1;
              result2 = entry5->f_0;
              if (GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_54) == 0)
              {
                gen_callee_c7890d_00257b7c(gen_arru8_00497b48);
              }
              word = GT_LOAD_FN(GenFp_00034380_ptr2, GT_LOAD_P(GenVt_00034380_ptr5, entry4->f_0)->f_a0);
              gen_callee_be5e01_00281b1c(frame.f_68, result);
              gen_callee_be5e01_00281b1c(frame.f_6c, result2);
              (*word)(entry4, frame.f_68, frame.f_6c);
              gen_callee_3403e7_002579ec(frame.f_6c);
              gen_callee_3403e7_002579ec(frame.f_68);
              entry5 = (void *) handle3;
            }
            while (handle3 != GT_LOAD_P(void, entry3->f_8));
          }
          gen_callee_3403e7_002579ec(&frame.f_54);
          gen_callee_7bbc93_0027d3f4(&frame.f_54);
          entry4 = GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_58);
          if (GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_58) == 0)
          {
            gen_callee_c7890d_00257b7c(gen_arru8_00497b48);
            entry2 = 0;
          }
          else
          {
            entry6 = (void *) GT_LOAD_P(GenVt_00034380_ptr5, GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_58)->f_0);
          }
          word = GT_LOAD_FN(GenFp_00034380_ptr2, entry6->f_a0);
          gen_callee_fedb89_00381eb8(&frame.f_74, gen_str_00497b40, &frame.f_8c);
          gen_callee_90caa8_002692d4(frame.f_70, &frame.f_74);
          (*word)(entry4, frame.f_70, &frame.f_54);
          gen_callee_3403e7_002579ec(frame.f_70);
          handle2 = (void *) (((GenObj_sg2_c1_00034380_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c1_00034380_tmp, frame.f_74) + (-0xc))));
          if ((handle2 != gen_arru32_00570fd0) && ((entry2 = gen_callee_4bdea5_0035c804(((GenObj_sg2_c1_00034380_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c1_00034380_tmp, frame.f_74) + (-4))), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry2) < 1)))
          {
            gen_callee_dfb6e0_0038142c(handle2, &frame.f_8f);
          }
          if (GT_LOAD_P(GenObj_sg2_c1_00034380_ptr7, entry3->f_10) != GT_LOAD_P(void, entry3->f_14))
          {
            entry5 = GT_LOAD_P(GenObj_sg2_c1_00034380_ptr7, entry3->f_10);
            do
            {
              entry4 = GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_54);
              handle3 = ((void *) entry5) + 2;
              result = entry5->f_1;
              result2 = entry5->f_0;
              if (GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_54) == 0)
              {
                gen_callee_c7890d_00257b7c(gen_arru8_00497b48);
              }
              word = GT_LOAD_FN(GenFp_00034380_ptr2, GT_LOAD_P(GenVt_00034380_ptr5, entry4->f_0)->f_a0);
              gen_callee_be5e01_00281b1c(frame.f_78, result);
              gen_callee_be5e01_00281b1c(frame.f_7c, result2);
              (*word)(entry4, frame.f_78, frame.f_7c);
              gen_callee_3403e7_002579ec(frame.f_7c);
              gen_callee_3403e7_002579ec(frame.f_78);
              entry5 = (void *) handle3;
            }
            while (GT_LOAD_P(void, entry3->f_14) != handle3);
          }
          gen_callee_3403e7_002579ec(&frame.f_54);
          handle = gen_callee_f8d64c_000334a8(frame.f_48);
          entry4 = GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_5c);
          if (GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_5c) == 0)
          {
            gen_callee_c7890d_00257b7c(gen_arru8_00497b48);
          }
          word = GT_LOAD_FN(GenFp_00034380_ptr2, GT_LOAD_P(GenVt_00034380_ptr5, entry4->f_0)->f_a0);
          gen_callee_fedb89_00381eb8(&frame.f_84, handle, &frame.f_8d);
          gen_callee_90caa8_002692d4(frame.f_80, &frame.f_84);
          (*word)(entry4, frame.f_80, &frame.f_58);
          gen_callee_3403e7_002579ec(frame.f_80);
          entry3 = (void *) (((GenObj_sg2_c1_00034380_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c1_00034380_tmp, frame.f_84) + (-0xc))));
          if ((((void *) entry3) != gen_arru32_00570fd0) && ((entry2 = gen_callee_4bdea5_0035c804(((GenObj_sg2_c1_00034380_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c1_00034380_tmp, frame.f_84) + (-4))), 0xffffffff), ((u32)(__INTPTR_TYPE__) entry2) < 1)))
          {
            gen_callee_dfb6e0_0038142c(entry3, &frame.f_90);
          }
          gen_callee_3403e7_002579ec(&frame.f_58);
          GT_STORE_P(frame.f_4c , (GenObj_sg2_c1_GenObjNest_00034380_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_4c)) + 28));
        }
        while (GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_00034380_tmp, frame.f_44)->f_4) != GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_4c));
      }
      entry4 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_38)->f_0_ptr1);
      if (entry4 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_arru8_00497b48);
        entry2 = 0;
      }
      entry6 = (void *) GT_LOAD_P(GenVt_00034380_ptr5, entry4->f_0);
      word = GT_LOAD_FN(GenFp_00034380_ptr2, entry6->f_a0);
      gen_callee_be5e01_00281b1c(frame.f_88, frame.f_40);
      (*word)(entry4, frame.f_88, &frame.f_5c);
      gen_callee_3403e7_002579ec(frame.f_88);
      gen_callee_3403e7_002579ec(&frame.f_5c);
      GT_STORE_P(frame.f_50 , (GenObj_sg2_c1_GenObjNest_00034380_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_50)) + 16));
    }
    while (((void *)(__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_3c))[1]) != GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00034380_1, frame.f_50));
  }
  return (void *) GT_LOAD_P(GenObj_sg2_c1_00034380_obj1, frame.f_38);
}
