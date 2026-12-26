/* GT PSP EBOOT 0x0042754c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_e51a7f *r8u_t31_0042754c(GenObj_t31_arg0_e51a7f *object, GenObj_t31_arg1_6adf1d *object2)
{
  GenFrame_0042754c frame;
  s32 word;
  GenObj_t31_0042754c_tmp2 *entry;
  void *handle;
  GenObj_t31_0042754c_tmp4 *entry2;
  void *handle2;
  void *handle3;
  u32 offset;
  if (R8U_A(object2) != R8U_A(object))
  {
    entry = GT_LOAD_P(GenObj_t31_0042754c_tmp2, object->f_0);
    handle2 = GT_LOAD_P(void, object2->f_4);
    entry2 = GT_LOAD_P(GenObj_t31_0042754c_tmp4, object2->f_0);
    word = ((s32) (((void *) handle2) - ((void *) entry2))) >> 2;
    offset = word * (-0x55555555);
    if (((u32) (((s32) ((u32) (((s32) (((void *) GT_LOAD_P(u8, object->f_8)) - ((void *) entry))) >> 2) * 0xaaaaaaabu)))) < offset)
    {
      entry = gen_callee2_00257c20(word * 4, 4);
      gen_callee_00426ed8(R8U_A(entry2), handle2, entry);
      gen_callee_00426e8c(GT_LOAD_P(GenObj_t31_0042754c_tmp2, object->f_0), GT_LOAD_P(GenObj_t31_0042754c_tmp2, object->f_4));
      entry2 = (void *) GT_LOAD_P(GenObj_t31_0042754c_tmp2, object->f_0);
      if (entry2 != 0)
      {
        gen_callee_00257c54(entry2, (((s32) (((void *) GT_LOAD_P(u8, object->f_8)) - ((void *) entry2))) >> 2) << 2, 4);
      }
      GT_STORE_P(object->f_8 , R8U_P(R8U_A((void *) entry) + (word * 4)));
      GT_STORE_P(object->f_0 , entry);
    }
    else
    {
      handle = GT_LOAD_P(GenObj_t31_0042754c_tmp2, object->f_4);
      handle3 = R8U_P(((u32) (((s32) (R8U_A(handle) - R8U_A((void *) entry))) >> 2) * 0xaaaaaaabu));
      if (R8U_A(handle3) < offset)
      {
        if (0 < ((s32) R8U_A(handle3)))
        {
          offset = 0;
          do
          {
            gen_callee_0026623c(entry, entry2);
            handle2 = R8U_P(R8U_A((void *) entry) + 8);
            entry->f_4 = entry2->f_4;
            offset = offset + 1;
            entry = R8U_P(R8U_A((void *) entry) + 0xc);
            if (R8U_A(handle2) != R8U_A(&entry2->f_8))
            {
              gen_callee3_00257ad8(handle2, entry2->f_8);
            }
            entry2 = R8U_P(R8U_A((void *) entry2) + 0xc);
          }
          while (offset != R8U_A(handle3));
          entry2 = GT_LOAD_P(GenObj_t31_0042754c_tmp4, object2->f_0);
          handle2 = GT_LOAD_P(void, object2->f_4);
          entry = GT_LOAD_P(GenObj_t31_0042754c_tmp2, object->f_0);
          handle = GT_LOAD_P(GenObj_t31_0042754c_tmp2, object->f_4);
        }
        gen_callee_00426ed8(R8U_P(R8U_A((void *) entry2) + ((R8U_A(handle) - R8U_A((void *) entry)) & 0xfffffffcU)), handle2, handle);
      }
      else
      {
        if (0 < ((s32) offset))
        {
          handle3 = 0;
          do
          {
            gen_callee_0026623c(entry, entry2);
            handle2 = R8U_P(R8U_A((void *) entry) + 8);
            entry->f_4 = entry2->f_4;
            handle3 = R8U_P(R8U_A(handle3) + 1);
            entry = R8U_P(R8U_A((void *) entry) + 0xc);
            if (R8U_A(handle2) != (R8U_A((void *) entry2) + 8))
            {
              gen_callee3_00257ad8(handle2, entry2->f_8);
            }
            entry2 = R8U_P(R8U_A((void *) entry2) + 0xc);
          }
          while (offset != R8U_A(handle3));
          handle = GT_LOAD_P(GenObj_t31_0042754c_tmp2, object->f_4);
        }
        gen_callee_00427500(entry, handle, &frame.f_2e);
      }
    }
    GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0042754c_tmp2, object->f_0)) + (word * 4)));
  }
  return object;
}
