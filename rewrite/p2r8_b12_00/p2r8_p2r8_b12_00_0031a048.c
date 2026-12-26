/* GT PSP EBOOT 0x0031a048 - leaf helper */
#include "p2r8_b12_00.h"
void *p2r8_p2r8_b12_00_0031a048(void *value)
{
  s32 state;
  LocalView_p2r8_b12_00_0031a048_ptr *object_ptr;
  LocalView_p2r8_b12_00_0031a048_tmp2 *item_ptr;
  void *aux_ptr;
  aux_ptr = 0;
  if (GT_LOAD_P(void, gen_ptr_005733e4) != 0)
  {
    item_ptr = (LocalView_p2r8_b12_00_0031a048_tmp2 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_005733e4))[1]);
    object_ptr = GT_LOAD_P(void, gen_ptr_005733e4);
    while (1)
    {
      if ((item_ptr->s32_c != 0) && ((state = FUN_d1d3_00331fd8(GT_LOAD_P(void, item_ptr->voidptr_c), value), state == 0)))
      {
        aux_ptr = item_ptr;
      }
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031a048_ptr, object_ptr->ptr_0);
      if (object_ptr == 0)
        break;
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_0031a048_tmp2, object_ptr->ptr_4);
    }

  }
  return aux_ptr;
}
