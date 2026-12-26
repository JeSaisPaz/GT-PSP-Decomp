/* GT PSP EBOOT 0x0032f624 - leaf helper */
#include "p2r8_b12_01.h"
u32 p2r8_p2r8_b12_01_0032f624(u32 value, u32 value2)
{
  LocalView_p2r8_b12_01_0032f624_tmp *object_ptr;
  LocalView_p2r8_b12_01_0032f624_ptr *item_ptr;
  (void) value;
  gen_data_00565204 = value2;
  if (GT_LOAD_P(void, gen_ptr_00573400) != 0)
  {
    object_ptr = (LocalView_p2r8_b12_01_0032f624_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00573400))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_00573400);
    while (1)
    {
      if (GT_LOAD_FN(Vcall_0032f624_1, object_ptr->ptr_8) != 0)
      {
        GT_LOAD_FN(Vcall_0032f624_1, object_ptr->ptr_8)(value2, object_ptr->u32_c);
      }
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_01_0032f624_ptr, item_ptr->ptr_0);
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_01_0032f624_tmp, item_ptr->ptr_4);
    }

  }
  return 0;
}
