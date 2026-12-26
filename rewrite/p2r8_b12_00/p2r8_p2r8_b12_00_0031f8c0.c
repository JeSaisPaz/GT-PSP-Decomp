/* GT PSP EBOOT 0x0031f8c0 - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_0031f8c0(Arg0Object_dcabc9 *object)
{
  u8 *cursor;
  s8 *aux_ptr;
  void *scan_ptr;
  scan_ptr = GT_LOAD_P(void, object->voidptr_0);
  cursor = scan_ptr + object->s32_8;
  if (scan_ptr != cursor)
  {
    aux_ptr = (void *) (cursor + (-1));
    if ((*((s8 *) (cursor + (-1)))) == '/')
    {
      *aux_ptr = '\0';
    }
    else
    {
      scan_ptr = (void *) (((u8 *) aux_ptr) - ((u8 *) scan_ptr));
      cursor = 0;
      do
      {
        aux_ptr = (void *) (((u8 *) aux_ptr) + (-1));
        if (cursor == scan_ptr)
          goto label_1;
        cursor = cursor + 1;
      }
      while ((*aux_ptr) != '/');
      *aux_ptr = '\0';
    }
  }
  label_1:
  FUN_f5f9_00318b80(object);

  return;
}
