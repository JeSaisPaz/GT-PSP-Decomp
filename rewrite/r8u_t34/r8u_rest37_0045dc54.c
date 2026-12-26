/* GT PSP EBOOT 0x0045dc54 - leaf helper */
#include "r8u_t34.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u64 r8u_rest37_0045dc54(u32 value, GenObj_rest37_arg1_3d89ef *object2, GenObj_rest37_arg2_8fefec *object3, u8 *value4, u32 *object5, u32 value6)
{
  GenFrame_0045dc54 frame;
  u8 word;
  void *handle;
  s32 offset;
  u32 word2;
  void *cursor;
  GenObj_rest37_0045dc54_ptr *entry;
  u32 state;
  u32 state2;
  s32 state3;
  void *handle2;
  u32 *handle3;
  u32 offset2;
  u32 offset3;
  GenObj_rest37_0045dc54_ptr3 *entry2;
  u32 state4;
  GenObj_rest37_0045dc54_tmp10 *entry3;
  GenObj_rest37_0045dc54_ptr4 *entry4;
  GenObj_rest37_0045dc54_ptr5 *entry5;
  u32 word3;
  (void) value;
  handle3 = (void *) R8U_P(R8U_P(R8U_A(value4) + 0x6c));
  entry4 = GT_LOAD_P(GenObj_rest37_0045dc54_ptr4, object3->f_0);
  state4 = object3->f_4;
  entry5 = GT_LOAD_P(GenObj_rest37_0045dc54_ptr5, object2->f_0);
  offset3 = object2->f_4;
  GT_STORE_P(frame.f_48 , (void *) value4);
  GT_STORE_P(frame.f_44 , object5);
  frame.f_40 = value6;
  GT_STORE_P(frame.f_58 , R8U_P(gen_callee_b68ce4_00360c80(handle3)));
  offset = gen_callee_acb036_003582b0(gen_arrs32_00573494);
  frame.f_38 = 0;
  frame.f_34 = 0;
  entry2 = (GenObj_rest37_0045dc54_ptr3 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_2, GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_1, frame.f_48)->f_6c)->f_c + (offset * 4)));
  entry3 = GT_LOAD_P(GenObj_rest37_0045dc54_tmp10, entry2->f_0);
  if (entry3 == 0)
  {
    entry = gen_callee_0c0786_0035e344(0x44);
    GT_STORE_P(entry->f_0 , gen_tbl_004d7ab8);
    entry->f_4 = 0;
    entry->f_8 = 0;
    entry->f_c = 0;
    entry->f_10 = 0;
    entry->f_11 = 0;
    entry->f_12 = 0;
    entry->f_14 = 0;
    entry->f_18 = 0;
    entry->f_1c = 0;
    entry->f_20 = 0;
    entry->f_24 = 0;
    entry->f_28 = 0;
    entry->f_2c = 0;
    entry->f_30 = 0;
    entry->f_34 = 0;
    entry->f_43 = 0;
    gen_callee_844b6d_0045d4e4(entry, handle3);
    gen_callee_ab6e8e_003582f8(*handle3, entry, offset);
    entry3 = GT_LOAD_P(GenObj_rest37_0045dc54_tmp10, entry2->f_0);
  }
  GT_STORE_P(frame.f_5c , R8U_P(R8U_A((void *) entry3) + 0x38));
  if ((entry3->f_20 == 0) || ((frame.f_68 = 1, entry3->f_28 == 0)))
  {
    handle = R8U_P(((u8) entry3->f_10));
    frame.f_68 = 0;
  }
  else
  {
    handle = R8U_P(((u8) entry3->f_10));
  }
  if (R8U_A(handle) == '\0')
  {
    GT_STORE_P(frame.f_a0 , gen_arru8_005734a4);
  }
  else
  {
    GT_STORE_P(frame.f_a0 , gen_arru8_005734a4);
    gen_callee_46638c_00471840(&frame.f_a0, 0x20);
  }
  GT_STORE_P(frame.f_9c , (void *) gen_arru8_005734a4);
  gen_callee_46638c_00471840(&frame.f_9c, 0x20);
  word2 = entry3->f_34;
  frame.f_64 = 0;
  offset = 0;
  frame.f_98 = word2;
  word3 = frame.f_98;
  frame.f_98 = (((u32) frame.f_98) & 16777215) | ((((u32) ((s8) (((u32) word3) >> 0x18))) & 255) << 24);
  frame.f_54 = (s32) ((((u32) frame.f_98) >> 24) & 255);
  frame.f_98 = (((u32) frame.f_98) & 4294967040u) | ((((u32) ((s8) word3)) & 255) << 0);
  frame.f_4c = (s32) ((s8) frame.f_98);
  frame.f_98 = (((u32) frame.f_98) & 4278255615u) | ((((u32) ((s8) (((u32) word3) >> 0x10))) & 255) << 16);
  frame.f_50 = (s32) ((((u32) frame.f_98) >> 16) & 255);
  GT_STORE_P(frame.f_7c , R8U_P(R8U_A(GT_LOAD_P(void, frame.f_5c)) + 1));
  frame.f_6c = 0;
  frame.f_70 = 0;
  frame.f_78 = 0;
  frame.f_60 = 0;
  frame.f_98 = word3;
  label_1:
  offset2 = offset3;

  switch (*((u8 *) R8U_P(R8U_P(((s32) R8U_A(&frame.f_98)) + offset))))
  {
    case 0:
      frame.f_74 = 1;
      goto label_2;

    case 1:
      offset2 = 0xffffffff;
      if (entry5 != 0)
    {
      offset2 = offset3;
      if (offset3 == 0xffffffff)
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
        {
          offset2 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)->f_0;
        }
        else
        {
          offset2 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
        }
        offset3 = offset2;
        if (offset2 == 0xffffffff)
        {
          entry5 = 0;
          offset3 = 0xffffffff;
        }
      }
    }
      state = 0xffffffff;
      if (entry4 != 0)
    {
      state = state4;
      if (state4 == 0xffffffff)
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
        {
          state = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)->f_0;
        }
        else
        {
          state = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr4, entry4->f_0)->f_24)(entry4);
        }
        state4 = state;
        if (state == 0xffffffff)
        {
          state4 = 0xffffffff;
          entry4 = 0;
        }
      }
    }
      if (offset2 == 0xffffffff)
    {
      if (state != 0xffffffff)
        goto label_3;
    }
    else
      if (state == 0xffffffff)
    {
      label_3:
      offset2 = 0xffffffff;

      if ((entry5 != 0) && ((offset2 = (u32) ((s8) offset3), offset3 == 0xffffffff)))
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
        {
          offset3 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)->f_0;
        }
        else
        {
          offset3 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
        }
        offset2 = (u32) ((s8) offset3);
        if (offset3 == 0xffffffff)
        {
          entry5 = 0;
          offset2 = 0xffffffff;
        }
      }
      if (((*((u8 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_5, frame.f_58)->f_18 + (offset2 & 0xff))))) & 8) != 0)
      {
        frame.f_74 = 1;
        if (entry5 != 0)
        {
          if (((u32) R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8))) < ((u32) entry5->f_c))
          {
            offset3 = 0xffffffff;
            GT_STORE_P(entry5->f_8_ptr1 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) + 1));
            frame.f_74 = 1;
          }
          else
          {
            GT_LOAD_FN(GenVfn_0045dc54_2, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_28)(entry5);
            offset3 = 0xffffffff;
            frame.f_74 = 1;
          }
        }
        goto label_2;
      }
    }
      frame.f_74 = 0;
      label_2:
    offset2 = offset3;

      if (offset != 3)
    {
      do
      {
        offset2 = offset3;
        if (entry5 == 0)
          goto label_4;
        if (offset3 == 0xffffffff)
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
          {
            offset3 = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)->f_0;
          }
          else
          {
            offset3 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
          }
          if (offset3 == 0xffffffff)
          {
            entry5 = 0;
            offset2 = 0xffffffff;
          }
          else
          {
            offset2 = offset3;
          }
        }
        while (1)
        {
          state = 0xffffffff;
          if (entry4 != 0)
          {
            state = state4;
            if (state4 == 0xffffffff)
            {
              if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
              {
                state = (u32) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)->f_0;
              }
              else
              {
                state = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr4, entry4->f_0)->f_24)(entry4);
              }
              state4 = state;
              if (state == 0xffffffff)
              {
                state4 = 0xffffffff;
                entry4 = 0;
              }
            }
          }
          if (offset3 == 0xffffffff)
          {
            if (state == 0xffffffff)
              goto label_5;
          }
          else
            if (state != 0xffffffff)
            goto label_5;
          offset3 = 0xffffffff;
          if ((entry5 != 0) && ((offset3 = (u32) ((s8) offset2), offset2 == 0xffffffff)))
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
            {
              offset2 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
            }
            else
            {
              offset2 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
            }
            if (offset2 == 0xffffffff)
            {
              entry5 = 0;
              offset2 = 0xffffffff;
              offset3 = 0xffffffff;
            }
            else
            {
              offset3 = (u32) ((s8) offset2);
            }
          }
          if (((*((u8 *) R8U_P(R8U_P((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_5, frame.f_58)) + 0x18)))) + (offset3 & 0xff))))) & 8) == 0)
            goto label_5;
          if (entry5 != 0)
            break;
          label_4:
          offset3 = 0xffffffff;

        }

        if (((u32) R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8))) < ((u32) entry5->f_c))
        {
          offset3 = 0xffffffff;
          GT_STORE_P(entry5->f_8_ptr1 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) + 1));
        }
        else
        {
          GT_LOAD_FN(GenVfn_0045dc54_2, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_28)(entry5);
          offset3 = 0xffffffff;
        }
      }
      while (1);
    }
      break;

    case 2:
      if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_1, frame.f_48)) + 0xc)))) & 0x200) != 0)
    {
      frame.f_80 = entry3->f_18;
      goto label_6;
    }
      if (1 < frame.f_64)
    {
      frame.f_80 = entry3->f_18;
      goto label_6;
    }
      if (offset == 0)
    {
      frame.f_80 = entry3->f_18;
      goto label_6;
    }
      if (offset == 1)
    {
      if (frame.f_68 != 0)
      {
        frame.f_80 = entry3->f_18;
        goto label_6;
      }
      if ((frame.f_4c == 3) || (frame.f_50 == 1))
        goto label_7;
    }
    else
      if (offset == 2)
    {
      if (frame.f_54 == 4)
      {
        label_7:
        frame.f_80 = entry3->f_18;

        label_6:
        offset2 = 0;

        label_8:
        if (entry5 == 0)
        {
          state = 0xffffffff;
        }
        else
          if (offset3 == 0xffffffff)
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
          {
            state = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
          }
          else
          {
            state = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
          }
          if (state == 0xffffffff)
          {
            entry5 = 0;
            offset3 = 0xffffffff;
          }
          else
          {
            offset3 = state;
          }
        }
        else
        {
          state = offset3;
        }

        state2 = 0xffffffff;
        if (entry4 != 0)
        {
          state2 = state4;
          if (state4 == 0xffffffff)
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
            {
              state2 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)));
            }
            else
            {
              state2 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr4, entry4->f_0)->f_24)(entry4);
            }
            state4 = state2;
            if (state2 == 0xffffffff)
            {
              state4 = 0xffffffff;
              entry4 = 0;
            }
          }
        }
        if (state == 0xffffffff)
        {
          if (state2 == 0xffffffff)
            goto label_9;
        }
        else
          if (state2 != 0xffffffff)
        {
          if (offset2 == frame.f_80)
            goto label_10;
          goto label_11;
        }
        if (frame.f_80 <= offset2)
          goto label_9;
        handle = R8U_P(-1);
        if ((entry5 != 0) && ((handle = R8U_P((s8) offset3), offset3 == 0xffffffff)))
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
          {
            offset3 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
          }
          else
          {
            offset3 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
          }
          if (offset3 == 0xffffffff)
          {
            entry5 = 0;
            offset3 = 0xffffffff;
            handle = R8U_P(-1);
          }
          else
          {
            handle = R8U_P((s8) offset3);
          }
        }
        if (R8U_A(handle) != (*((s8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry3->f_14)) + offset2)))))
          goto label_9;
        if (entry5 == 0)
        {
          offset2 = offset2 + 1;
        }
        else
        {
          if (((u32) R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8))) < ((u32) entry5->f_c))
          {
            GT_STORE_P(entry5->f_8_ptr1 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) + 1));
          }
          else
          {
            GT_LOAD_FN(GenVfn_0045dc54_2, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_28)(entry5);
          }
          offset3 = 0xffffffff;
          offset2 = offset2 + 1;
        }
        goto label_8;
      }
      if (frame.f_68 != 0)
      {
        if (frame.f_54 == 3)
        {
          frame.f_80 = entry3->f_18;
          goto label_6;
        }
        goto label_12;
      }
      frame.f_74 = 1;
      break;
    }
      label_12:
    frame.f_74 = 1;

      break;

    case 3:
      if (entry3->f_20 != 0)
    {
      if (entry5 == 0)
      {
        offset2 = 0xffffffff;
      }
      else
        if (offset3 == 0xffffffff)
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
        {
          offset2 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
        }
        else
        {
          offset2 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
        }
        if (offset2 == 0xffffffff)
        {
          entry5 = 0;
          offset3 = 0xffffffff;
        }
        else
        {
          offset3 = offset2;
        }
      }
      else
      {
      }
      state = 0xffffffff;
      if (entry4 != 0)
      {
        if (state4 == 0xffffffff)
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
          {
            state4 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)));
          }
          else
          {
            state4 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr4, entry4->f_0)->f_24)(entry4);
          }
          if (state4 == 0xffffffff)
          {
            entry4 = 0;
            state = 0xffffffff;
          }
          else
          {
            state = state4;
          }
        }
        else
        {
          state = state4;
        }
      }
      if (offset2 == 0xffffffff)
      {
        if (state != 0xffffffff)
          goto label_13;
      }
      else
        if (state == 0xffffffff)
      {
        label_13:
        handle = R8U_P(-1);

        if ((entry5 != 0) && ((handle = R8U_P((s8) offset3), offset3 == 0xffffffff)))
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
          {
            offset3 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
          }
          else
          {
            offset3 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
          }
          handle = R8U_P((s8) offset3);
          if (offset3 == 0xffffffff)
          {
            entry5 = 0;
            handle = R8U_P(-1);
          }
        }
        if (R8U_A(handle) == (*GT_LOAD_P(s8, entry3->f_1c_ptr)))
        {
          frame.f_64 = entry3->f_20_u32;
          frame.f_74 = 1;
          offset2 = offset3;
          if (entry5 != 0)
          {
            if (((u32) R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8))) < ((u32) entry5->f_c))
            {
              GT_STORE_P(entry5->f_8_ptr1 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) + 1));
              frame.f_74 = 1;
              offset2 = 0xffffffff;
            }
            else
            {
              GT_LOAD_FN(GenVfn_0045dc54_2, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_28)(entry5);
              frame.f_74 = 1;
              offset2 = 0xffffffff;
            }
          }
          break;
        }
      }
    }
      if (entry3->f_28 == 0)
    {
      state3 = entry3->f_20;
    }
    else
    {
      if (entry5 == 0)
      {
        offset2 = 0xffffffff;
      }
      else
        if (offset3 == 0xffffffff)
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
        {
          offset2 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
        }
        else
        {
          offset2 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
        }
        if (offset2 == 0xffffffff)
        {
          entry5 = 0;
          offset3 = 0xffffffff;
        }
        else
        {
          offset3 = offset2;
        }
      }
      else
      {
        offset2 = offset3;
      }
      state = 0xffffffff;
      if (entry4 != 0)
      {
        if (state4 == 0xffffffff)
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
          {
            state4 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)));
          }
          else
          {
            state4 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr4, entry4->f_0)->f_24)(entry4);
          }
          if (state4 == 0xffffffff)
          {
            entry4 = 0;
            state = 0xffffffff;
          }
          else
          {
            state = state4;
          }
        }
        else
        {
          state = state4;
        }
      }
      if (offset2 == 0xffffffff)
      {
        if (state != 0xffffffff)
          goto label_14;
      }
      else
      {
        if (state != 0xffffffff)
        {
          state3 = entry3->f_20;
          goto label_15;
        }
        label_14:
        handle = R8U_P(-1);

        if ((entry5 != 0) && ((handle = R8U_P((s8) offset3), offset3 == 0xffffffff)))
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
          {
            offset3 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
          }
          else
          {
            offset3 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
          }
          handle = R8U_P((s8) offset3);
          if (offset3 == 0xffffffff)
          {
            entry5 = 0;
            handle = R8U_P(-1);
          }
        }
        if (R8U_A(handle) == (*GT_LOAD_P(s8, entry3->f_24_ptr)))
        {
          frame.f_64 = entry3->f_28_u32;
          if (entry5 == 0)
          {
            frame.f_60 = 1;
            frame.f_74 = 1;
            offset2 = offset3;
          }
          else
            if (((u32) R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8))) < ((u32) entry5->f_c))
          {
            GT_STORE_P(entry5->f_8_ptr1 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) + 1));
            frame.f_60 = 1;
            frame.f_74 = 1;
            offset2 = 0xffffffff;
          }
          else
          {
            GT_LOAD_FN(GenVfn_0045dc54_2, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_28)(entry5);
            frame.f_60 = 1;
            frame.f_74 = 1;
            offset2 = 0xffffffff;
          }
          break;
        }
      }
      state3 = entry3->f_20;
    }
      label_15:
    offset2 = offset3;

      if ((state3 == 0) || (entry3->f_28 != 0))
    {
      if (frame.f_68 == 0)
      {
        frame.f_74 = 1;
      }
      else
      {
        frame.f_74 = 0;
      }
    }
    else
    {
      frame.f_60 = 1;
      frame.f_74 = 1;
    }
      break;

    case 4:
      if (entry5 == 0)
      goto label_16;
      label_17:
    if (offset3 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
      {
        offset2 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
      }
      else
      {
        offset2 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
      }
      if (offset2 == 0xffffffff)
      {
        entry5 = 0;
        offset3 = 0xffffffff;
      }
      else
      {
        offset3 = offset2;
      }
    }
    else
    {
      offset2 = offset3;
    }

      do
    {
      state = 0xffffffff;
      if (entry4 != 0)
      {
        if (state4 == 0xffffffff)
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
          {
            state4 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)));
          }
          else
          {
            state4 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr4, entry4->f_0)->f_24)(entry4);
          }
          if (state4 == 0xffffffff)
          {
            entry4 = 0;
            state = 0xffffffff;
          }
          else
          {
            state = state4;
          }
        }
        else
        {
          state = state4;
        }
      }
      if (offset2 != 0xffffffff)
      {
        if (state == 0xffffffff)
          goto label_18;
        label_19:
        frame.f_74 = 1;

        label_20:
        offset2 = offset3;

        if ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(s8, frame.f_9c)) + (-0xc))))) == 0)
        {
          frame.f_74 = 0;
        }
        break;
      }
      if (state == 0xffffffff)
        goto label_19;
      label_18:
      state3 = -1;

      if ((entry5 != 0) && ((state3 = (s32) ((s8) offset3), offset3 == 0xffffffff)))
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
        {
          offset3 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
        }
        else
        {
          offset3 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
        }
        state3 = (s32) ((s8) offset3);
        if (offset3 == 0xffffffff)
        {
          entry5 = 0;
          state3 = -1;
        }
      }
      cursor = gen_callee_b7963d_00375998(GT_LOAD_P(void, frame.f_7c), state3, 10);
      if (cursor == 0)
      {
        if (entry3->f_11 == state3)
        {
          if (frame.f_78 == 0)
          {
            frame.f_78 = 1;
            frame.f_6c = frame.f_70;
            frame.f_70 = 0;
            goto label_21;
          }
          handle = R8U_P(((u8) entry3->f_10));
        }
        else
        {
          handle = R8U_P(((u8) entry3->f_10));
        }
        if (((R8U_A(handle) == '\0') || (entry3->f_12 != state3)) || (frame.f_78 != 0))
          goto label_19;
        if (frame.f_70 != 0)
        {
          offset2 = (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_a0)) + (-0xc))))) + 1;
          handle2 = R8U_P((u8) frame.f_70);
          if (((*((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_a0)) + (-8))))) < offset2) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, frame.f_a0)) + (-4)))))))
          {
            gen_callee_46638c_00471840(&frame.f_a0, offset2);
            state3 = *((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-0xc))));
          }
          else
          {
            state3 = *((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-0xc))));
          }
          GT_LOAD_P(u8, frame.f_a0)[state3] = (void *) handle2;
          frame.f_70 = 0;
          *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-4)))) = 0;
          *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-0xc)))) = offset2;
          frame.f_78 = 0;
          GT_LOAD_P(u8, frame.f_a0)[(s32) offset2] = gen_u8_004d7e28;
          goto label_21;
        }
        frame.f_74 = 0;
        frame.f_78 = frame.f_70;
        goto label_20;
      }
      offset2 = (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-0xc))))) + 1;
      handle = R8U_P(GT_LOAD_P(u32, gen_ptr_004dce18)[cursor - GT_LOAD_P(void, frame.f_5c)]);
      if (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-8))))) < offset2) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-4)))))))
      {
        gen_callee_46638c_00471840(&frame.f_9c, offset2);
        state3 = *((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-0xc))));
      }
      else
      {
        state3 = *((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-0xc))));
      }
      GT_LOAD_P(s8, frame.f_9c)[state3] = (void *) handle;
      frame.f_70 = frame.f_70 + 1;
      GT_LOAD_P(s8, frame.f_9c)[-4] = R8U_P('\0');
      GT_LOAD_P(s8, frame.f_9c)[-3] = R8U_P('\0');
      GT_LOAD_P(s8, frame.f_9c)[-2] = R8U_P('\0');
      GT_LOAD_P(s8, frame.f_9c)[-1] = R8U_P('\0');
      *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-0xc)))) = offset2;
      GT_LOAD_P(s8, frame.f_9c)[(s32) offset2] = gen_u8_004d7e28;
      label_21:
      if (entry5 != 0)
      {
        if (((u32) R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8))) < ((u32) entry5->f_c))
        {
          GT_STORE_P(entry5->f_8_ptr1 , R8U_P(R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) + 1));
          offset3 = 0xffffffff;
        }
        else
        {
          GT_LOAD_FN(GenVfn_0045dc54_2, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_28)(entry5);
          offset3 = 0xffffffff;
        }
      }

      if (entry5 != 0)
        goto label_17;
      label_16:
      offset2 = 0xffffffff;

    }
    while (1);

    default:
      goto label_12;

  }

  goto label_5;
  label_9:
  if (offset2 != frame.f_80)
  {
    label_11:
    if ((offset2 != 0) || (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_1, frame.f_48)) + 0xc)))) & 0x200) != 0))
    {
      frame.f_74 = 0;
      offset2 = offset3;
      goto label_5;
    }

  }

  label_10:
  frame.f_74 = 1;

  offset2 = offset3;
  label_5:
  offset = offset + 1;

  if ((offset == 4) || ((offset3 = offset2, frame.f_74 == 0)))
    goto label_22;
  goto label_1;
  label_22:
  if (frame.f_64 < 2)
  {
    if (frame.f_74 == 0)
      goto label_23;
    label_24:
    if ((1 < (*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-0xc)))))) && ((offset3 = gen_callee_2d5a04_0046f830(&frame.f_9c, 0x30, 0), offset3 != 0)))
    {
      if (offset3 == 0xffffffff)
      {
        offset3 = (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-0xc))))) - 1;
      }
      state = *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-0xc))));
      if (offset3 < (*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-0xc))))))
      {
        state = offset3;
      }
      gen_callee_27aeee_00470b68(&frame.f_9c, 0, state, 0);
    }

    if (frame.f_60 != 0)
    {
      if ((*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-4))))) < 0)
      {
        handle = R8U_P(*GT_LOAD_P(s8, frame.f_9c));
      }
      else
      {
        gen_callee_53185a_00471524(&frame.f_9c);
        handle = R8U_P(*GT_LOAD_P(s8, frame.f_9c));
      }
      if (R8U_A(handle) != '0')
      {
        if ((-1) < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(s8, frame.f_9c)) + (-4))))))
        {
          gen_callee_53185a_00471524(&frame.f_9c);
        }
        gen_callee_de71b8_00470fac(&frame.f_9c, 0, 0, 1, 0x2d);
        GT_LOAD_P(s8, frame.f_9c)[-4] = R8U_P(-1);
        GT_LOAD_P(s8, frame.f_9c)[-3] = R8U_P(-1);
        GT_LOAD_P(s8, frame.f_9c)[-2] = R8U_P(-1);
        GT_LOAD_P(s8, frame.f_9c)[-1] = R8U_P(-1);
      }
    }
    if ((*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-0xc))))) == 0)
    {
      label_25:
      word = 1;

    }
    else
    {
      handle2 = R8U_P((u8) frame.f_6c);
      if (frame.f_78 == 0)
      {
        handle2 = R8U_P((u8) frame.f_70);
      }
      offset3 = (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-0xc))))) + 1;
      if (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-8))))) < offset3) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-4)))))))
      {
        gen_callee_46638c_00471840(&frame.f_a0, offset3);
        offset = *((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-0xc))));
      }
      else
      {
        offset = *((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-0xc))));
      }
      GT_LOAD_P(u8, frame.f_a0)[offset] = (void *) handle2;
      *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-4)))) = 0;
      *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_a0)) + (-0xc)))) = offset3;
      GT_LOAD_P(u8, frame.f_a0)[(s32) offset3] = gen_u8_004d7e28;
      offset = gen_callee_5ddf53_0035c568(GT_LOAD_P(s8, entry3->f_8), entry3->f_c, &frame.f_a0);
      word = 0;
      if (offset != 0)
        goto label_25;
    }
    if ((((frame.f_78 != 0) && (0 < entry3->f_2c)) && (entry3->f_2c != frame.f_70)) || (!word))
      goto label_23;
    gen_callee_103adc_fix60315e_004726e8(R8U_P(frame.f_40), &frame.f_9c);
  }
  else
  {
    if (frame.f_74 != 0)
    {
      if (frame.f_60 == 0)
      {
        offset = entry3->f_1c;
      }
      else
      {
        offset = entry3->f_24;
      }
      offset3 = 1;
      if (entry5 == 0)
        goto label_26;
      label_27:
      if (offset2 == 0xffffffff)
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
        {
          state = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
        }
        else
        {
          state = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
        }
        if (state == 0xffffffff)
        {
          entry5 = 0;
          offset2 = 0xffffffff;
        }
        else
        {
          offset2 = state;
        }
      }
      else
      {
        state = offset2;
      }

      do
      {
        state2 = 0xffffffff;
        if (entry4 != 0)
        {
          if (state4 == 0xffffffff)
          {
            if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
            {
              state4 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)));
            }
            else
            {
              state4 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr4, entry4->f_0)->f_24)(entry4);
            }
            if (state4 == 0xffffffff)
            {
              entry4 = 0;
              state2 = 0xffffffff;
            }
            else
            {
              state2 = state4;
            }
          }
          else
          {
            state2 = state4;
          }
        }
        if (state == 0xffffffff)
        {
          if (state2 == 0xffffffff)
          {
            label_28:
            if (frame.f_64 == offset3)
              goto label_24;

            break;
          }
        }
        else
          if (state2 != 0xffffffff)
          goto label_28;
        if (frame.f_64 == offset3)
          goto label_24;
        handle = R8U_P(-1);
        if ((entry5 != 0) && ((handle = R8U_P((s8) offset2), offset2 == 0xffffffff)))
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
          {
            offset2 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
          }
          else
          {
            offset2 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
          }
          if (offset2 == 0xffffffff)
          {
            entry5 = 0;
            offset2 = 0xffffffff;
            handle = R8U_P(-1);
          }
          else
          {
            handle = R8U_P((s8) offset2);
          }
        }
        if (R8U_A(handle) != (*((s8 *) R8U_P(R8U_P(offset + offset3)))))
          break;
        if (entry5 != 0)
        {
          if (((u32) R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8))) < ((u32) entry5->f_c))
          {
            GT_STORE_P(entry5->f_8_ptr1 , R8U_P(R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) + 1));
            offset2 = 0xffffffff;
          }
          else
          {
            GT_LOAD_FN(GenVfn_0045dc54_2, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_28)(entry5);
            offset2 = 0xffffffff;
          }
        }
        offset3 = offset3 + 1;
        if (entry5 != 0)
          goto label_27;
        label_26:
        state = 0xffffffff;

      }
      while (1);
    }
    label_23:
    *GT_LOAD_P(u32, frame.f_44) = (*GT_LOAD_P(u32, frame.f_44)) | 4;

  }

  offset3 = 0xffffffff;
  if (entry5 != 0)
  {
    offset3 = offset2;
    if (offset2 == 0xffffffff)
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry5->f_c_ptr)))
      {
        offset3 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry5->f_8)));
      }
      else
      {
        offset3 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr5, entry5->f_0)->f_24)(entry5);
      }
      offset2 = offset3;
      if (offset3 == 0xffffffff)
      {
        entry5 = 0;
        offset2 = 0xffffffff;
      }
    }
  }
  if (entry4 == 0)
  {
    state4 = 0xffffffff;
  }
  else
    if (state4 == 0xffffffff)
  {
    if (R8U_A((void *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry4->f_c)))
    {
      state4 = (u32) (*((u8 *) GT_LOAD_P(GenObj_rest37_GenObjNest_0045dc54_3, entry4->f_8)));
    }
    else
    {
      state4 = GT_LOAD_FN(GenVfn_0045dc54_1, GT_LOAD_P(GenVt_0045dc54_ptr4, entry4->f_0)->f_24)(entry4);
    }
    if (state4 == 0xffffffff)
    {
      state4 = 0xffffffff;
    }
  }
  if (offset3 == 0xffffffff)
  {
    if (state4 != 0xffffffff)
      goto label_29;
  }
  else
    if (state4 == 0xffffffff)
    goto label_29;
  *GT_LOAD_P(u32, frame.f_44) = (*GT_LOAD_P(u32, frame.f_44)) | 2;
  label_29:
  GT_STORE_P(frame.f_94 , entry5);

  frame.f_90 = offset2;
  gen_callee_317d6e_004717d8(&frame.f_9c);
  gen_callee_317d6e_004717d8(&frame.f_a0);
  return (((u64) frame.f_90) << 32) | ((u32) R8U_A(GT_LOAD_P(GenObj_rest37_0045dc54_ptr5, frame.f_94)));
}
