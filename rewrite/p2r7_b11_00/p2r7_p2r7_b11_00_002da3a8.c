/* GT PSP EBOOT 0x002da3a8 - leaf helper */
#include "p2r7_b11_00.h"
extern u8 gen_code_002d4af0[];
s32 p2r7_p2r7_b11_00_002da3a8(Arg0Object_f9bf01 *object, void *value2, s32 value3)
{
  LocalView_p2r7_b11_00_002da3a8_tmp *object_ptr;
  s32 state;
  s32 offset;
  void *aux_ptr;
  offset = 0;
  object_ptr = FUN_002d4bd0(value2);
  aux_ptr = (void *) gen_code_002d4af0;
  if (object_ptr == 0)
  {
    aux_ptr = (void *) gen_func_002d4a84;
  }
  object_ptr = 0;
  if ((-1) < (*((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053c67c)) + 8))))
  {
    object_ptr = (LocalView_p2r7_b11_00_002da3a8_tmp *) GT_LOAD_P(void, gen_ptr_0053c67c);
  }
  if (object_ptr != 0)
  {
    do
    {
      if ((object_ptr->u8_8b & 2) == 0)
      {
        if (value3 != 0)
        {
          state = object_ptr->s32_94;
          label_1:
          if (state != 0)
          {
            state = ((FnPtr_002da3a8_ptr_0) aux_ptr)(value2, state);
            if (state == 0)
            {
              object_ptr = GT_LOAD_P(LocalView_p2r7_b11_00_002da3a8_tmp, object_ptr->ptr_4);
              goto label_2;
            }
            GT_STORE_P(object->ptr_0 , object_ptr);
            offset = offset + 1;
            object = ((void *) object) + 4;
          }

          goto label_3;
        }
        if (object_ptr->s8_e9 < '\x01')
        {
          state = object_ptr->s32_94;
          goto label_1;
        }
        object_ptr = GT_LOAD_P(LocalView_p2r7_b11_00_002da3a8_tmp, object_ptr->ptr_4);
      }
      else
      {
        label_3:
        object_ptr = GT_LOAD_P(LocalView_p2r7_b11_00_002da3a8_tmp, object_ptr->ptr_4);

      }
      label_2:
      if (object_ptr->s32_8 < 0)
      {
        object_ptr = 0;
      }

    }
    while (object_ptr != 0);
  }
  return offset;
}
