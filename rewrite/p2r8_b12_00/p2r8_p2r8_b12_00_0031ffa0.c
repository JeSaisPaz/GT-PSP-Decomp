/* GT PSP EBOOT 0x0031ffa0 - leaf helper */
#include "p2r8_b12_00.h"
u32 p2r8_p2r8_b12_00_0031ffa0(s8 *object, void *value2)
{
  s8 state;
  u32 word;
  u32 status;
  u32 mode;
  s8 *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  s32 flag;
  if (object == 0)
  {
    label_1:
    word = 0;

  }
  else
  {
    word = 0;
    if ((value2 != 0) && ((word = 0, (*object) == '/')))
    {
      status = FUN_00331f60(object);
      mode = FUN_9c7e_00331f60(value2);
      if (status == 1)
      {
        word = 1;
      }
      else
      {
        word = 0;
        if (status <= mode)
        {
          aux_ptr = FUN_4788_0031f778(object);
          temp_ptr = FUN_4788_0031f778(value2);
          state = *aux_ptr;
          while (word = 1, state != '\0')
          {
            call_ptr = FUN_0031f7a0(aux_ptr);
            data_ptr = FUN_0031f7a0(temp_ptr);
            if (((((u8 *) call_ptr) - ((u8 *) aux_ptr)) != (((u8 *) data_ptr) - ((u8 *) temp_ptr))) || ((flag = FUN_003786bc(aux_ptr, temp_ptr, (void *) (((u8 *) call_ptr) - ((u8 *) aux_ptr))), flag != 0)))
              goto label_1;
            aux_ptr = FUN_4788_0031f778(call_ptr);
            temp_ptr = FUN_4788_0031f778(data_ptr);
            state = *aux_ptr;
          }

        }
      }
    }
  }
  return word;
}
