/* GT PSP EBOOT 0x0010cdf4 - leaf helper */
#include "p2r6_b04_00.h"
void p2r6_p2r6_b04_00_0010cdf4(void *value)
{
  LocalView_p2r6_b04_00_0010cdf4_ptr *object_ptr;
  u8 *cursor;
  void *scan_ptr;
  FUN_0010cc84(value);
  cursor = value + 0x18;
  if (value != ((void *) ((__INTPTR_TYPE__) (-0x10))))
  {
    while (scan_ptr = cursor + (-8), cursor != (value + 0x10))
    {
      object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-4)))));
      cursor = scan_ptr;
      if ((object_ptr != 0) && ((scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , scan_ptr + (-1)), scan_ptr == ((void *) 1))))
      {
        GT_LOAD_FN(Vcall_0010cdf4_1, GT_LOAD_P(Vtable_0010cdf4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , scan_ptr + (-1));
        if (scan_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_0010cdf4_1, GT_LOAD_P(Vtable_0010cdf4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
    }

  }
  return;
}
