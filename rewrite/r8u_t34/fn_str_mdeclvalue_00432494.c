/* GT PSP EBOOT 0x00432494 - leaf helper */
#include "r8u_t34.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mdeclvalue_00432494(GenObj_rest37_arg0_fe1ebf *object, u32 *object2, u32 *object3)
{
  GenFrame_00432494 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 offset;
  GenObj_rest37_00432494_ptr *entry = 0; /* original s0 is unwritten when both loops are skipped; 0 matches the allowed deterministic choice. */
  GenObj_rest37_00432494_tmp2 *entry2;
  GenObj_rest37_00432494_tmp3 *entry3;
  GenObj_rest37_00432494_ptr2 *entry4;
  offset = ((s32) ((u32) ((((s32) R8U_A(object2)) - ((s32) R8U_A(object))) >> 2) * 0xaaaaaaabu));
  if (1 < offset)
  {
    entry3 = R8U_P((offset + (-2)) / 2);
    entry = R8U_P(R8U_A((void *) object) + ((R8U_A(entry3) * 3) * 4));
    entry2 = 0;
    while (1)
    {
      frame.f_54 = entry->f_0;
      gen_callee_47dfbc_fixb8a3e4_002aa214(frame.f_50, R8U_P(R8U_A((void *) entry) + 4));
      frame.f_4c = entry->f_8;
      gen_callee_b7fd4f_00432114(object, (s32) (((void *) entry3) - ((void *) entry2)), offset, &frame.f_54, entry);
      gen_callee_3403e7_002579ec(frame.f_50);
      entry = R8U_P(R8U_A((void *) entry) + (-12));
      if (R8U_A(entry2) == R8U_A(entry3))
        break;
      entry2 = R8U_P(R8U_A((void *) entry2) + 1);
    }

  }
  if (R8U_A(object2) < R8U_A(object3))
  {
    entry4 = (void *) object2;
    do
    {
      entry2 = GT_LOAD_P(GenObj_rest37_00432494_tmp2, entry4->f_4);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004af9cc);
        entry3 = GT_LOAD_P(GenObj_rest37_00432494_tmp3, object->f_4);
      }
      else
      {
        entry3 = GT_LOAD_P(GenObj_rest37_00432494_tmp3, object->f_4);
      }
      entry2 = GT_LOAD_P(GenObj_rest37_00432494_tmp2, entry2->f_14);
      if (entry3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004af9cc);
      }
      if (R8U_A(entry2) < entry3->f_14)
      {
        GT_STORE_P(frame.f_48 , GT_LOAD_P(GenObj_rest37_00432494_tmp2, entry4->f_0));
        label_1:
        entry = (void *) (&entry4->f_4);

        gen_callee_47dfbc_002aa214(frame.f_44, entry);
        frame.f_40 = entry4->f_8;
        GT_STORE_P(entry4->f_0_ptr1 , GT_LOAD_P(GenObj_rest37_00432494_tmp2, object->f_0));
        if (R8U_A(entry) != R8U_A(&object->f_4))
        {
          gen_callee_1a9d02_00257ad8(entry, GT_LOAD_P(GenObj_rest37_00432494_tmp3, object->f_4));
        }
        entry4->f_8 = object->f_8;
        GT_STORE_P(frame.f_60 , GT_LOAD_P(GenObj_rest37_00432494_tmp2, frame.f_48));
        gen_callee_47dfbc_002aa214(frame.f_5c, frame.f_44);
        frame.f_58 = frame.f_40;
        gen_callee_b7fd4f_00432114(object, 0, offset, &frame.f_60, entry);
        gen_callee_3403e7_002579ec(frame.f_5c);
        gen_callee_3403e7_002579ec(frame.f_44);
      }
      else
      {
        entry2 = GT_LOAD_P(GenObj_rest37_00432494_tmp2, entry4->f_4);
        if (entry2 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004af9cc);
          entry = (void *) GT_LOAD_P(GenObj_rest37_00432494_tmp3, object->f_4);
        }
        else
        {
          entry = (void *) GT_LOAD_P(GenObj_rest37_00432494_tmp3, object->f_4);
        }
        entry2 = GT_LOAD_P(GenObj_rest37_00432494_tmp2, entry2->f_14);
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004af9cc);
        }
        if ((R8U_A(entry2) <= ((s32) entry->f_14)) && ((entry2 = gen_callee_01c78f_00331fd8(GT_LOAD_P(GenObj_rest37_00432494_tmp2, entry4->f_0), GT_LOAD_P(GenObj_rest37_00432494_tmp2, object->f_0)), R8U_A(entry2) < 0)))
        {
          GT_STORE_P(frame.f_48 , GT_LOAD_P(GenObj_rest37_00432494_tmp2, entry4->f_0));
          goto label_1;
        }
      }
      entry4 = R8U_P(R8U_A((void *) entry4) + 12);
    }
    while (R8U_A(entry4) < R8U_A(object3));
  }
  gen_callee_c0d237_00432358(object, object2, entry);
  return;
}
