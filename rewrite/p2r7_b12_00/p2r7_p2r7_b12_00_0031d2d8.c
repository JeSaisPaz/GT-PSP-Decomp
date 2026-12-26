/* GT PSP EBOOT 0x0031d2d8 - leaf helper */
#include "p2r7_b12_00.h"
void p2r7_p2r7_b12_00_0031d2d8(s32 value, s32 value2)
{
  u32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2r7_b12_00_0031d2d8_ptr3 *object_ptr;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_0031cd10(gen_arru32_00564b50, 0);
      FUN_0031cd10(gen_arru32_00564b60, 1);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    temp_ptr = (void *) gen_arru32_00564b70;
    object_ptr = (void *) gen_arru32_00564b60;
    aux_ptr = (u32 *) GT_LOAD_P(void, gen_ptr_00564b60);
    while (1)
    {
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-16));
      object_ptr = ((void *) object_ptr) + (-16);
      GT_LOAD_FN(Vcall_0031d2d8_1, GT_LOAD_P(Vtable_0031d2d8_ptr3, object_ptr->ptr_0)->ptr_0)(temp_ptr);
      if (temp_ptr == gen_arru32_00564b50)
        break;
      (void) aux_ptr;
    }

  }
  return;
}
