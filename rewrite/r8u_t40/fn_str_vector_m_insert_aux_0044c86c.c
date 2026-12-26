/* GT PSP EBOOT 0x0044c86c - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_vector_m_insert_aux_0044c86c(GenObj_rest19_arg0_93bc00 *object, GenObj_rest19_arg1_bf9e5f *object2, GenObj_rest19_arg2_a23665 *object3)
{
  GenFrame_0044c86c frame;
  u8 word;
  void *handle;
  u8 *handle2;
  GenObj_rest19_0044c86c_ptr3 *entry;
  u8 *handle3;
  GenObj_rest19_0044c86c_ptr3 *entry2;
  u8 *handle4;
  u32 state;
  u32 word2;
  void *handle5;
  void *handle6;
  s32 offset;
  u32 state2;
  GenObj_rest19_0044c86c_ptr5 *entry3;
  GenObj_rest19_arg1_bf9e5f *entry4;
  s32 *cursor;
  s32 *handle7;
  void *handle8;
  entry4 = GT_LOAD_P(GenObj_rest19_arg1_bf9e5f, object->f_4);
  if (R8U_A(entry4) != R8U_A((void *) GT_LOAD_P(void, object->f_8)))
  {
    handle2 = 0;
    if (entry4 != 0)
    {
      entry4->f_4 = 0;
      GT_STORE_P(entry4->f_0 , 0);
      entry4->f_4 = entry4[-1].f_4;
      if (0 < entry4[-1].f_4)
      {
        handle2 = gen_callee_dcfdb9_0036061c(gt_ptr_from_u32((u32) entry4[-1].f_4));
        GT_STORE_P(entry4->f_0_ptr2 , (void *) handle2);
        if (0 < entry4->f_4)
        {
          handle6 = 0;
          handle2 = R8U_P(GT_LOAD_P(GenObj_rest19_0044c86c_ptr3, entry4[-1].f_0));
          while (1)
          {
            entry = (GenObj_rest19_0044c86c_ptr3 *) R8U_P(R8U_P(R8U_A(handle2) + R8U_A(handle6)));
            entry2 = (GenObj_rest19_0044c86c_ptr3 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest19_0044c86c_ptr3, entry4->f_0)) + R8U_A(handle6)));
            handle6 = R8U_P(R8U_A(handle6) + 1);
            GT_STORE_P(entry2->f_0_ptr1 , (void *) GT_LOAD_P(void, entry->f_0));
            if (R8U_A(GT_LOAD_P(void, entry4->f_4_ptr1)) <= R8U_A(handle6))
              break;
            handle2 = R8U_P(GT_LOAD_P(GenObj_rest19_0044c86c_ptr3, entry4[-1].f_0));
          }

        }
      }
      entry4->f_c = entry4[-1].f_c;
      entry4->f_8 = (s8) entry4[-1].f_8;
      entry4->f_9 = *(u8 *) R8U_P(R8U_A(entry4) - 7);
      handle2 = (void *) GT_LOAD_P(GenObj_rest19_arg1_bf9e5f, object->f_4);
    }
    handle2 = R8U_P(R8U_A(handle2) + 0x10);
    GT_STORE_P(object->f_4_ptr2 , (void *) handle2);
    frame.f_38 = object3->f_4;
    frame.f_3c = 0;
    if (0 < frame.f_38)
    {
      frame.f_3c = gen_callee_574161_0036061c(gt_ptr_from_u32((u32) frame.f_38));
      if (frame.f_38 < 1)
      {
        handle2 = (void *) GT_LOAD_P(GenObj_rest19_arg1_bf9e5f, object->f_4);
      }
      else
      {
        handle6 = 0;
        handle2 = (void *) GT_LOAD_P(void, object3->f_0);
        while (1)
        {
          entry = (GenObj_rest19_0044c86c_ptr3 *) R8U_P(R8U_P(R8U_A(handle6) + R8U_A(handle2)));
          entry2 = (GenObj_rest19_0044c86c_ptr3 *) R8U_P(R8U_P(R8U_A(handle6) + frame.f_3c));
          handle6 = R8U_P(R8U_A(handle6) + 1);
          GT_STORE_P(entry2->f_0_ptr1 , (void *) GT_LOAD_P(void, entry->f_0));
          if (frame.f_38 <= R8U_A(handle6))
            break;
          handle2 = (void *) GT_LOAD_P(void, object3->f_0);
        }

        handle2 = (void *) GT_LOAD_P(GenObj_rest19_arg1_bf9e5f, object->f_4);
      }
    }
    frame.f_34 = (u8) object3->f_8;
    frame.f_30 = object3->f_c;
    frame.f_33 = object3->f_9;
    handle6 = R8U_P(((R8U_A(handle2) + (-0x20)) - ((s32) R8U_A(object2))) >> 4);
    if (0 < R8U_A(handle6))
    {
      entry2 = (GenObj_rest19_0044c86c_ptr3 *) R8U_P(R8U_P(R8U_A(handle2) + (-0x18)));
      entry = (GenObj_rest19_0044c86c_ptr3 *) R8U_P(R8U_P(R8U_A(handle2) + (-0x28)));
      handle8 = 0;
      entry4 = (GenObj_rest19_arg1_bf9e5f *) R8U_P(R8U_P(R8U_A(handle2) + (-0x10)));
      cursor = (void *) R8U_P(R8U_P(R8U_A(handle2) + (-0x20)));
      do
      {
        entry3 = R8U_P(R8U_A((void *) entry4) + (-16));
        handle7 = R8U_P(R8U_A((void *) cursor) + (-16));
        if (R8U_A(entry3) == R8U_A(handle7))
        {
          handle = (void *) GT_LOAD_P(void, entry->f_0);
        }
        else
        {
          if (entry3->f_0 == 0)
          {
            handle2 = R8U_P(cursor[-3]);
          }
          else
          {
            gen_callee_f5e29f_0035dfc0(R8U_A(GT_LOAD_P(GenObj_rest19_0044c86c_ptr3, object2->f_0)));
            handle2 = R8U_P(cursor[-3]);
          }
          entry3->f_0 = 0;
          entry4[-1].f_4 = R8U_A(handle2);
          if (0 < R8U_A(handle2))
          {
            handle2 = gen_callee_dcfdb9_0036061c(handle2);
            GT_STORE_P(entry3->f_0_ptr1 , handle2);
            if (0 < entry4[-1].f_4)
            {
              offset = 0;
              handle2 = R8U_P(*handle7);
              while (1)
              {
                handle3 = (u8 *) R8U_P(R8U_P(R8U_A(handle2) + offset));
                handle4 = (u8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry3->f_0_ptr2)) + offset));
                offset = offset + 1;
                *handle4 = *handle3;
                if (entry4[-1].f_4 <= offset)
                  break;
                handle2 = R8U_P(*handle7);
              }

            }
          }
          handle = (void *) GT_LOAD_P(void, entry->f_0);
        }
        word = entry->f_1;
        handle5 = (void *) GT_LOAD_P(void, entry->f_4);
        handle8 = R8U_P(R8U_A(handle8) + 1);
        GT_STORE_P(entry2->f_0_ptr1 , handle);
        entry = R8U_P(R8U_A((void *) entry) + (-16));
        entry2->f_1 = word;
        GT_STORE_P(entry2->f_4_ptr1 , handle5);
        entry2 = R8U_P(R8U_A((void *) entry2) + (-16));
        entry4 = (void *) entry3;
        cursor = handle7;
      }
      while (R8U_A(handle6) != R8U_A(handle8));
    }
    if (R8U_A(object2) != R8U_A(&frame.f_3c))
    {
      if (GT_LOAD_P(GenObj_rest19_0044c86c_ptr3, object2->f_0) != 0)
      {
        gen_callee_f5e29f_0035dfc0(R8U_A(GT_LOAD_P(GenObj_rest19_0044c86c_ptr3, object2->f_0)));
      }
      GT_STORE_P(object2->f_0 , 0);
      object2->f_4 = frame.f_38;
      if (0 < frame.f_38)
      {
        handle2 = gen_callee_dcfdb9_0036061c(gt_ptr_from_u32((u32) frame.f_38));
        GT_STORE_P(object2->f_0_ptr2 , (void *) handle2);
        if (0 < object2->f_4)
        {
          handle2 = 0;
          do
          {
            entry = (GenObj_rest19_0044c86c_ptr3 *) R8U_P(R8U_P(frame.f_3c + R8U_A(handle2)));
            entry2 = (GenObj_rest19_0044c86c_ptr3 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest19_0044c86c_ptr3, object2->f_0)) + R8U_A(handle2)));
            handle2 = R8U_P(R8U_A(handle2) + 1);
            GT_STORE_P(entry2->f_0_ptr1 , (void *) GT_LOAD_P(void, entry->f_0));
          }
          while (R8U_A(handle2) < R8U_A(GT_LOAD_P(void, object2->f_4_ptr1)));
        }
      }
    }
    object2->f_8_u8 = frame.f_34;
    object2->f_c = frame.f_30;
    object2->f_9 = frame.f_33;
    if (frame.f_3c == 0)
    {
      return;
    }
    gen_callee_f5e29f_0035dfc0(R8U_A(GT_LOAD_P(GenObj_rest19_0044c86c_ptr3, object2->f_0)));
    return;
  }
  state = (((s32) R8U_A(entry4)) - object->f_0) >> 4;
  if (state == 0xfffffff)
  {
    gen_callee_43cf43_00356ddc(gen_str_004b1550);
    state = 0xfffffff;
  }
  state2 = 1;
  if (state == 0)
  {
    label_1:
    handle2 = R8U_P(state2 << 4);

  }
  else
  {
    state2 = state << 1;
    handle2 = R8U_P(-0x10);
    if (state <= state2)
    {
      handle6 = 0;
      handle2 = 0;
      if (state2 == 0)
        goto label_2;
      goto label_1;
    }
  }
  handle6 = gen_callee_072ad9_00331da0(handle2);
  label_2:
  entry4 = gen_callee_902123_0044c794((void *) ((__INTPTR_TYPE__) object->f_0), (void *) object2, handle6);

  if (entry4 != 0)
  {
    entry4->f_4 = 0;
    handle8 = (void *) GT_LOAD_P(void, object3->f_4_ptr);
    GT_STORE_P(entry4->f_0 , 0);
    GT_STORE_P(entry4->f_4_ptr2 , handle8);
    if (0 < R8U_A(handle8))
    {
      handle8 = gen_callee_dcfdb9_0036061c(handle8);
      GT_STORE_P(entry4->f_0_ptr2 , handle8);
      if (0 < entry4->f_4)
      {
        offset = 0;
        handle8 = (void *) GT_LOAD_P(void, object3->f_0);
        while (1)
        {
          entry = (GenObj_rest19_0044c86c_ptr3 *) R8U_P(R8U_P(offset + R8U_A(handle8)));
          entry2 = (GenObj_rest19_0044c86c_ptr3 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest19_0044c86c_ptr3, entry4->f_0)) + offset));
          offset = offset + 1;
          GT_STORE_P(entry2->f_0_ptr1 , (void *) GT_LOAD_P(void, entry->f_0));
          if (entry4->f_4 <= offset)
            break;
          handle8 = (void *) GT_LOAD_P(void, object3->f_0);
        }

      }
    }
    handle8 = (void *) (__INTPTR_TYPE__) *(u8 *) (void *) (((u8 *) object3) + 0x8);
    handle = (void *) ((void *) (__INTPTR_TYPE__) *(u8 *) (void *) (((u8 *) object3) + 0x9));
    entry4->f_c = object3->f_c;
    entry4->f_8 = (s8) R8U_A(handle8);
    entry4->f_9 = (u8) R8U_A(handle);
  }
  handle8 = gen_callee_eb8cd5_fix04b4a9_0044c794(object2, GT_LOAD_P(GenObj_rest19_arg1_bf9e5f, object->f_4), R8U_P(R8U_A((void *) entry4) + 0x10), frame.f_3f);
  gen_callee_d27faf_0044c744(GT_LOAD_P(void, object->f_0_ptr1), GT_LOAD_P(GenObj_rest19_arg1_bf9e5f, object->f_4), &frame.f_40);
  if (object->f_0 != 0)
  {
    gen_callee_9c76c8_00331254(*((u32 *) (((u8 *) object) + 0x0)));
  }
  GT_STORE_P(object->f_8_ptr1 , R8U_P(R8U_A(handle6) + R8U_A(handle2)));
  GT_STORE_P(object->f_4_ptr2 , handle8);
  GT_STORE_P(object->f_0_ptr2 , handle6);
  return;
}
