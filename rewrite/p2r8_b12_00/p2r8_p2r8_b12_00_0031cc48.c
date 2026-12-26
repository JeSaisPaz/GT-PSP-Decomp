/* GT PSP EBOOT 0x0031cc48 - leaf helper */
#include "p2r8_b12_00.h"
u8 *p2r8_p2r8_b12_00_0031cc48(u32 value)
{
  u8 *aux_ptr;
  Vtable_0031cc48_ptr2 *object_ptr;
  LocalView_p2r8_b12_00_0031cc48_ptr3 *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_00570f44) == 0)
  {
    aux_ptr = (void *) gen_arru8_00564b74;
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00570f44))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_00570f44);
    while (aux_ptr = (void *) GT_LOAD_FN(Vcall_0031cc48_1, object_ptr->ptr_0)(value), (aux_ptr == 0) && ((item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031cc48_ptr3, item_ptr->ptr_0), item_ptr != 0)))
    {
      object_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
    }

  }
  return aux_ptr;
}
