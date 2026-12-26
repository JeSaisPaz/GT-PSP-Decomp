/* GT PSP EBOOT 0x0031ccac - leaf helper */
#include "p2r8_b12_00.h"
s8 *p2r8_p2r8_b12_00_0031ccac(u32 value)
{
  s8 *aux_ptr;
  Vtable_0031ccac_tmp *object_ptr;
  LocalView_p2r8_b12_00_0031ccac_ptr2 *item_ptr;
  if (GT_LOAD_P(void, gen_ptr_00570f44) == 0)
  {
    aux_ptr = (void *) gen_str_004b13b4;
  }
  else
  {
    object_ptr = (Vtable_0031ccac_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00570f44))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_00570f44);
    while (aux_ptr = (void *) GT_LOAD_FN(Vcall_0031ccac_1, object_ptr->ptr_4)(value), (aux_ptr == 0) && ((item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031ccac_ptr2, item_ptr->ptr_0), item_ptr != 0)))
    {
      object_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
    }

  }
  return aux_ptr;
}
