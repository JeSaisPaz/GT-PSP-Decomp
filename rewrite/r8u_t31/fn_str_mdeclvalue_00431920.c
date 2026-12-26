/* GT PSP EBOOT 0x00431920 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_mdeclvalue_00431920(GenObj_t31_arg0_dde374 *object, GenObj_t31_arg1_fcef0f *object2)
{
  u8 word;
  GenObj_t31_00431920_tmp *entry;
  void *handle;
  GenObj_t31_00431920_tmp3 *entry2;
  void *handle2;
  GenObj_t31_00431920_ptr *entry3;
  do
  {
    entry3 = R8U_P(R8U_A((void *) object) + (-12));
    entry2 = GT_LOAD_P(GenObj_t31_00431920_tmp3, object2->f_4);
    if (entry2 == 0)
    {
      gen_callee_00257b7c(gen_str_004af9cc);
      entry = R8U_P(((u32 *) object)[-2]);
    }
    else
    {
      entry = R8U_P(((u32 *) object)[-2]);
    }
    entry2 = GT_LOAD_P(GenObj_t31_00431920_tmp3, entry2->f_14);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004af9cc);
    }
    if (R8U_A(entry2) < entry->f_14)
    {
      handle = GT_LOAD_P(void, entry3->f_0);
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_t31_00431920_tmp3, object2->f_4);
      if (entry2 == 0)
      {
        gen_callee_00257b7c(gen_str_004af9cc);
        entry = R8U_P(((u32 *) object)[-2]);
      }
      else
      {
        entry = R8U_P(((u32 *) object)[-2]);
      }
      entry2 = GT_LOAD_P(GenObj_t31_00431920_tmp3, entry2->f_14);
      if (entry == 0)
      {
        gen_callee_00257b7c(gen_str_004af9cc);
      }
      handle2 = GT_LOAD_P(void, object2->f_0);
      if (entry->f_14 < R8U_A(entry2))
      {
        label_1:
        GT_STORE_P(object->f_0 , handle2);

        if ((R8U_A((void *) object) + 4) == R8U_A(&object2->f_4))
        {
          word = object2->f_8;
        }
        else
        {
          gen_callee2_00257ad8(R8U_P(R8U_A((void *) object) + 4), GT_LOAD_P(GenObj_t31_00431920_tmp3, object2->f_4));
          word = object2->f_8;
        }
        object->f_8 = word;
        return;
      }
      handle = GT_LOAD_P(void, entry3->f_0);
      entry2 = gen_callee_00331fd8(handle2, handle);
      if ((-1) < ((s32) R8U_A(entry2)))
        goto label_1;
    }
    GT_STORE_P(object->f_0 , handle);
    if ((R8U_A((void *) object) + 4) == (R8U_A((void *) object) + (-8)))
    {
      word = *((u8 *) R8U_P(R8U_P(R8U_A((void *) object) + (-4))));
    }
    else
    {
      gen_callee4_00257ad8(R8U_P(R8U_A((void *) object) + 4), ((u32 *) object)[-2]);
      word = *((u8 *) R8U_P(R8U_P(R8U_A((void *) object) + (-4))));
    }
    object->f_8 = word;
    object = (void *) entry3;
  }
  while (1);
}
