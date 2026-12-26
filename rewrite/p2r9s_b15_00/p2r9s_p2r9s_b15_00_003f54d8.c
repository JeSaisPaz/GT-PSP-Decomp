/* GT PSP EBOOT 0x003f54d8 - leaf helper */
#include "p2r9s_b15_00.h"
void p2r9s_p2r9s_b15_00_003f54d8(void *value, void *value2, void *value3, s32 value4)
{
  s32 total;
  s32 *aux_ptr;
  void *temp_ptr;
  total = ((s32) (((u8 *) value2 - (u8 *) value) >> 3));
  if ((value4 * 2) <= total)
  {
    do
    {
      temp_ptr = (u8 *) value + (value4 * 8);
      value3 = FUN_003f53c8(value, temp_ptr, temp_ptr, (u8 *) value + (value4 * 0x10), value3, value);
      value = (u8 *) value + (value4 * 0x10);
      total = ((s32) (((u8 *) value2 - (u8 *) value) >> 3));
    }
    while ((value4 * 2) <= total);
  }
  aux_ptr = &value4;
  if (total <= value4)
  {
    aux_ptr = &total;
  }
  value4 = *aux_ptr;
  temp_ptr = (u8 *) value + (value4 * 8);
  FUN_cf23_003f53c8(value, temp_ptr, temp_ptr, value2, value3, value);
  return;
}
