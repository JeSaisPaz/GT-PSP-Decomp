/* GT PSP EBOOT 0x00379ca4 - leaf helper */
#include "p2r3_b13_01.h"
s8 *gen_p2r3_b13_01_00379ca4(s8 *object, s8 *object2)
{
  u8 *cursor;
  s8 *aux_ptr;
  s8 state;
  s8 *temp_ptr;
  LocalView_p2r3_b13_01_00379ca4_ptr3 *object_ptr;
  cursor = FUN_003756c4();
  object_ptr = (void *) (cursor + 0x5c);
  if (object == 0)
  {
    object = (void *) GT_LOAD_P(s8, object_ptr->ptr_0);
    if (GT_LOAD_P(s8, object_ptr->ptr_0) == 0)
    {
      return 0;
    }
  }
  do
  {
    state = *object2;
    aux_ptr = object2;
    while (1)
    {
      aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
      if (state == '\0')
      {
        aux_ptr = (void *) (((u8 *) object) + 1);
        if ((*object) == '\0')
        {
          GT_STORE_P(object_ptr->ptr_0 , 0);
          return 0;
        }
        do
        {
          state = *object2;
          temp_ptr = object2;
          while (1)
          {
            temp_ptr = (void *) (((u8 *) temp_ptr) + 1);
            if ((*aux_ptr) == state)
            {
              if (state == '\0')
              {
                GT_STORE_P(object_ptr->ptr_0 , 0);
                return object;
              }
              *aux_ptr = '\0';
              GT_STORE_P(object_ptr->ptr_0 , (void *) (((u8 *) aux_ptr) + 1));
              return object;
            }
            if (state == '\0')
              break;
            state = *temp_ptr;
          }

          aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
        }
        while (1);
      }
      if ((*object) == state)
        break;
      state = *aux_ptr;
    }

    object = (void *) (((u8 *) object) + 1);
  }
  while (1);
}
