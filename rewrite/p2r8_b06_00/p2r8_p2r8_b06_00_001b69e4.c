/* GT PSP EBOOT 0x001b69e4 - leaf helper */
#include "p2r8_b06_00.h"
void p2r8_p2r8_b06_00_001b69e4(Arg0Object_7fb33c *value, Arg1Object_21cf78 *value2)
{
  LocalView_p2r8_b06_00_001b69e4_tmp *object_ptr;
  LocalView_p2r8_b06_00_001b69e4_tmp2 *item_ptr;
  LocalView_p2r8_b06_00_001b69e4_tmp3 *node_ptr;
  LocalView_p2r8_b06_00_001b69e4_tmp4 *record_ptr;
  FUN_001b6708(value, value2);
  record_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b69e4_tmp4, value2->ptr_44);
  for (node_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b69e4_tmp3, value->ptr_44); node_ptr != 0; node_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b69e4_tmp3, node_ptr->ptr_18))
  {
    item_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b69e4_tmp2, record_ptr->ptr_c);
    for (object_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b69e4_tmp, node_ptr->ptr_c); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b69e4_tmp, object_ptr->ptr_54))
    {
      p2r8_p2r8_b06_00_001b69e4((void *) object_ptr, (void *) item_ptr);
      item_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b69e4_tmp2, item_ptr->ptr_54);
    }

    record_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b69e4_tmp4, record_ptr->ptr_18);
  }

  return;
}
