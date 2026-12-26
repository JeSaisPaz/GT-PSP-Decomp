/* GT PSP EBOOT 0x00431a60 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_mdeclvalue_00431a60(GenObj_t31_arg0_349c1c *object, u32 *object2)
{
  GenFrame_00431a60 frame;
  GenObj_t31_00431a60_ptr *entry;
  u32 word;
  GenObj_t31_00431a60_tmp2 *entry2;
  GenObj_t31_00431a60_ptr2 *entry3;
  GenObj_t31_00431a60_tmp3 *entry4;
  GenObj_t31_00431a60_ptr6 *entry5;
  GenObj_t31_00431a60_tmp4 *entry6;
  u32 *handle;
  u32 *handle2;
  GenObj_t31_00431a60_ptr6 *entry7;
  if (R8U_A(object) != R8U_A(object2))
  {
    entry7 = R8U_P(R8U_A((void *) object) + 0xc);
    GT_STORE_P(frame.f_3c , (void *) (&object->f_4));
    if (R8U_A(entry7) != R8U_A(object2))
    {
      frame.f_54 = entry7->f_0;
      GT_STORE_P(frame.f_40 , object2);
      do
      {
        gen_callee4_002aa214(&frame.f_50, R8U_P(R8U_A((void *) entry7) + 4));
        entry6 = R8U_P(frame.f_50);
        frame.f_4c = entry7->f_8;
        if (frame.f_50 == 0)
        {
          gen_callee_00257b7c(gen_str_004af9cc);
        }
        entry4 = (void *) GT_LOAD_P(GenObj_t31_00431a60_tmp4, object->f_4);
        entry6 = GT_LOAD_P(GenObj_t31_00431a60_tmp4, entry6->f_14);
        if (entry4 == 0)
        {
          gen_callee_00257b7c(gen_str_004af9cc);
        }
        entry2 = R8U_P(frame.f_50);
        if (R8U_A(entry6) < entry4->f_14)
        {
          label_1:
          entry6 = R8U_P(((s32) ((u32) ((((s32) R8U_A(entry7)) - ((s32) R8U_A(object))) >> 2) * 0xaaaaaaabu)));

          if (0 < R8U_A(entry6))
          {
            entry3 = R8U_P(R8U_A((void *) entry7) + (-12));
            entry4 = 0;
            entry5 = entry7;
            handle = (void *) entry3;
            handle2 = R8U_P(R8U_A((void *) entry7) + 0xc);
            do
            {
              entry4 = R8U_P(R8U_A((void *) entry4) + 1);
              entry5->f_0 = *handle;
              if ((R8U_A((void *) handle2) + (-8)) != (R8U_A((void *) entry3) + 4))
              {
                gen_callee3_00257ad8(R8U_P(R8U_A((void *) handle2) + (-8)), entry3->f_4);
              }
              entry = R8U_P(R8U_A((void *) handle) + 8);
              entry3 = R8U_P(R8U_A((void *) entry3) + (-12));
              handle = R8U_P(R8U_A((void *) handle) + (-12));
              entry5->f_8 = entry->f_0;
              entry5 = R8U_P(R8U_A((void *) entry5) + (-12));
              handle2 = R8U_P(R8U_A((void *) handle2) + (-12));
            }
            while (R8U_A(entry6) != R8U_A(entry4));
          }
          GT_STORE_P(object->f_0 , R8U_P(frame.f_54));
          if (R8U_A(GT_LOAD_P(GenObj_t31_00431a60_tmp4, frame.f_3c)) != R8U_A(&frame.f_50))
          {
            gen_callee5_00257ad8(GT_LOAD_P(GenObj_t31_00431a60_tmp4, frame.f_3c), frame.f_50);
          }
          object->f_8 = frame.f_4c;
        }
        else
        {
          if (frame.f_50 == 0)
          {
            gen_callee_00257b7c(gen_str_004af9cc);
            entry6 = GT_LOAD_P(GenObj_t31_00431a60_tmp4, object->f_4);
          }
          else
          {
            entry6 = GT_LOAD_P(GenObj_t31_00431a60_tmp4, object->f_4);
          }
          entry4 = GT_LOAD_P(GenObj_t31_00431a60_tmp3, entry2->f_14);
          if (entry6 == 0)
          {
            gen_callee_00257b7c(gen_str_004af9cc);
          }
          word = frame.f_54;
          if ((R8U_A(entry4) <= R8U_A(GT_LOAD_P(GenObj_t31_00431a60_tmp4, entry6->f_14))) && ((entry4 = gen_callee2_00331fd8(R8U_P(frame.f_54), GT_LOAD_P(GenObj_t31_00431a60_tmp3, object->f_0)), ((s32) R8U_A(entry4)) < 0)))
            goto label_1;
          frame.f_60 = word;
          gen_callee2_002aa214(frame.f_5c, &frame.f_50);
          frame.f_58 = frame.f_4c;
          gen_callee_00431920(entry7, &frame.f_60, entry6);
          gen_callee_002579ec(frame.f_5c);
        }
        entry7 = R8U_P(R8U_A((void *) entry7) + 12);
        gen_callee3_002579ec(&frame.f_50);
        if (R8U_A(entry7) == R8U_A(GT_LOAD_P(void, frame.f_40)))
        {
          return;
        }
        frame.f_54 = entry7->f_0;
      }
      while (1);
    }
  }
  return;
}
