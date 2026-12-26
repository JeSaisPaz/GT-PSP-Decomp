/* GT PSP EBOOT 0x004644a4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 fn_str_xx0123456789abcdefabcdef_004644a4(u32 value, GenObj_t31_arg1_949774 *object2, GenObj_t31_arg2_136d55 *object3, GenObj_t31_arg3_ccaa5d *value4, u32 *object5, s32 *object6)
{
  GenFrame_004644a4 frame;
  s8 state;
  void *handle;
  u8 result;
  u8 *handle2;
  s32 offset;
  u8 *cursor;
  u8 *handle3;
  u32 state2;
  s8 state3;
  u8 *handle4;
  void *handle5;
  GenObj_t31_004644a4_ptr3 *entry;
  u32 index;
  GenObj_t31_004644a4_ptr4 *entry2;
  GenObj_t31_004644a4_ptr5 *entry3;
  u32 state4;
  GenObj_t31_004644a4_ptr6 *entry4;
  u32 state5;
  GenObj_t31_004644a4_tmp8 *entry5;
  s8 *handle6;
  (void) value;
  entry3 = GT_LOAD_P(GenObj_t31_004644a4_ptr5, object3->f_0);
  state5 = object3->f_4;
  entry2 = GT_LOAD_P(GenObj_t31_004644a4_ptr4, object2->f_0);
  state4 = object2->f_4;
  GT_STORE_P(frame.f_48 , object5);
  GT_STORE_P(frame.f_44 , object6);
  handle2 = gen_callee2_003582b0(gen_arrs32_00573484);
  entry4 = (GenObj_t31_004644a4_ptr6 *) R8U_P(R8U_P(gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, GT_LOAD_P(GenObj_t31_004644a4_ptr6, value4->f_6c)->f_c)) + (R8U_A(handle2) * 4))));
  entry5 = GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0);
  frame.f_38 = 0;
  frame.f_34 = 0;
  if (entry5 == 0)
  {
    entry = gen_callee_0035e344(0x68);
    GT_STORE_P(entry->f_0 , gen_tbl_004d7ad8);
    entry->f_4 = 0;
    entry->f_8 = 0;
    entry->f_c = 0;
    entry->f_10 = 0;
    entry->f_14 = 0;
    entry->f_18 = 0;
    entry->f_1c = 0;
    entry->f_20 = 0;
    entry->f_24 = 0;
    entry->f_25 = 0;
    entry->f_64 = 0;
    gen_callee_004621c4(entry, &value4->f_6c);
    gen_callee2_003582f8(GT_LOAD_P(GenObj_t31_004644a4_ptr6, value4->f_6c), entry, handle2);
    entry5 = GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0);
  }
  handle6 = (s8 *) R8U_P(R8U_P(R8U_A((void *) entry5) + 0x4a));
  index = 0xffffffff;
  entry4 = 0;
  if (entry2 != 0)
  {
    index = state4;
    entry4 = (void *) entry2;
    if (state4 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
      {
        index = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry2->f_8)->f_0;
      }
      else
      {
        index = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr4, entry2->f_0)->f_24)(entry2, 0, 0, 0);
      }
      state4 = index;
      if (index == 0xffffffff)
      {
        state4 = 0xffffffff;
        entry4 = 0;
      }
    }
  }
  GT_STORE_P(frame.f_60 , 0);
  state2 = 0xffffffff;
  if (entry3 != 0)
  {
    state2 = state5;
    GT_STORE_P(frame.f_60 , entry3);
    if (state5 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry3->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry3->f_c)))
      {
        state2 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry3->f_8)->f_0;
      }
      else
      {
        state2 = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr5, entry3->f_0)->f_24)(entry3, 0, 0, 0);
      }
      state5 = state2;
      GT_STORE_P(frame.f_60 , entry3);
      if (state2 == 0xffffffff)
      {
        state5 = 0xffffffff;
        GT_STORE_P(frame.f_60 , 0);
      }
    }
  }
  if (index == 0xffffffff)
  {
    if (state2 == 0xffffffff)
    {
      state3 = ((u8) entry5->f_10);
      goto label_1;
    }
  }
  else
    if (state2 != 0xffffffff)
  {
    state3 = ((u8) entry5->f_10);
    label_1:
    handle2 = 0;

    handle = R8U_P(1);
    frame.f_4c = 0;
    goto label_2;
  }
  handle2 = R8U_P(-1);
  if ((entry4 != 0) && ((handle2 = R8U_P((s32) ((s8) state4)), state4 == 0xffffffff)))
  {
    if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
    {
      state4 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)->f_0;
    }
    else
    {
      state4 = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_24)(entry4, 0, 0, 0);
    }
    handle2 = R8U_P((s32) ((s8) state4));
    if (state4 == 0xffffffff)
    {
      entry4 = 0;
      handle2 = R8U_P(-1);
    }
  }
  handle = R8U_P(entry5->f_4b != R8U_A(handle2));
  if (handle)
  {
    state3 = ((u8) entry5->f_10);
    if (R8U_A(handle2) == (*handle6))
      goto label_3;
  }
  else
  {
    state3 = ((u8) entry5->f_10);
    label_3:
    if (state3 == '\0')
    {
      if (R8U_A(handle2) != entry5->f_24)
        goto label_4;
    }
    else
      if (R8U_A(handle2) != entry5->f_25)
    {
      if (R8U_A(handle2) == entry5->f_24)
      {
        frame.f_4c = 0;
        goto label_5;
      }
      label_4:
      handle5 = R8U_P(0x2b);

      handle3 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
      index = (*((s32 *) R8U_P(R8U_P(R8U_A(handle3) + (-0xc))))) + 1;
      if (handle)
      {
        handle5 = R8U_P(0x2d);
      }
      if (((*((u32 *) R8U_P(R8U_P(R8U_A(handle3) + (-8))))) < index) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(handle3) + (-4)))))))
      {
        gen_callee_00471840(GT_LOAD_P(s32, frame.f_44), index);
        handle3 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
        offset = *((s32 *) R8U_P(R8U_P(R8U_A(handle3) + (-0xc))));
      }
      else
      {
        offset = *((s32 *) R8U_P(R8U_P(R8U_A(handle3) + (-0xc))));
      }
      state2 = 0xffffffff;
      *((u8 *) R8U_P(R8U_P(R8U_A(handle3) + offset))) = R8U_A(handle5);
      handle3 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
      *((u32 *) R8U_P(R8U_P(R8U_A(handle3) + (-4)))) = 0;
      *((u32 *) R8U_P(R8U_P(R8U_A(handle3) + (-0xc)))) = index;
      *((u8 *) R8U_P(R8U_P(R8U_A(handle3) + index))) = (u8) R8U_A(gen_u8_004d7e28);
      if (entry4 != 0)
      {
        handle4 = GT_LOAD_P(void, entry4->f_c);
        if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A(handle4))
        {
          GT_STORE_P(entry4->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) + 1)));
        }
        else
        {
          GT_LOAD_FN(GenVfn_004644a4_2, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_28)(entry4);
          handle4 = GT_LOAD_P(void, entry4->f_c);
        }
        if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A(handle4))
        {
          state2 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)->f_0;
        }
        else
        {
          state2 = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_24)(entry4, 0, 0, 0);
        }
        state4 = state2;
        if (state2 == 0xffffffff)
        {
          state4 = 0xffffffff;
          entry4 = 0;
        }
      }
      index = 0xffffffff;
      if (GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60) != 0)
      {
        if (state5 == 0xffffffff)
        {
          if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[3]))
          {
            state5 = (u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[2]));
          }
          else
          {
            state5 = GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))))->f_24)(GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60));
          }
          if (state5 == 0xffffffff)
          {
            GT_STORE_P(frame.f_60 , 0);
            index = 0xffffffff;
          }
          else
          {
            index = state5;
          }
        }
        else
        {
          index = state5;
        }
      }
      if (state2 == 0xffffffff)
      {
        if (index != 0xffffffff)
          goto label_6;
        state3 = ((u8) entry5->f_10);
      }
      else
      {
        if (index == 0xffffffff)
        {
          label_6:
          handle2 = R8U_P(-1);

          if ((entry4 != 0) && ((handle2 = R8U_P((s32) ((s8) state4)), state4 == 0xffffffff)))
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
            {
              state4 = (u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8));
            }
            else
            {
              state4 = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_24)(entry4, 0, 0, 0);
            }
            handle2 = R8U_P((s32) ((s8) state4));
            if (state4 == 0xffffffff)
            {
              state3 = ((u8) entry5->f_10);
              entry4 = 0;
              handle2 = R8U_P(-1);
              goto label_7;
            }
          }
          state3 = ((u8) entry5->f_10);
          goto label_7;
        }
        state3 = ((u8) entry5->f_10);
      }
      handle = R8U_P(1);
      frame.f_4c = 0;
      label_2:
      if (state3 == '\0')
      {
        GT_STORE_P(frame.f_6c , (void *) gen_arru8_005734a4);
      }
      else
      {
        GT_STORE_P(frame.f_6c , (void *) gen_arru8_005734a4);
        gen_callee2_00471840(&frame.f_6c, 0x20);
      }

      GT_STORE_P(frame.f_5c , &entry5->f_4e);
      if (handle)
      {
        frame.f_54 = 0;
        frame.f_50 = 0;
        frame.f_58 = 0;
        handle = R8U_P(1);
      }
      else
      {
        state3 = ((u8) entry5->f_10);
        frame.f_40 = R8U_A(gen_u8_004d7e28);
        frame.f_50 = 0;
        frame.f_54 = 0;
        frame.f_58 = 0;
        label_8:
        if (state3 == '\0')
        {
          handle3 = R8U_P((s32) entry5->f_24);
          goto label_9;
        }

        state3 = entry5->f_25;
        label_10:
        if (R8U_A(handle2) != state3)
        {
          handle3 = R8U_P((s32) entry5->f_24);
          goto label_9;
        }

        if (frame.f_50 == 0)
        {
          if (frame.f_54 == 0)
          {
            if (frame.f_58 != 0)
            {
              handle5 = R8U_P((u8) frame.f_58);
              index = (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc))))) + 1;
              if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-8))))) < index) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-4)))))))
              {
                gen_callee2_00471840(&frame.f_6c, index);
                handle2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc)))));
              }
              else
              {
                handle2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc)))));
              }
              frame.f_50 = 0;
              GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c))[R8U_A(handle2)], (void *) handle5);
              frame.f_54 = 0;
              frame.f_58 = 0;
              cursor = (void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c);
              do
              {
                *((u32 *) R8U_P(R8U_P(R8U_A((void *) cursor) + (-4)))) = 0;
                *((u32 *) R8U_P(R8U_P(R8U_A((void *) cursor) + (-0xc)))) = index;
                cursor[(s32) index] = frame.f_40;
                label_11:
                index = 0xffffffff;

                if (entry4 != 0)
                {
                  handle4 = GT_LOAD_P(void, entry4->f_c);
                  if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A(handle4))
                  {
                    GT_STORE_P(entry4->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) + 1)));
                  }
                  else
                  {
                    GT_LOAD_FN(GenVfn_004644a4_2, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_28)(entry4);
                    handle4 = GT_LOAD_P(void, entry4->f_c);
                  }
                  if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A(handle4))
                  {
                    index = (u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8));
                  }
                  else
                  {
                    index = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_24)(entry4, 0, 0, 0);
                  }
                  state4 = index;
                  if (index == 0xffffffff)
                  {
                    state4 = 0xffffffff;
                    entry4 = 0;
                  }
                }
                state2 = 0xffffffff;
                if (GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60) != 0)
                {
                  if (state5 == 0xffffffff)
                  {
                    if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[3]))
                    {
                      state5 = (u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[2]));
                    }
                    else
                    {
                      state5 = GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))))->f_24)(GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60));
                    }
                    if (state5 == 0xffffffff)
                    {
                      state2 = 0xffffffff;
                      GT_STORE_P(frame.f_60 , 0);
                    }
                    else
                    {
                      state2 = state5;
                    }
                  }
                  else
                  {
                    state2 = state5;
                  }
                }
                if (index == 0xffffffff)
                {
                  if (state2 == 0xffffffff)
                    goto label_12;
                }
                else
                  if (state2 != 0xffffffff)
                {
                  label_12:
                  handle = R8U_P(1);

                  goto label_13;
                }
                handle2 = R8U_P(-1);
                if ((entry4 == 0) || ((handle2 = R8U_P((s32) ((s8) state4)), state4 != 0xffffffff)))
                {
                  label_14:
                  state3 = ((u8) entry5->f_10);

                }
                else
                {
                  if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
                  {
                    state4 = (u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8));
                  }
                  else
                  {
                    state4 = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_24)(entry4, 0, 0, 0);
                  }
                  handle2 = R8U_P((s32) ((s8) state4));
                  if (state4 != 0xffffffff)
                    goto label_14;
                  state3 = ((u8) entry5->f_10);
                  entry4 = 0;
                  handle2 = R8U_P(-1);
                }
                if (state3 != '\0')
                {
                  state3 = entry5->f_25;
                  goto label_10;
                }
                handle3 = R8U_P((s32) entry5->f_24);
                label_9:
                if (R8U_A(handle2) == R8U_A(handle3))
                {
                  if (frame.f_50 != 0)
                    goto label_15;
                  if (frame.f_54 != 0)
                    goto label_16;
                  if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc))))) != 0)
                  {
                    index = (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc))))) + 1;
                    handle5 = R8U_P((u8) frame.f_58);
                    if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-8))))) < index) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-4)))))))
                    {
                      gen_callee2_00471840(&frame.f_6c, index);
                      handle2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc)))));
                    }
                    else
                    {
                      handle2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc)))));
                    }
                    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c))[R8U_A(handle2)], (void *) handle5);
                    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-4)))) = 0;
                    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc)))) = index;
                    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c))[(s32) index], R8U_P(frame.f_40));
                  }
                  handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                  index = (*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc))))) + 1;
                  if (((*((u32 *) R8U_P(R8U_P(R8U_A(handle2) + (-8))))) < index) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-4)))))))
                  {
                    gen_callee_00471840(GT_LOAD_P(s32, frame.f_44), index);
                    handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                    handle3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))));
                  }
                  else
                  {
                    handle3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))));
                  }
                  *((u8 *) R8U_P(R8U_P(R8U_A(handle2) + R8U_A(handle3)))) = 0x2e;
                  frame.f_50 = 1;
                  handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                  frame.f_54 = 0;
                  *((u32 *) R8U_P(R8U_P(R8U_A(handle2) + (-4)))) = 0;
                  *((u32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))) = index;
                  *((u8 *) R8U_P(R8U_P(R8U_A(handle2) + index))) = frame.f_40;
                  goto label_11;
                }

                handle3 = gen_callee2_00375998(GT_LOAD_P(void, frame.f_5c), handle2, 10);
                if (handle3 == 0)
                {
                  if (((R8U_A(handle2) != entry5->f_5c) && (R8U_A(handle2) != entry5->f_62)) || (frame.f_4c == 0))
                  {
                    handle = 0;
                    goto label_13;
                  }
                  if (frame.f_54 != 0)
                  {
                    handle = 0;
                    frame.f_54 = 1;
                    goto label_13;
                  }
                  if (((*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc))))) != 0) && (frame.f_50 == 0))
                  {
                    index = (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc))))) + 1;
                    handle5 = R8U_P((u8) frame.f_58);
                    if (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-8))))) < index) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-4)))))))
                    {
                      gen_callee2_00471840(&frame.f_6c, index);
                      handle2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc)))));
                    }
                    else
                    {
                      handle2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc)))));
                    }
                    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c))[R8U_A(handle2)], (void *) handle5);
                    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-4)))) = 0;
                    *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc)))) = index;
                    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c))[(s32) index], R8U_P(frame.f_40));
                  }
                  handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                  index = (*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc))))) + 1;
                  if (((*((u32 *) R8U_P(R8U_P(R8U_A(handle2) + (-8))))) < index) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-4)))))))
                  {
                    gen_callee_00471840(GT_LOAD_P(s32, frame.f_44), index);
                    handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                    handle3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))));
                  }
                  else
                  {
                    handle3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))));
                  }
                  *((u8 *) R8U_P(R8U_P(R8U_A(handle2) + R8U_A(handle3)))) = 0x65;
                  handle5 = R8U_P(gen_u8_004d7e28);
                  state2 = 0xffffffff;
                  handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                  *((u32 *) R8U_P(R8U_P(R8U_A(handle2) + (-4)))) = 0;
                  *((u32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))) = index;
                  *((u8 *) R8U_P(R8U_P(R8U_A(handle2) + index))) = R8U_A(handle5);
                  if (entry4 != 0)
                  {
                    handle4 = GT_LOAD_P(void, entry4->f_c);
                    if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A(handle4))
                    {
                      GT_STORE_P(entry4->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) + 1)));
                    }
                    else
                    {
                      GT_LOAD_FN(GenVfn_004644a4_2, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_28)(entry4);
                      handle4 = GT_LOAD_P(void, entry4->f_c);
                    }
                    if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A(handle4))
                    {
                      state2 = (u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8));
                    }
                    else
                    {
                      state2 = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_24)(entry4, 0, 0, 0xffffffff);
                    }
                    state4 = state2;
                    if (state2 == 0xffffffff)
                    {
                      state4 = 0xffffffff;
                      entry4 = 0;
                    }
                  }
                  index = 0xffffffff;
                  if (GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60) != 0)
                  {
                    index = state5;
                    if (state5 == 0xffffffff)
                    {
                      if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[3]))
                      {
                        index = (u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[2]));
                      }
                      else
                      {
                        index = GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))))->f_24)(GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60));
                      }
                      state5 = index;
                      if (index == 0xffffffff)
                      {
                        state5 = 0xffffffff;
                        GT_STORE_P(frame.f_60 , 0);
                      }
                    }
                  }
                  if (state2 == 0xffffffff)
                  {
                    if (index == 0xffffffff)
                      goto label_17;
                  }
                  else
                    if (index != 0xffffffff)
                  {
                    label_17:
                    handle = R8U_P(1);

                    frame.f_54 = 1;
                    goto label_13;
                  }
                  handle2 = R8U_P(-1);
                  if ((entry4 != 0) && ((handle2 = R8U_P((s32) ((s8) state4)), state4 == 0xffffffff)))
                  {
                    if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
                    {
                      state4 = (u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8));
                    }
                    else
                    {
                      state4 = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_24)(entry4, 0, 0, 0);
                    }
                    handle2 = R8U_P((s32) ((s8) state4));
                    if (state4 == 0xffffffff)
                    {
                      entry4 = 0;
                      handle2 = R8U_P(-1);
                    }
                  }
                  handle = R8U_P(entry5->f_4b == R8U_A(handle2));
                  if (handle)
                  {
                    state3 = ((u8) entry5->f_10);
                    label_18:
                    if (state3 == '\0')
                    {
                      state = entry5->f_24;
                    }
                    else
                    {
                      if (R8U_A(handle2) == entry5->f_25)
                        goto label_19;
                      state = entry5->f_24;
                    }

                    if (R8U_A(handle2) != state)
                    {
                      handle5 = R8U_P(0x2b);
                      handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                      index = (*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc))))) + 1;
                      if (!handle)
                      {
                        handle5 = R8U_P(0x2d);
                      }
                      if (((*((u32 *) R8U_P(R8U_P(R8U_A(handle2) + (-8))))) < index) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-4)))))))
                      {
                        gen_callee_00471840(GT_LOAD_P(s32, frame.f_44), index);
                        handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                        handle3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))));
                      }
                      else
                      {
                        handle3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))));
                      }
                      result = (u8) R8U_A(gen_u8_004d7e28);
                      *((u8 *) R8U_P(R8U_P(R8U_A(handle2) + R8U_A(handle3)))) = R8U_A(handle5);
                      frame.f_4c = 1;
                      handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                      frame.f_54 = 1;
                      *((u32 *) R8U_P(R8U_P(R8U_A(handle2) + (-4)))) = 0;
                      *((u32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))) = index;
                      *((u8 *) R8U_P(R8U_P(R8U_A(handle2) + index))) = result;
                      goto label_11;
                    }
                  }
                  else
                  {
                    state3 = ((u8) entry5->f_10);
                    if (R8U_A(handle2) == (*handle6))
                      goto label_18;
                  }
                  label_19:
                  frame.f_4c = 1;

                  frame.f_54 = 1;
                  goto label_8;
                }
                handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                index = (*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc))))) + 1;
                handle5 = R8U_P(GT_LOAD_P(u32, gen_ptr_004dce14)[R8U_A(handle3) - ((s32) R8U_A(handle6))]);
                if (((*((u32 *) R8U_P(R8U_P(R8U_A(handle2) + (-8))))) < index) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-4)))))))
                {
                  gen_callee_00471840(GT_LOAD_P(s32, frame.f_44), index);
                  handle2 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
                  handle3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))));
                }
                else
                {
                  handle3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc)))));
                }
                frame.f_58 = frame.f_58 + 1;
                *((u8 *) R8U_P(R8U_P(R8U_A(handle2) + R8U_A(handle3)))) = R8U_A(handle5);
                frame.f_4c = 1;
                cursor = (u8 *) R8U_P(R8U_P(*GT_LOAD_P(s32, frame.f_44)));
              }
              while (1);
            }
            handle = 0;
            frame.f_54 = 0;
            frame.f_50 = 0;
            *GT_LOAD_P(u32, frame.f_48) = (*GT_LOAD_P(u32, frame.f_48)) | 4;
          }
          else
          {
            label_16:
            handle = 0;

            frame.f_54 = 1;
            frame.f_50 = 0;
          }
        }
        else
        {
          label_15:
          handle = 0;

          frame.f_50 = 1;
        }
      }
      label_13:
      if ((*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc))))) != 0)
      {
        if ((frame.f_50 == 0) && (frame.f_54 == 0))
        {
          state5 = (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc))))) + 1;
          handle5 = R8U_P((u8) frame.f_58);
          if (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-8))))) < state5) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-4)))))))
          {
            gen_callee2_00471840(&frame.f_6c, state5);
          }
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c))[*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc))))], (void *) handle5);
          *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-4)))) = 0;
          *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc)))) = state5;
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c))[(s32) state5], R8U_P(gen_u8_004d7e28));
        }
        handle2 = gen_callee_0035c568(GT_LOAD_P(s8, entry5->f_8), entry5->f_c, &frame.f_6c);
        if (handle2 == 0)
        {
          *GT_LOAD_P(u32, frame.f_48) = (*GT_LOAD_P(u32, frame.f_48)) | 4;
        }
      }

      if (handle)
      {
        *GT_LOAD_P(u32, frame.f_48) = (*GT_LOAD_P(u32, frame.f_48)) | 2;
      }
      entry = (GenObj_t31_004644a4_ptr3 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-0xc)));
      GT_STORE_P(frame.f_68 , entry4);
      frame.f_64 = state4;
      if ((R8U_A(entry) != R8U_A(gen_arru32_00573498)) && ((handle2 = gen_callee2_0035c804(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr3, frame.f_6c)) + (-4)), 0xffffffff), R8U_A(handle2) < 1)))
      {
        gen_callee_00470884(entry);
      }
      return (((u64) frame.f_64) << 32) | ((u32) R8U_A(GT_LOAD_P(GenObj_t31_004644a4_ptr6, frame.f_68)));
    }

  }
  label_7:
  frame.f_4c = 0;

  label_5:
  do
  {
    if (state3 == '\0')
    {
      state = entry5->f_24;
    }
    else
    {
      handle = 0;
      if (R8U_A(handle2) == entry5->f_25)
        goto label_2;
      state = entry5->f_24;
    }
    handle = 0;
    if ((R8U_A(handle2) == state) || (R8U_A(handle2) != entry5->f_4e))
      goto label_2;
    if (frame.f_4c == 0)
    {
      handle3 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
      index = (*((s32 *) R8U_P(R8U_P(R8U_A(handle3) + (-0xc))))) + 1;
      if (((*((u32 *) R8U_P(R8U_P(R8U_A(handle3) + (-8))))) < index) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(handle3) + (-4)))))))
      {
        gen_callee_00471840(GT_LOAD_P(s32, frame.f_44), index);
        handle3 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
        offset = *((s32 *) R8U_P(R8U_P(R8U_A(handle3) + (-0xc))));
      }
      else
      {
        offset = *((s32 *) R8U_P(R8U_P(R8U_A(handle3) + (-0xc))));
      }
      *((u8 *) R8U_P(R8U_P(R8U_A(handle3) + offset))) = 0x30;
      frame.f_4c = 1;
      handle3 = R8U_P(*GT_LOAD_P(s32, frame.f_44));
      *((u32 *) R8U_P(R8U_P(R8U_A(handle3) + (-4)))) = 0;
      *((u32 *) R8U_P(R8U_P(R8U_A(handle3) + (-0xc)))) = index;
      *((u8 *) R8U_P(R8U_P(R8U_A(handle3) + index))) = (u8) R8U_A(gen_u8_004d7e28);
    }
    index = 0xffffffff;
    if (entry4 != 0)
    {
      handle4 = GT_LOAD_P(void, entry4->f_c);
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A(handle4))
      {
        GT_STORE_P(entry4->f_8 , R8U_P((s32) (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) + 1)));
      }
      else
      {
        GT_LOAD_FN(GenVfn_004644a4_2, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_28)(entry4);
        handle4 = GT_LOAD_P(void, entry4->f_c);
      }
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A(handle4))
      {
        index = (u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8));
      }
      else
      {
        index = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_24)(entry4, 0, 0, 0);
      }
      state4 = index;
      if (index == 0xffffffff)
      {
        state4 = 0xffffffff;
        entry4 = 0;
      }
    }
    state2 = 0xffffffff;
    if (GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60) != 0)
    {
      state2 = state5;
      if (state5 == 0xffffffff)
      {
        if (R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[2]) < R8U_A(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[3]))
        {
          state2 = (u32) *((u8 *) R8U_P(((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))[2]));
        }
        else
        {
          state2 = GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*((u32 *) GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60))))->f_24)(GT_LOAD_P(GenObj_t31_004644a4_ptr5, frame.f_60), 0, 0, 0xffffffff);
        }
        state5 = state2;
        if (state2 == 0xffffffff)
        {
          state5 = 0xffffffff;
          GT_STORE_P(frame.f_60 , 0);
        }
      }
    }
    if (index == 0xffffffff)
    {
      if (state2 == 0xffffffff)
        break;
    }
    else
      if (state2 != 0xffffffff)
    {
      state3 = ((u8) entry5->f_10);
      goto label_20;
    }
    handle2 = R8U_P(-1);
    if ((entry4 != 0) && ((handle2 = R8U_P((s32) ((s8) state4)), state4 == 0xffffffff)))
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
      {
        state4 = (u32) *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004644a4_2, entry4->f_8));
      }
      else
      {
        state4 = GT_LOAD_FN(GenVfn_004644a4_1, GT_LOAD_P(GenVt_004644a4_ptr6, entry4->f_0)->f_24)(entry4, 0, 0, 0);
      }
      handle2 = R8U_P((s32) ((s8) state4));
      if (state4 == 0xffffffff)
      {
        state3 = ((u8) entry5->f_10);
        entry4 = 0;
        handle2 = R8U_P(-1);
        goto label_5;
      }
    }
    state3 = ((u8) entry5->f_10);
  }
  while (1);

  state3 = ((u8) entry5->f_10);
  label_20:
  handle = R8U_P(1);

  goto label_2;
}
