/* GT PSP EBOOT 0x00431f34 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_mdeclvalue_00431f34(s32 value, s32 value2, s32 value3, GenObj_t31_arg3_b9565f *object4)
{
  GenObj_t31_00431f34_tmp *entry;
  u32 *handle;
  GenObj_t31_00431f34_tmp2 *entry2;
  GenObj_t31_00431f34_ptr2 *entry3;
  void *handle2;
  GenObj_t31_00431f34_ptr3 *entry4;
  void *handle3;
  s32 state;
  if (value3 < value2)
  {
    while (1)
    {
      state = (value2 + (-1)) / 2;
      entry4 = (GenObj_t31_00431f34_ptr3 *) R8U_P(R8U_P((state * 0xc) + value));
      entry2 = GT_LOAD_P(GenObj_t31_00431f34_tmp2, entry4->f_4);
      if (entry2 == 0)
      {
        gen_callee_00257b7c(gen_str_004af9cc);
        entry = GT_LOAD_P(GenObj_t31_00431f34_tmp, object4->f_4);
      }
      else
      {
        entry = GT_LOAD_P(GenObj_t31_00431f34_tmp, object4->f_4);
      }
      entry2 = GT_LOAD_P(GenObj_t31_00431f34_tmp2, entry2->f_14);
      if (entry == 0)
      {
        gen_callee_00257b7c(gen_str_004af9cc);
      }
      if (R8U_A(entry2) < entry->f_14)
      {
        handle3 = GT_LOAD_P(void, entry4->f_0);
      }
      else
      {
        entry2 = GT_LOAD_P(GenObj_t31_00431f34_tmp2, entry4->f_4);
        if (entry2 == 0)
        {
          gen_callee_00257b7c(gen_str_004af9cc);
          entry = GT_LOAD_P(GenObj_t31_00431f34_tmp, object4->f_4);
        }
        else
        {
          entry = GT_LOAD_P(GenObj_t31_00431f34_tmp, object4->f_4);
        }
        entry2 = GT_LOAD_P(GenObj_t31_00431f34_tmp2, entry2->f_14);
        if (entry == 0)
        {
          gen_callee_00257b7c(gen_str_004af9cc);
        }
        if (entry->f_14 < R8U_A(entry2))
          goto label_1;
        handle3 = GT_LOAD_P(void, entry4->f_0);
        handle2 = GT_LOAD_P(void, object4->f_0);
        entry2 = gen_callee_00331fd8(handle3, handle2);
        if ((-1) < ((s32) R8U_A(entry2)))
        {
          entry4 = (GenObj_t31_00431f34_ptr3 *) R8U_P(R8U_P((value2 * 0xc) + value));
          handle = (void *) (&entry4->f_4);
          goto label_2;
        }
      }
      entry3 = (GenObj_t31_00431f34_ptr2 *) R8U_P(R8U_P((value2 * 0xc) + value));
      handle = (void *) (&entry4->f_4);
      GT_STORE_P(entry3->f_0 , handle3);
      if ((R8U_A((void *) entry3) + 4) != R8U_A(handle))
      {
        gen_callee2_00257ad8(R8U_P(R8U_A((void *) entry3) + 4), GT_LOAD_P(GenObj_t31_00431f34_tmp2, entry4->f_4));
      }
      entry3->f_8 = entry4->f_8;
      if (state <= value3)
        break;
      value2 = state;
    }

    handle2 = GT_LOAD_P(void, object4->f_0);
  }
  else
  {
    label_1:
    handle2 = GT_LOAD_P(void, object4->f_0);

    entry4 = (GenObj_t31_00431f34_ptr3 *) R8U_P(R8U_P((value2 * 0xc) + value));
    handle = (void *) (&entry4->f_4);
  }
  label_2:
  GT_STORE_P(entry4->f_0 , handle2);

  if (R8U_A(handle) != R8U_A(&object4->f_4))
  {
    gen_callee2_00257ad8(R8U_A(handle), GT_LOAD_P(GenObj_t31_00431f34_tmp, object4->f_4));
  }
  entry4->f_8 = object4->f_8;
  return;
}
