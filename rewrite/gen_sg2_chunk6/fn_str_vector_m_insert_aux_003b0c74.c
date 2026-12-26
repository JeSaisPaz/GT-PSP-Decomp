/* GT PSP EBOOT 0x003b0c74 - leaf helper */
#include "gen_sg2_chunk6.h"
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

void fn_str_vector_m_insert_aux_003b0c74(GenObj_sg2_chunk6_arg0_1e5922 *object, u32 *object2, u32 *object3)
{
  GenFrame_003b0c74 frame;
  u32 state;
  s32 state2;
  GenObj_sg2_chunk6_003b0c74_ptr *entry;
  s32 state3;
  GenObj_sg2_chunk6_003b0c74_ptr2 *entry2;
  u32 alloc_bytes;
  u32 state4;
  u32 nunits;
  u32 blk_units;
  GenObj_sg2_chunk6_003b0c74_ptr4 *entry3;
  void *handle2;
  u8 *cursor;
  u8 *end_p;
  u8 * volatile chk_p;
  u32 *handle4;
  u32 val_tmp;
  entry2 = GT_LOAD_P(GenObj_sg2_chunk6_003b0c74_ptr2, object->f_4);
  if (((void *) entry2) != ((void *) GT_LOAD_P(void, object->f_8_ptr)))
  {
    if (entry2 == 0)
    {
      end_p = 0;
    }
    else
    {
      entry2->f_0 = ((u32 *) entry2)[-1];
      end_p = (u8 *) GT_LOAD_P(GenObj_sg2_chunk6_003b0c74_ptr2, object->f_4);
    }
    GT_STORE_P(object->f_4 , (GenObj_sg2_chunk6_003b0c74_ptr2 *) (end_p + 4));
    val_tmp = *object3;
    gen_callee_p_00375bac(end_p - ((u32) ((s32) ((end_p - 4) - ((u8 *) object2))) & 0xfffffffcU), object2, ((u32) ((s32) ((end_p - 4) - ((u8 *) object2))) & 0xfffffffcU));
    *object2 = val_tmp;
    return;
  }
  state = (u32) (((s32) (((u8 *) entry2) - ((u8 *) GT_LOAD_P(void, object->f_0_ptr)))) >> 2);
  if (state == 0x3fffffff)
  {
    state = gen_callee_04a866_00356ddc(gen_str_0049ca48);
  }
  state4 = 1;
  if (state != 0)
  {
    state4 = state << 1;
    alloc_bytes = (u32) (-4);
    if (state4 < state)
      goto label_1;
  }
  alloc_bytes = state4 << 2;
  label_1:
  if ((gen_u8_00571f50 == '\0') && ((state2 = gen_callee_0e5a05_0036041c(GT_LOAD_P(void, gen_ptr_004b2064)), state2 != 0)))
  {
    gen_data_00571f74 = 0x1001U;
    GT_STORE_P(gen_ptr_00571f68 , (void *) gen_arru8_00571f68);
    gen_data_00571f6c = 0;
    GT_STORE_P(gen_ptr_00571f60 , 0);
    GT_STORE_P(gen_ptr_00571f64 , 0);
    GT_STORE_P(gen_ptr_00571f70 , (void *) gen_arru8_00571f68);
    gen_data_00571f78 = 0;
    gen_data_00571f7c = 0;
    gen_data_00571f80 = 0;
    gen_data_00571f5c = 0;
    gen_callee_a3228d_00360494(GT_LOAD_P(void, gen_ptr_004b2064));
    gen_callee_f4ab13_00373b1c(gen_code_000b4234);
  }

  entry2 = (GenObj_sg2_chunk6_003b0c74_ptr2 *) (GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70))));
  nunits = ((alloc_bytes + 7U) >> 3) + 1;
  blk_units = entry2->f_4;
  entry = (GenObj_sg2_chunk6_003b0c74_ptr *) GT_LOAD_P(void, gen_ptr_00571f70);
  while (blk_units < nunits)
  {
    entry = (GenObj_sg2_chunk6_003b0c74_ptr *) entry2;
    if (GT_LOAD_P(void, gen_ptr_00571f70) == (void *) entry2)
    {
      blk_units = gen_data_00571f74;
      if (gen_data_00571f74 <= nunits)
      {
        blk_units = nunits;
      }
      GT_STORE_P(frame.f_3c[0] , gen_callee_c32b8e_003274d8(0x10, blk_units << 3));
      if (GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]) == 0)
      {
        entry2 = 0;
        goto label_2;
      }
      gen_data_00571f74 = gen_data_00571f74 + (gen_data_00571f74 >> 1);
      if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
      {
        gen_callee_p_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), frame.f_3c);
      }
      else
      {
        if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
        {
          GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]));
        }
        GT_STORE_P(gen_ptr_00571f60 , (void *) (((u32 *) GT_LOAD_P(void, gen_ptr_00571f60)) + 1));
      }
      gen_data_00571f78 = blk_units + gen_data_00571f78;
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]))[1] = blk_units;
      gen_data_00571f7c = blk_units + gen_data_00571f7c;
      chk_p = ((u8 *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0])) + 8;
      if (chk_p != 0)
      {
        label_3:
        entry2 = (GenObj_sg2_chunk6_003b0c74_ptr2 *) (GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70))));

        if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]))) && (((void *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0])) < ((void *) entry2)))
        {
          label_4:
          state2 = (s32) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]))[1];

          goto label_5;
        }
        if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) entry2))
        {
          GT_STORE_P(gen_ptr_00571f70 , (void *) entry2);
          goto label_3;
        }
        if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0])))
          goto label_4;
        if (((void *) entry2) <= ((void *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0])))
        {
          GT_STORE_P(gen_ptr_00571f70 , (void *) entry2);
          goto label_3;
        }
        state2 = (s32) ((u32 *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]))[1];
        label_5:
        gen_data_00571f7c = (u32) ((s32) gen_data_00571f7c - state2);

        entry2 = (GenObj_sg2_chunk6_003b0c74_ptr2 *) (GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70))));
        if (((void *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0])) + (((u32 *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]))[1] * 8))) == (void *) entry2)
        {
          handle2 = GT_LOAD_P(void, entry2->f_0_ptr);
          ((u32 *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]))[1] = ((u32 *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]))[1] + entry2->f_4;
          GT_STORE_P(GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0])->f_0_ptr3 , handle2);
        }
        else
        {
          GT_STORE_P(GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0])->f_0 , entry2);
        }
        if (((void *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0])) == ((void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 8))))
        {
          handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0])->f_0_ptr2);
          ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]))[1];
          GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), handle2);
        }
        else
        {
          GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(GenObj_sg2_chunk6_GenObjNest_003b0c74_1, frame.f_3c[0]));
        }
      }
      entry2 = 0;
      entry = (GenObj_sg2_chunk6_003b0c74_ptr *) GT_LOAD_P(void, gen_ptr_00571f70);
      if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
        goto label_2;
    }
    entry2 = (GenObj_sg2_chunk6_003b0c74_ptr2 *) GT_LOAD_P(GenObj_sg2_chunk6_003b0c74_ptr4, entry->f_0);
    blk_units = entry2->f_4;
  }

  if (nunits == blk_units)
  {
    GT_STORE_P(entry->f_0_ptr3 , GT_LOAD_P(void, entry2->f_0_ptr));
  }
  else
  {
    entry2->f_4 = blk_units - nunits;
    entry2 = (GenObj_sg2_chunk6_003b0c74_ptr2 *) (((u8 *) entry2) + ((s32) ((blk_units - nunits) * 8)));
    entry2->f_4 = nunits;
  }
  gen_data_00571f7c = nunits + gen_data_00571f7c;
  if (gen_data_00571f80 < gen_data_00571f7c)
  {
    gen_data_00571f80 = gen_data_00571f7c;
  }
  entry2 = (GenObj_sg2_chunk6_003b0c74_ptr2 *) (((u8 *) entry2) + 8);
  GT_STORE_P(gen_ptr_00571f70 , (void *) entry);
  label_2:
  entry = gen_callee_478f6d_fix066f36_003adb5c(GT_LOAD_P(void, object->f_0_ptr), object2, entry2, frame.f_3e);

  if (entry != 0)
  {
    *((u32 *) entry) = *object3;
  }
  handle4 = gen_callee_478f6d_fix066f36_003adb5c(object2, GT_LOAD_P(GenObj_sg2_chunk6_003b0c74_ptr2, object->f_4), ((u8 *) entry) + 4, &frame.f_3f);
  gen_callee_p_003adb4c(GT_LOAD_P(void, object->f_0_ptr), GT_LOAD_P(GenObj_sg2_chunk6_003b0c74_ptr2, object->f_4), &frame.f_40);
  cursor = (u8 *) GT_LOAD_P(void, object->f_0_ptr);
  if (cursor != 0)
  {
    if ((gen_u8_00571f50 == '\0') && ((state3 = gen_callee_0e5a05_0036041c(gen_arrs8_00571f50), state3 != 0)))
    {
      gen_data_00571f74 = 0x1001U;
      GT_STORE_P(gen_ptr_00571f68 , (void *) gen_arru8_00571f68);
      gen_data_00571f6c = 0;
      GT_STORE_P(gen_ptr_00571f60 , 0);
      GT_STORE_P(gen_ptr_00571f64 , 0);
      GT_STORE_P(gen_ptr_00571f70 , (void *) gen_arru8_00571f68);
      gen_data_00571f78 = 0;
      gen_data_00571f7c = 0;
      gen_data_00571f80 = 0;
      gen_data_00571f5c = 0;
      gen_callee_a3228d_00360494(gen_arru8_00571f50);
      gen_callee_f4ab13_00373b1c(gen_code_000b4234);
    }
    entry = (GenObj_sg2_chunk6_003b0c74_ptr *) (cursor - 8);
    while (1)
    {
      entry3 = (GenObj_sg2_chunk6_003b0c74_ptr4 *) (GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70))));
      if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) entry)) && (((void *) entry) < ((void *) entry3)))
        break;
      if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) entry3))
      {
        GT_STORE_P(gen_ptr_00571f70 , (void *) entry3);
      }
      else
      {
        if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) entry)) || (((void *) entry) < ((void *) entry3)))
          break;
        GT_STORE_P(gen_ptr_00571f70 , (void *) entry3);
      }
    }

    gen_data_00571f7c = (u32) ((s32) gen_data_00571f7c - (*((s32 *) (cursor - 4))));
    entry3 = (GenObj_sg2_chunk6_003b0c74_ptr4 *) (GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70))));
    if (((void *) (((u8 *) entry) + ((*((s32 *) (cursor - 4))) * 8))) == (void *) entry3)
    {
      handle2 = GT_LOAD_P(void, entry3->f_0_ptr);
      *((s32 *) (cursor - 4)) = (*((s32 *) (cursor - 4))) + (s32) entry3->f_4;
      GT_STORE_P(entry->f_0_ptr3 , handle2);
    }
    else
    {
      GT_STORE_P(entry->f_0_ptr1 , entry3);
    }
    if (((void *) entry) == ((void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 8))))
    {
      handle2 = GT_LOAD_P(void, entry->f_0_ptr2);
      ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + (u32) (*((s32 *) (cursor - 4)));
      GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), handle2);
    }
    else
    {
      GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) entry);
    }
  }
  GT_STORE_P(object->f_8_ptr , (void *) (((u8 *) entry2) + (s32) alloc_bytes));
  GT_STORE_P(object->f_4_ptr2 , (void *) handle4);
  GT_STORE_P(object->f_0_ptr , (void *) entry2);
  return;
}
