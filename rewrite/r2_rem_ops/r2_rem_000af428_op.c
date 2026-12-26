/* GT PSP EBOOT 0x000af428 - leaf helper */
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
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000af428_op(GenObj_rem_arg0_6f124e *object, u32 value2, u32 value3)
{
  GenFrame_000af428 frame;
  s32 state;
  void *handle;
  u32 offset;
  GenObj_rem_000af428_ptr *entry;
  GenObj_rem_000af428_ptr2 *entry2;
  GenObj_rem_000af428_ptr3 *entry3;
  u32 chunk_units;
  u32 word;
  u32 prev_size;
  void *handle3;
  GT_STORE_P(object->f_0 , gen_tbl_004bf0d0);
  object->f_4 = 0;
  if ((gen_u8_00571f50 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571f50), state != 0)))
  {
    gen_data_00571f74 = 0x1001;
    GT_STORE_P(gen_ptr_00571f68 , gen_arru8_00571f68);
    gen_data_00571f6c = 0;
    GT_STORE_P(gen_ptr_00571f60 , 0);
    GT_STORE_P(gen_ptr_00571f64 , 0);
    GT_STORE_P(gen_ptr_00571f70 , (struct GenObj_rem_000b42dc_ptr *) (void *) gen_arru8_00571f68);
    gen_data_00571f78 = 0;
    gen_data_00571f7c = 0;
    GT_STORE_P(gen_ptr_00571f80 , 0);
    gen_data_00571f5c = 0;
    gen_callee_a3228d_00360494(gen_arru8_00571f50);
    gen_callee_deb5cc_00373b1c(gt_u32_from_ptr((const void *)gen_func_000ae76c));
  }
  entry2 = (GenObj_rem_000af428_ptr2 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0);
  offset = entry2->f_4;
  entry3 = (GenObj_rem_000af428_ptr3 *) (void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70);
  label_1:
  if (offset < 2)
  {
    entry3 = (GenObj_rem_000af428_ptr3 *) (void *) entry2;
    if ((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) != (void *) entry2)
      goto label_2;
    state = (s32) (gen_data_00571f74 << 3);
    chunk_units = gen_data_00571f74;
    if (gen_data_00571f74 < 3U)
    {
      chunk_units = 2U;
      state = 0x10;
    }
    GT_STORE_P(frame.f_30[0] , gen_callee_c32b8e_003274d8(0x10, state));
    if (GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0]) != 0)
    {
      gen_data_00571f74 = gen_data_00571f74 + (gen_data_00571f74 >> 1);
      if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
      {
        gen_callee_ac24a9_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), frame.f_30);
      }
      else
      {
        if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
        {
          GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0]));
        }
        GT_STORE_P(gen_ptr_00571f60 , (void *) ((u8 *) GT_LOAD_P(void, gen_ptr_00571f60) + 4));
      }
      gen_data_00571f78 = chunk_units + gen_data_00571f78;
      GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])[1].f_0_u32 = chunk_units;
      gen_data_00571f7c = chunk_units + gen_data_00571f7c;
      if (((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])) != ((u32 *) 0xfffffff8))
      {
        do
        {
          entry2 = (GenObj_rem_000af428_ptr2 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0);
          if (((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) < (void *) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])) && ((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0]) < (void *) entry2))
          {
            state = (s32) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])[1].f_0_u32;
            goto label_3;
          }
          if ((void *) entry2 <= (void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70))
          {
            if ((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) < (void *) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0]))
            {
              state = (s32) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])[1].f_0_u32;
              goto label_3;
            }
            if ((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0]) < (void *) entry2)
              goto label_4;
          }
          GT_STORE_P(gen_ptr_00571f70 , (struct GenObj_rem_000b42dc_ptr *) (void *) entry2);
        }
        while (1);
      }
      goto label_5;
    }
    entry2 = 0;
  }
  else
  {
    if (offset == 2)
    {
      entry3->f_0_u32 = entry2->f_0;
    }
    else
    {
      entry2->f_4 = offset - 2;
      entry2 = ((void *) entry2) + ((s32) (((offset - 2) * 2) * 4));
      entry2->f_4 = 2;
    }
    gen_data_00571f7c = gen_data_00571f7c + 2U;
    if (gen_data_00571f80 < gen_data_00571f7c)
    {
      gen_data_00571f80 = gen_data_00571f7c;
    }
    entry2 = ((void *) entry2) + 8;
    GT_STORE_P(gen_ptr_00571f70 , (struct GenObj_rem_000b42dc_ptr *) (void *) entry3);
  }

  label_6:
  if ((gen_u8_00571f50 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571f50), state != 0)))
  {
    gen_data_00571f74 = 0x1001;
    GT_STORE_P(gen_ptr_00571f68 , gen_arru8_00571f68);
    gen_data_00571f6c = 0;
    GT_STORE_P(gen_ptr_00571f60 , 0);
    GT_STORE_P(gen_ptr_00571f64 , 0);
    GT_STORE_P(gen_ptr_00571f70 , (struct GenObj_rem_000b42dc_ptr *) (void *) gen_arru8_00571f68);
    gen_data_00571f78 = 0;
    gen_data_00571f7c = 0;
    gen_data_00571f80 = 0;
    gen_data_00571f5c = 0;
    gen_callee_a3228d_00360494(gen_arru8_00571f50);
    gen_callee_deb5cc_00373b1c(gt_u32_from_ptr((const void *)gen_func_000ae76c));
  }

  if (entry2 != 0)
  {
    prev_size = *((u32 *) (void *) entry2 - 1);
    entry3 = (GenObj_rem_000af428_ptr3 *) ((void *) entry2 - 8);
    while (1)
    {
      entry = (GenObj_rem_000af428_ptr *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0);
      if ((((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) < (void *) entry3) && ((void *) entry3 < (void *) entry)) || (((void *) entry <= (void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)) && (((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) < (void *) entry3) || ((void *) entry3 < (void *) entry))))
        break;
      GT_STORE_P(gen_ptr_00571f70 , (struct GenObj_rem_000b42dc_ptr *) (void *) entry);
    }

    gen_data_00571f7c = gen_data_00571f7c - prev_size;
    entry = (GenObj_rem_000af428_ptr *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0);
    if (((void *) entry3 + (prev_size * 8)) == (void *) entry)
    {
      handle = GT_LOAD_P(void, entry->f_0);
      prev_size = prev_size + entry->f_4;
      GT_STORE_P(entry3->f_0_ptr3 , handle);
      *((u32 *) (void *) entry2 - 1) = prev_size;
    }
    else
    {
      GT_STORE_P(entry3->f_0_ptr3 , (void *) entry);
    }
    if ((void *) entry3 == (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) + (s32) (GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 * 8)))
    {
      handle = (void *) GT_LOAD_P(void, entry3->f_0_ptr2);
      GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 = GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 + prev_size;
      GT_STORE_P(GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0 , handle);
    }
    else
    {
      GT_STORE_P(GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0 , (void *) entry3);
    }
  }
  handle3 = gen_callee_0c0786_0035e344(0x338);
  gen_callee_45e022_000af01c(handle3, value2, value3);
  GT_STORE_P(object->f_4_ptr2 , (void *) handle3);
  return;
  label_4:
  state = (s32) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])[1].f_0_u32;

  label_3:
  gen_data_00571f7c = gen_data_00571f7c - ((u32) state);

  entry2 = (GenObj_rem_000af428_ptr2 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0);
  if (((void *) (((GenObj_rem_GenObjNest_000af428_1 *)(void *)(((u8 *)(GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0]))) + (((s32) ((GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])[1].f_0_u32 * 2) * 4))))))) == entry2)
  {
    handle = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
    GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])[1].f_0_u32 = GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])[1].f_0_u32 + entry2->f_4;
    GT_STORE_P(GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])->f_0_ptr3 , handle);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])->f_0 , entry2);
  }
  if ((void *) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0]) == (void *) ((u8 *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) + (s32) (GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 * 8)))
  {
    handle3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])->f_0_ptr2);
    GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 = GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 + GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0])[1].f_0_u32;
    GT_STORE_P(GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0 , handle3);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0 , (void *) GT_LOAD_P(GenObj_rem_GenObjNest_000af428_1, frame.f_30[0]));
  }
  label_5:
  entry2 = 0;

  entry3 = (GenObj_rem_000af428_ptr3 *) (void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70);
  if (GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) == 0)
    goto label_6;
  label_2:
  entry2 = (void *) GT_LOAD_P(void, entry3->f_0_ptr2);

  offset = entry2->f_4;
  goto label_1;
}
