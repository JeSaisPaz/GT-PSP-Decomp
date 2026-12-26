/* GT PSP EBOOT 0x00059a7c - leaf helper */
#include "p3_alclean_00.h"
void *p3al_p3_alclean_00_00059a7c(void *value, s32 value2)
{
  void *aux_ptr;
  aux_ptr = 0;
  if ((*((s32 *) (((value2 * 4) + value) + 0x118))) != (-1))
  {
    aux_ptr = (value + 0xb8) + (value2 * 0x30);
  }
  return aux_ptr;
}
