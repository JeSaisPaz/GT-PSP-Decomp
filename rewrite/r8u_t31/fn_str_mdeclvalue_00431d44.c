/* GT PSP EBOOT 0x00431d44 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_61e37d *fn_str_mdeclvalue_00431d44(GenObj_t31_arg0_61e37d *object, GenObj_t31_arg1_346f7b *object2, GenObj_t31_arg2_6860f0 *object3)
{
  GenFrame_00431d44 frame;
  void *handle;
  GenObj_t31_00431d44_tmp2 *entry;
  u32 *handle2;
  GenObj_t31_00431d44_tmp3 *entry2;
  void *handle3;
  u32 *handle4;
  u32 *cursor;
  label_1:
  entry2 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, object->f_4);

  do
  {
    if (entry2 == 0)
    {
      gen_callee_00257b7c(gen_str_004af9cc);
      entry = (void *) GT_LOAD_P(GenObj_t31_00431d44_tmp3, object3->f_4);
    }
    else
    {
      entry = (void *) GT_LOAD_P(GenObj_t31_00431d44_tmp3, object3->f_4);
    }
    entry2 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, entry2->f_14);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004af9cc);
    }
    if (((s32) R8U_A(entry2)) < entry->f_14)
    {
      object = R8U_P(R8U_A((void *) object) + 0xc);
      goto label_1;
    }
    entry2 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, object->f_4);
    if (entry2 == 0)
    {
      gen_callee_00257b7c(gen_str_004af9cc);
      entry = (void *) GT_LOAD_P(GenObj_t31_00431d44_tmp3, object3->f_4);
    }
    else
    {
      entry = (void *) GT_LOAD_P(GenObj_t31_00431d44_tmp3, object3->f_4);
    }
    entry2 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, entry2->f_14);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004af9cc);
    }
    if (entry->f_14 < ((s32) R8U_A(entry2)))
    {
      entry2 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, object3->f_4);
    }
    else
    {
      entry2 = gen_callee2_00331fd8(GT_LOAD_P(GenObj_t31_00431d44_tmp3, object->f_0), GT_LOAD_P(GenObj_t31_00431d44_tmp3, object3->f_0));
      if (((s32) R8U_A(entry2)) < 0)
        break;
      entry2 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, object3->f_4);
    }
    while (1)
    {
      do
      {
        cursor = (void *) object2;
        object2 = R8U_P(R8U_A((void *) cursor) + (-12));
        if (entry2 == 0)
        {
          gen_callee_00257b7c(gen_str_004af9cc);
        }
        entry = R8U_P(cursor[-2]);
        handle3 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, entry2->f_14);
        if (entry == 0)
        {
          gen_callee_00257b7c(gen_str_004af9cc);
        }
        entry2 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, object3->f_4);
      }
      while (((s32) R8U_A(handle3)) < entry->f_14);
      if (entry2 == 0)
      {
        gen_callee_00257b7c(gen_str_004af9cc);
        entry = R8U_P(cursor[-2]);
      }
      else
      {
        entry = R8U_P(cursor[-2]);
      }
      entry2 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, entry2->f_14);
      if (entry == 0)
      {
        gen_callee_00257b7c(gen_str_004af9cc);
      }
      if ((entry->f_14 < ((s32) R8U_A(entry2))) || ((entry2 = gen_callee2_00331fd8(GT_LOAD_P(GenObj_t31_00431d44_tmp3, object3->f_0), GT_LOAD_P(GenObj_t31_00431d44_tmp3, object2->f_0)), (-1) < ((s32) R8U_A(entry2)))))
        break;
      entry2 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, object3->f_4);
    }

    if (R8U_A(object2) <= R8U_A(object))
    {
      return object;
    }
    handle = GT_LOAD_P(GenObj_t31_00431d44_tmp3, object->f_0);
    handle2 = (void *) (&object->f_4);
    gen_callee3_002aa214(&frame.f_2c, handle2);
    handle4 = R8U_P(R8U_A((void *) cursor) + (-8));
    frame.f_28 = object->f_8;
    GT_STORE_P(object->f_0 , GT_LOAD_P(GenObj_t31_00431d44_tmp3, object2->f_0));
    if (R8U_A(handle2) != R8U_A(handle4))
    {
      gen_callee_00257ad8(handle2, cursor[-2]);
    }
    object->f_8 = *((u8 *) R8U_P(R8U_P(R8U_A((void *) cursor) + (-4))));
    GT_STORE_P(object2->f_0 , handle);
    if (R8U_A(handle4) != R8U_A(&frame.f_2c))
    {
      gen_callee5_00257ad8(handle4, frame.f_2c);
    }
    *((u8 *) R8U_P(R8U_P(R8U_A((void *) cursor) + (-4)))) = frame.f_28;
    gen_callee_002579ec(&frame.f_2c);
    entry2 = GT_LOAD_P(GenObj_t31_00431d44_tmp3, object->f_10);
    object = R8U_P(R8U_A((void *) object) + 0xc);
  }
  while (1);
  object = R8U_P(R8U_A((void *) object) + 0xc);
  goto label_1;
}
