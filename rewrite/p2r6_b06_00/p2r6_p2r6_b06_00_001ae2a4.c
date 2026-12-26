/* GT PSP EBOOT 0x001ae2a4 - leaf helper */
#include "p2r6_b06_00.h"
void p2r6_p2r6_b06_00_001ae2a4(void *value, void *value2)
{
  void *aux_ptr;
  aux_ptr = value + 0x30;
  fn_str_mroottransition_001a7800(value);
  FUN_001ad4f0(value, aux_ptr, value + 0x18);
  FUN_001ad874(value, aux_ptr, 0, value2);
  FUN_001aba10(value, aux_ptr, value + 0x18);
  fn_str_mroottransition_001a78a8(value);
  return;
}
