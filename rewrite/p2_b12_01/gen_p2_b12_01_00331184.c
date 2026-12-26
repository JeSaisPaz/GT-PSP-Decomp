/* GT PSP EBOOT 0x00331184 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_00331184(void)
{
  LocalView_p2_b12_01_00331184_tmp *object_ptr;
  LocalView_p2_b12_01_00331184_ptr *item_ptr;
  LocalView_p2_b12_01_00331184_tmp2 *node_ptr;
  u32 offset;
  LocalView_p2_b12_01_00331184_tmp4 *record_ptr;
  if (GT_LOAD_P(void, gen_ptr_00565408) != 0)
  {
    object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, gen_ptr_00565408)) + 0xc)));
    node_ptr = (LocalView_p2_b12_01_00331184_tmp2 *) GT_LOAD_P(void, gen_ptr_00565408);
    while (1)
    {
      record_ptr = GT_LOAD_P(LocalView_p2_b12_01_00331184_tmp4, node_ptr->ptr_4);
      if (object_ptr != 0)
      {
        offset = 0;
        item_ptr = ((void *) node_ptr) + 0x10;
        object_ptr = GT_LOAD_P(LocalView_p2_b12_01_00331184_tmp, item_ptr->ptr_0);
        while (1)
        {
          offset = offset + 1;
          item_ptr = ((void *) item_ptr) + 0xc;
          SysMemUserForUser_0x50f61d8a_00476938(object_ptr->u32_c);
          if (node_ptr->u32_c <= offset)
            break;
          object_ptr = GT_LOAD_P(LocalView_p2_b12_01_00331184_tmp, item_ptr->ptr_0);
        }

      }
      SysMemUserForUser_0x50f61d8a_00476938(node_ptr->u32_8);
      if (record_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b12_01_00331184_tmp, record_ptr->ptr_c);
      node_ptr = (void *) record_ptr;
    }

  }
  return;
}
