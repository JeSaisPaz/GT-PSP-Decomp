/* GT PSP EBOOT 0x002d7f4c - leaf helper */
#include "p2r4_b11_00.h"
void *gen_p2r4_b11_00_002d7f4c(u32 value, s32 value2, s32 *object3)
{
  LocalView_p2r4_b11_00_002d7f4c_tmp *object_ptr;
  s32 state;
  LocalView_p2r4_b11_00_002d7f4c_tmp3 *item_ptr;
  void *aux_ptr;
  object_ptr = fn_sgxres_78d2_002d7278(value, gen_str_0048ce70);
  aux_ptr = 0;
  if ((((object_ptr != 0) && (object_ptr->s32_1c != 0)) && ((-1) < value2)) && ((item_ptr = (LocalView_p2r4_b11_00_002d7f4c_tmp3 *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_1c)) + (value2 * 8)), value2 <= (object_ptr->s32_20 + (-1)))))
  {
    state = item_ptr->s32_8;
    aux_ptr = 0;
    *object3 = state;
    if ((0 < state) && ((item_ptr = GT_LOAD_P(LocalView_p2r4_b11_00_002d7f4c_tmp3, item_ptr->ptr_c), 0 < ((s32) gt_u32_from_ptr(item_ptr)))))
    {
      aux_ptr = ((void *) item_ptr) + object_ptr->s32_14;
    }
  }
  return aux_ptr;
}
