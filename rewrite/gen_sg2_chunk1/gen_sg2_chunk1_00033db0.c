/* GT PSP EBOOT 0x00033db0 - leaf helper */
#include "gen_sg2_chunk1.h"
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

void gen_sg2_chunk1_00033db0(GenObj_sg2_chunk1_arg0_e8e3ff *object, u32 *object2, u32 value3)
{
  GenFrame_00033db0 frame;
  u16 result;
  GenObj_sg2_chunk1_00033db0_ptr *entry;
  u8 result2;
  GenObj_sg2_chunk1_00033db0_tmp *entry2;
  GenFp_00033db0_ptr2 word;
  u32 result3;
  u32 *handle;
  GenObj_sg2_chunk1_00033db0_ptr4 *entry3;
  GenObj_sg2_chunk1_00033db0_ptr5 *entry4;
  GenObj_sg2_chunk1_00033db0_ptr6 *entry5;
  GenVt_00033db0_tmp *entry6;
  s32 state;
  u8 *handle2;
  GT_STORE_P(frame.f_40 , (void *) object2);
  entry2 = (void *) GT_LOAD_FN(GenVfn_00033db0_2, GT_LOAD_P(GenVt_00033db0_object, object->f_0)->f_10)(object, value3, gt_ptr_from_u32(value3));
  GT_STORE_P(frame.f_44 , GT_LOAD_P(void, entry2->f_4));
  GT_STORE_P(frame.f_50 , GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_44)->f_0_ptr));
  if (((void *) GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_50)) != GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_44))[1]))
  {
    do
    {
      entry = (void *) GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_50);
      GT_STORE_P(frame.f_48 , (void *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_50)) + 4));
      result = GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_50)->f_0;
      entry3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_40)->f_0_ptr1);
      if (entry3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00497a2c);
      }
      word = GT_LOAD_FN(GenFp_00033db0_ptr2, GT_LOAD_P(GenVt_00033db0_ptr4, entry3->f_0)->f_9c);
      gen_callee_be5e01_00281b1c(frame.f_68, result);
      (*word)(&frame.f_64, entry3, frame.f_68);
      gen_callee_3403e7_002579ec(frame.f_68);
      if ((GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_64) != 0) && ((entry5 = GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr6, entry->f_4), GT_LOAD_P(void, entry->f_8) != entry5)))
      {
        GT_STORE_P(frame.f_4c , (void *) entry5);
        do
        {
          entry5 = (void *) GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_4c);
          entry3 = GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_64);
          result3 = GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_4c)->f_0;
          if (GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_64) == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_00497a2c);
          }
          word = GT_LOAD_FN(GenFp_00033db0_ptr2, GT_LOAD_P(GenVt_00033db0_ptr4, entry3->f_0)->f_9c);
          handle2 = gen_callee_830d88_000334a8(result3);
          gen_callee_fedb89_00381eb8(&frame.f_70, handle2, frame.f_8b);
          gen_callee_90caa8_002692d4(frame.f_6c, &frame.f_70);
          (*word)(&frame.f_60, entry3, frame.f_6c);
          gen_callee_3403e7_002579ec(frame.f_6c);
          handle = (void *) (GT_LOAD_P(u8, frame.f_70) + (-0xc));
          if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_70) + (-4), 0xffffffff), state < 1)))
          {
            gen_callee_dfb6e0_0038142c(handle, &frame.f_8e);
          }
          entry3 = GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_60);
          if (GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_60) == 0)
          {
            gen_callee_3403e7_002579ec(&frame.f_60);
          }
          else
          {
            word = GT_LOAD_FN(GenFp_00033db0_ptr2, GT_LOAD_P(GenVt_00033db0_obj3, ((GenObj_sg2_chunk1_00033db0_obj3 *) GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_60))->f_0)->f_9c);
            gen_callee_fedb89_00381eb8(&frame.f_78, gen_str_00497b38, &frame.f_8c);
            gen_callee_90caa8_002692d4(frame.f_74, &frame.f_78);
            (*word)(frame.f_58, entry3, frame.f_74);
            gen_callee_3403e7_002579ec(frame.f_74);
            handle = (void *) (GT_LOAD_P(u8, frame.f_78) + (-0xc));
            if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_78) + (-4), 0xffffffff), state < 1)))
            {
              gen_callee_dfb6e0_0038142c(handle, &frame.f_8f);
            }
            if ((GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_58[0]) != 0) && ((entry4 = GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr5, entry5->f_4), entry4 != GT_LOAD_P(void, entry5->f_8))))
            {
              do
              {
                entry3 = GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_58[0]);
                result2 = entry4->f_1;
                if (GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_58[0]) == 0)
                {
                  gen_callee_c7890d_00257b7c(gen_str_00497a2c);
                }
                word = GT_LOAD_FN(GenFp_00033db0_ptr2, GT_LOAD_P(GenVt_00033db0_ptr4, entry3->f_0)->f_9c);
                gen_callee_be5e01_00281b1c(frame.f_7c, result2);
                (*word)(&frame.f_5c, entry3, frame.f_7c);
                gen_callee_3403e7_002579ec(frame.f_7c);
                if (GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_5c) != 0)
                {
                  result2 = GT_LOAD_FN(GenVfn_00033db0_1, GT_LOAD_P(GenVt_00033db0_obj1, ((GenObj_sg2_chunk1_00033db0_obj1 *) GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_5c))->f_0)->f_3c)(GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_5c));
                  entry4->f_0 = result2;
                }
                gen_callee_3403e7_002579ec(&frame.f_5c);
                entry4 = (GenObj_sg2_chunk1_00033db0_ptr5 *) (((u8 *) entry4) + 2);
              }
              while (GT_LOAD_P(void, entry5->f_8) != entry4);
            }
            gen_callee_3403e7_002579ec(frame.f_58);
            entry3 = GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_60);
            if (GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_60) == 0)
            {
              gen_callee_c7890d_00257b7c(gen_str_00497a2c);
            }
            /* branch-likely null check loads the object's own vtable for slot 0x9c */
            entry6 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_60)->f_0_ptr1);
            word = GT_LOAD_FN(GenFp_00033db0_ptr2, entry6->f_9c);
            gen_callee_fedb89_00381eb8(&frame.f_84, gen_str_00497b40, &frame.f_8d);
            gen_callee_90caa8_002692d4(frame.f_80, &frame.f_84);
            (*word)(&frame.f_5c, entry3, frame.f_80);
            gen_callee_3403e7_002579ec(frame.f_80);
            handle = (void *) (GT_LOAD_P(u8, frame.f_84) + (-0xc));
            if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_84) + (-4), 0xffffffff), state < 1)))
            {
              gen_callee_dfb6e0_0038142c(handle, &frame.f_90);
            }
            if ((GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_5c) != 0) && ((entry4 = GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr5, entry5->f_10), GT_LOAD_P(void, entry5->f_14) != entry4)))
            {
              do
              {
                entry3 = GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_5c);
                result2 = entry4->f_1;
                if (GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_5c) == 0)
                {
                  gen_callee_c7890d_00257b7c(gen_str_00497a2c);
                }
                word = GT_LOAD_FN(GenFp_00033db0_ptr2, GT_LOAD_P(GenVt_00033db0_ptr4, entry3->f_0)->f_9c);
                gen_callee_be5e01_00281b1c(frame.f_88, result2);
                (*word)(frame.f_58, entry3, frame.f_88);
                gen_callee_3403e7_002579ec(frame.f_88);
                if (GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_58[0]) != 0)
                {
                  result2 = GT_LOAD_FN(GenVfn_00033db0_1, GT_LOAD_P(GenVt_00033db0_obj2, ((GenObj_sg2_chunk1_00033db0_obj2 *) GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_58[0]))->f_0)->f_3c)(GT_LOAD_P(GenObj_sg2_chunk1_00033db0_ptr4, frame.f_58[0]));
                  entry4->f_0 = result2;
                }
                gen_callee_3403e7_002579ec(frame.f_58);
                entry4 = (GenObj_sg2_chunk1_00033db0_ptr5 *) (((u8 *) entry4) + 2);
              }
              while (GT_LOAD_P(void, entry5->f_14) != entry4);
            }
            gen_callee_3403e7_002579ec(&frame.f_5c);
            gen_callee_3403e7_002579ec(&frame.f_60);
          }
          GT_STORE_P(frame.f_4c , (GenObj_sg2_chunk1_GenObjNest_00033db0_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_4c)) + 28));
        }
        while (GT_LOAD_P(void, entry->f_8) != GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_4c));
      }
      gen_callee_3403e7_002579ec(&frame.f_64);
      GT_STORE_P(frame.f_50 , (GenObj_sg2_chunk1_GenObjNest_00033db0_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_50)) + 16));
    }
    while (((void *) GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_50)) != GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(GenObj_sg2_chunk1_GenObjNest_00033db0_1, frame.f_44))[1]));
  }
  return;
}
