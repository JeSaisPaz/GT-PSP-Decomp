/* GT PSP EBOOT 0x003f68f8 - leaf helper */
#include "p2r9s_b15_00.h"
void p2r9s_p2r9s_b15_00_003f68f8(void *value, u8 *value2)
{
  void *aux_ptr;
  u8 *value_bytes = (u8 *) value;
  aux_ptr = value_bytes + (((value2 - value_bytes) >> 4) * 8);
  if (((value2 - value_bytes) >> 3) < 0xf)
  {
    FUN_003f4ecc(value, value2);
    return;
  }
  p2r9s_p2r9s_b15_00_003f68f8(value, aux_ptr);
  p2r9s_p2r9s_b15_00_003f68f8(aux_ptr, value2);
  FUN_003f6724(value, aux_ptr, value2, (((u8 *) aux_ptr) - value_bytes) >> 3, (value2 - ((u8 *) aux_ptr)) >> 3, aux_ptr);
  return;
}
