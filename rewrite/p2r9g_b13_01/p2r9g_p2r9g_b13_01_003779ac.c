/* GT PSP EBOOT 0x003779ac - leaf helper */
#include "p2r9g_b13_01.h"
u32 *p2r9g_p2r9g_b13_01_003779ac(u32 *object, const u8 *src)
{
  u32 *aux_ptr;
  u32 *temp_ptr;
  temp_ptr = object;
  if (((((u32) ((__UINTPTR_TYPE__) object)) & 3) == 0) && ((aux_ptr = object, ((((*object) + 0xfefefeff) & (~(*object))) & 0x80808080) == 0)))
  {
    do
    {
      temp_ptr = aux_ptr;
      aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
    }
    while (((((*aux_ptr) + 0xfefefeff) & (~(*aux_ptr))) & 0x80808080) == 0);
    temp_ptr = aux_ptr;
    if (((s8) (*aux_ptr)) == '\0')
      goto label_1;
    temp_ptr = (u32 *) (((u8 *) temp_ptr) + 1);
  }
  for (; ((s8) (*temp_ptr)) != '\0'; temp_ptr = (u32 *) (((u8 *) temp_ptr) + 1))
  {
  }

  label_1:
  FUN_00377b6c((u8 *) temp_ptr, src);

  return object;
}
