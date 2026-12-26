/* GT PSP EBOOT 0x004326e8 - leaf helper */
#include "r8u_t34.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mdeclvalue_004326e8(GenObj_rest37_arg0_62b9b3 *object, u8 *value2, s32 value3)
{
  GenFrame_004326e8 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  void *handle = 0; /* original s0 is unwritten when value3 == 0 skips the do-loop; 0 matches the allowed deterministic choice. */
  GenObj_rest37_004326e8_tmp3 *entry;
  GenObj_rest37_004326e8_tmp3 *entry2;
  GenObj_rest37_004326e8_tmp4 *entry3;
  GenObj_rest37_004326e8_ptr *entry4;
  GenObj_rest37_004326e8_ptr4 *entry5;
  GenObj_rest37_004326e8_ptr3 *entry6;
  GenObj_rest37_004326e8_ptr4 *entry7;
  entry = R8U_P(((s32) ((u32) ((R8U_A(value2) - ((s32) R8U_A(object))) >> 2) * 0xaaaaaaabu)));
  if (0x10 < (s32) R8U_A(entry))
  {
    GT_STORE_P(frame.f_4c , object);
    frame.f_40 = value3;
    if (value3 != 0)
    {
      frame.f_50 = 0;
      GT_STORE_P(frame.f_3c , (void *) (&object->f_4));
      do
      {
        entry2 = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, object->f_4);
        value3 = value3 + (-1);
        entry4 = R8U_P(R8U_A((void *) object) + (((R8U_A(entry) / 2) * 3) * 4));
        entry5 = (void *) R8U_P(R8U_P(R8U_A(value2) + (-0xc)));
        if (entry2 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004af9cc);
        }
        entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry4->f_4);
        entry2 = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry2->f_14);
        entry7 = (void *) (&entry4->f_4);
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004af9cc);
        }
        entry6 = (void *) entry4;
        if (R8U_A(entry2) < R8U_A(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry->f_14)))
        {
          entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry7->f_0);
          label_1:
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
            entry3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(value2) + (-8)))));
          }
          else
          {
            entry3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(value2) + (-8)))));
          }

          GT_STORE_P(frame.f_44 , (void *) ((s32 *) R8U_P(R8U_P(R8U_A(value2) + (-8)))));
          entry2 = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry->f_14);
          if (entry3 == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          if (R8U_A(entry2) < entry3->f_14)
            goto label_2;
          entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry7->f_0);
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
            entry2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(value2) + (-8)))));
          }
          else
          {
            entry2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(value2) + (-8)))));
          }
          entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry->f_14);
          if (entry2 == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          if ((R8U_A(entry) <= R8U_A(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry2->f_14))) && ((entry = gen_callee_01c78f_00331fd8(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry4->f_0), GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry5->f_0)), ((s32) R8U_A(entry)) < 0)))
            goto label_2;
          entry = R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_004326e8_1, frame.f_3c)->f_0);
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          entry2 = R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_004326e8_1, frame.f_44)->f_0);
          entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry->f_14);
          if (entry2 == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          if (R8U_A(entry) < R8U_A(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry2->f_14)))
          {
            entry6 = (void *) entry5;
            goto label_2;
          }
          entry = R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_004326e8_1, frame.f_3c)->f_0);
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          entry2 = R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_004326e8_1, frame.f_44)->f_0);
          entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry->f_14);
          if (entry2 == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          if (R8U_A(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry2->f_14)) < R8U_A(entry))
          {
            GT_STORE_P(frame.f_60 , GT_LOAD_P(GenObj_rest37_004326e8_tmp3, object->f_0));
            entry6 = (void *) object;
          }
          else
          {
            entry = gen_callee_01c78f_00331fd8(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, object->f_0), GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry5->f_0));
            if (((s32) R8U_A(entry)) < 0)
            {
              entry6 = (void *) entry5;
              goto label_2;
            }
            GT_STORE_P(frame.f_60 , GT_LOAD_P(GenObj_rest37_004326e8_tmp3, object->f_0));
            entry6 = (void *) object;
          }
        }
        else
        {
          entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, object->f_4);
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
            entry2 = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry4->f_4);
          }
          else
          {
            entry2 = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry4->f_4);
          }
          entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry->f_14);
          if (entry2 == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          if ((R8U_A(entry) <= R8U_A(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry2->f_14))) && ((entry = gen_callee_01c78f_00331fd8(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, object->f_0), GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry4->f_0)), ((s32) R8U_A(entry)) < 0)))
          {
            entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry7->f_0);
            goto label_1;
          }
          entry = R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_004326e8_1, frame.f_3c)->f_0);
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
            entry2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(value2) + (-8)))));
          }
          else
          {
            entry2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(value2) + (-8)))));
          }
          GT_STORE_P(frame.f_48 , (void *) ((s32 *) R8U_P(R8U_P(R8U_A(value2) + (-8)))));
          entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry->f_14);
          if (entry2 == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          if (R8U_A(entry) < R8U_A(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry2->f_14)))
          {
            GT_STORE_P(frame.f_60 , GT_LOAD_P(GenObj_rest37_004326e8_tmp3, object->f_0));
            entry6 = (void *) object;
            goto label_3;
          }
          entry = R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_004326e8_1, frame.f_3c)->f_0);
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
            entry2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(value2) + (-8)))));
          }
          else
          {
            entry2 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A(value2) + (-8)))));
          }
          entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry->f_14);
          if (entry2 == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          if (R8U_A(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry2->f_14)) < R8U_A(entry))
          {
            entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry7->f_0);
          }
          else
          {
            entry = gen_callee_01c78f_00331fd8(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, object->f_0), GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry5->f_0));
            if (((s32) R8U_A(entry)) < 0)
            {
              GT_STORE_P(frame.f_60 , GT_LOAD_P(GenObj_rest37_004326e8_tmp3, object->f_0));
              entry6 = (void *) object;
              goto label_3;
            }
            entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry7->f_0);
          }
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          entry2 = R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_004326e8_1, frame.f_48)->f_0);
          entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry->f_14);
          if (entry2 == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          }
          entry6 = (void *) entry5;
          if (R8U_A(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry2->f_14)) <= R8U_A(entry))
          {
            entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry7->f_0);
            if (entry == 0)
            {
              gen_callee_c7890d_00257b7c(gen_str_004af9cc);
            }
            entry2 = R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_004326e8_1, frame.f_48)->f_0);
            entry = GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry->f_14);
            if (entry2 == 0)
            {
              gen_callee_c7890d_00257b7c(gen_str_004af9cc);
            }
            entry6 = (void *) entry4;
            if (R8U_A(entry) <= R8U_A(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry2->f_14)))
            {
              entry = gen_callee_01c78f_00331fd8(GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry4->f_0), GT_LOAD_P(GenObj_rest37_004326e8_tmp3, entry5->f_0));
              if (((s32) R8U_A(entry)) < 0)
              {
                entry6 = (void *) entry5;
              }
            }
          }
          label_2:
          GT_STORE_P(frame.f_60 , R8U_P(entry6->f_0));

        }
        label_3:
        gen_callee_e04986_fix51408e_002aa214(frame.f_5c, R8U_P(R8U_A((void *) entry6) + 4));

        frame.f_58 = entry6->f_8;
        handle = gen_callee_4bac5c_00431d44(object, value2, &frame.f_60, entry2);
        gen_callee_3403e7_002579ec(frame.f_5c);
        fn_str_mdeclvalue_004326e8(handle, value2, value3);
        entry = R8U_P(((s32) ((u32) ((R8U_A(handle) - ((s32) R8U_A(GT_LOAD_P(GenObj_rest37_arg0_62b9b3, frame.f_4c)))) >> 2) * 0xaaaaaaabu)));
        if (R8U_A(entry) < 0x11)
        {
          return;
        }
        frame.f_50 = frame.f_50 + 1;
        value2 = handle;
      }
      while (frame.f_40 != frame.f_50);
    }
    gen_callee_8eb435_00432494(object, value2, value2, handle);
  }
  return;
}
