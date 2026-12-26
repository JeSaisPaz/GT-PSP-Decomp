/* GT PSP EBOOT 0x00432114 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_mdeclvalue_00432114(s32 value, s32 value2, s32 value3, u32 *object4)
{
  GenFrame_00432114 frame;
  s32 offset;
  GenObj_t31_00432114_tmp2 *entry;
  void *handle;
  GenObj_t31_00432114_ptr *entry2;
  GenObj_t31_00432114_tmp4 *entry3;
  void *handle2;
  s32 result;
  GenObj_t31_00432114_ptr2 *entry4;
  offset = (value2 * 2) + 2;
  frame.f_40 = value2;
  GT_STORE_P(frame.f_3c , object4);
  if (offset < value3)
  {
    result = value2;
    do
    {
      entry4 = (GenObj_t31_00432114_ptr2 *) R8U_P(R8U_P((offset * 0xc) + value));
      value2 = offset + (-1);
      entry3 = GT_LOAD_P(GenObj_t31_00432114_tmp4, entry4->f_4);
      entry2 = (GenObj_t31_00432114_ptr *) R8U_P(R8U_P((value2 * 0xc) + value));
      if (entry3 == 0)
      {
        gen_callee_00257b7c(gen_str_004af9cc);
      }
      entry = GT_LOAD_P(GenObj_t31_00432114_tmp2, entry2->f_4);
      entry3 = GT_LOAD_P(GenObj_t31_00432114_tmp4, entry3->f_14);
      if (entry == 0)
      {
        gen_callee_00257b7c(gen_str_004af9cc);
      }
      if (R8U_A(entry3) < entry->f_14)
      {
        entry4 = (void *) entry2;
        handle = GT_LOAD_P(void, entry2->f_0);
      }
      else
      {
        entry3 = GT_LOAD_P(GenObj_t31_00432114_tmp4, entry4->f_4);
        if (entry3 == 0)
        {
          gen_callee_00257b7c(gen_str_004af9cc);
          entry = GT_LOAD_P(GenObj_t31_00432114_tmp2, entry2->f_4);
        }
        else
        {
          entry = GT_LOAD_P(GenObj_t31_00432114_tmp2, entry2->f_4);
        }
        entry3 = GT_LOAD_P(GenObj_t31_00432114_tmp4, entry3->f_14);
        if (entry == 0)
        {
          gen_callee_00257b7c(gen_str_004af9cc);
        }
        if (entry->f_14 < R8U_A(entry3))
        {
          handle = GT_LOAD_P(void, entry4->f_0);
          value2 = offset;
        }
        else
        {
          handle = GT_LOAD_P(void, entry4->f_0);
          handle2 = GT_LOAD_P(void, entry2->f_0);
          entry3 = gen_callee_00331fd8(handle, handle2);
          if (((s32) R8U_A(entry3)) < 0)
          {
            entry4 = (void *) entry2;
            handle = handle2;
          }
          else
          {
            value2 = offset;
          }
        }
      }
      entry2 = (GenObj_t31_00432114_ptr *) R8U_P(R8U_P((result * 0xc) + value));
      GT_STORE_P(entry2->f_0 , handle);
      if (R8U_A(&entry2->f_4) != R8U_A(&entry4->f_4))
      {
        gen_callee2_00257ad8(&entry2->f_4, GT_LOAD_P(GenObj_t31_00432114_tmp4, entry4->f_4));
      }
      offset = (value2 * 2) + 2;
      entry2->f_8 = entry4->f_8;
      result = value2;
    }
    while (offset < value3);
  }
  result = value2;
  if (value3 == offset)
  {
    result = offset + (-1);
    entry2 = (GenObj_t31_00432114_ptr *) R8U_P(R8U_P((result * 0xc) + value));
    entry4 = (GenObj_t31_00432114_ptr2 *) R8U_P(R8U_P((value2 * 0xc) + value));
    GT_STORE_P(entry4->f_0 , GT_LOAD_P(void, entry2->f_0));
    if (R8U_A(&entry4->f_4) != R8U_A(&entry2->f_4))
    {
      gen_callee2_00257ad8(&entry4->f_4, GT_LOAD_P(GenObj_t31_00432114_tmp2, entry2->f_4));
    }
    entry4->f_8 = entry2->f_8;
  }
  frame.f_50 = *((u32 *) GT_LOAD_P(void, frame.f_3c));
  gen_callee2_002aa214(frame.f_4c, R8U_P(R8U_A((void *) GT_LOAD_P(void, frame.f_3c)) + 4));
  frame.f_48 = *((u8 *) R8U_P(R8U_A((void *) GT_LOAD_P(void, frame.f_3c)) + 8));
  gen_callee_00431f34(value, result, frame.f_40, &frame.f_50, frame.f_4c);
  gen_callee_002579ec(frame.f_4c);
  return;
}
