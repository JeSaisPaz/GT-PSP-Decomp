/* GT PSP EBOOT 0x00319e24 - leaf helper */
#include "p2r3_b12_00.h"
void gen_p2r3_b12_00_00319e24(Arg0Object_03880d *value)
{
  LocalView_p2r3_b12_00_00319e24_tmp *object_ptr;
  LocalView_p2r3_b12_00_00319e24_tmp2 *item_ptr;
  LocalView_p2r3_b12_00_00319e24_tmp3 *node_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r3_b12_00_00319e24_tmp, value->ptr_8);
  item_ptr = (void *) GT_LOAD_P(Arg0Object_03880d, object_ptr->ptr_c);
  if (item_ptr == 0)
  {
    node_ptr = 0;
  }
  else
  {
    node_ptr = 0;
    while (0 < FUN_aae9_003778c4(GT_LOAD_P(void, value->ptr_4), GT_LOAD_P(void, item_ptr->ptr_4)))
    {
      node_ptr = (void *) item_ptr;
      if (item_ptr->s32_14 == 0)
      {
        item_ptr = 0;
        goto label_1;
      }
      item_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_14);
    }

    if (node_ptr != 0)
    {
      label_1:
      GT_STORE_P(node_ptr->ptr_14 , value);

      goto label_2;
    }
    object_ptr = GT_LOAD_P(LocalView_p2r3_b12_00_00319e24_tmp, value->ptr_8);
  }
  GT_STORE_P(object_ptr->ptr_c , value);
  label_2:
  GT_STORE_P(value->ptr_14 , item_ptr);

  GT_STORE_P(value->ptr_10 , node_ptr);
  return;
}
