/* GT PSP EBOOT 0x0031f7d8 - leaf helper */
#include "p2r8_b12_00.h"
void *p2r8_p2r8_b12_00_0031f7d8(s32 value, void *value2)
{
  s8 *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  s32 state;
  void *work_ptr;
  if (value == 0)
  {
    return value2;
  }
  aux_ptr = FUN_0031f778(value);
  temp_ptr = FUN_4788_0031f778(value2);
  if ((*aux_ptr) != '\0')
  {
    do
    {
      call_ptr = FUN_0031f7a0(aux_ptr);
      data_ptr = FUN_0031f7a0(temp_ptr);
      if (((((u8 *) call_ptr) - ((u8 *) aux_ptr)) != (((u8 *) data_ptr) - ((u8 *) temp_ptr))) || ((state = FUN_003786bc(aux_ptr, temp_ptr, (void *) (((u8 *) call_ptr) - ((u8 *) aux_ptr))), state != 0)))
        break;
      aux_ptr = FUN_4788_0031f778(call_ptr);
      temp_ptr = FUN_4788_0031f778(data_ptr);
    }
    while ((*aux_ptr) != '\0');
  }
  work_ptr = FUN_4788_0031f778(temp_ptr);
  return work_ptr;
}
