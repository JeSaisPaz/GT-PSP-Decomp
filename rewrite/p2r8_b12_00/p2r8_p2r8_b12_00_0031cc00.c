/* GT PSP EBOOT 0x0031cc00 - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_0031cc00(void)
{
  Vtable_0031cc00_tmp *object_ptr;
  LocalView_p2r8_b12_00_0031cc00_ptr *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_00570f44) != 0)
  {
    object_ptr = (Vtable_0031cc00_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00570f44))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_00570f44);
    while (1)
    {
      GT_LOAD_FN(Vcall_0031cc00_1, object_ptr->ptr_8)();
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031cc00_ptr, item_ptr->ptr_0);
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
    }

  }
  return;
}
