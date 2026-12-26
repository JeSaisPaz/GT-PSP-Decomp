/* GT PSP EBOOT 0x00328e7c - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_00328e7c(Arg0Object_008b19 *value, u8 *value2)
{
  LocalView_p2_b12_00_00328e7c_tmp *object_ptr;
  LocalView_p2_b12_00_00328e7c_tmp *item_ptr;
  LocalView_p2_b12_00_00328e7c_tmp3 *node_ptr;
  if (value2 != 0)
  {
    node_ptr = (void *) (value2 + (-0x10));
    object_ptr = FUN_00328780(value, node_ptr);
    if (object_ptr != 0)
    {
      FUN_00330d40(((void *) value) + 0x58);
      object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (value2 + (-0x10))));
      if (object_ptr == 0)
      {
        FUN_00328458(value, node_ptr);
      }
      else
        if (object_ptr->s32_8 != (-1))
      {
        FUN_6c6e_00328720(value, object_ptr);
        FUN_00328484(value, object_ptr, node_ptr);
        node_ptr = (void *) object_ptr;
      }
      item_ptr = GT_LOAD_P(LocalView_p2_b12_00_00328e7c_tmp, node_ptr->ptr_4);
      if ((((void *) item_ptr) < GT_LOAD_P(void, value->voidptr_8)) && (item_ptr->s32_8 != (-1)))
      {
        FUN_6c6e_00328720(value, item_ptr);
        FUN_00328484(value, node_ptr, item_ptr);
      }
      FUN_00328504(value, node_ptr);
      FUN_00330d80(((void *) value) + 0x58);
      return;
    }
  }
  return;
}
