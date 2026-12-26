/* GT PSP EBOOT 0x000b8a5c - adapted operation */
#include "r2_leaf_ops.h"

void r2_leaf_000b8a5c_store_int_0x24(GenObj_mech_lo_arg0_9a82ad *arg)
{
  GenObj_mech_lo_000b8a5c_tmp *item;
  u32 slot;
  item = ((void *)( GT_LOAD_P(void, arg->f_24_ptr)));
  slot = GT_LOAD_P(GenObj_mech_lo_GenObjNest_000b8a5c_1, arg->f_8)->f_520_u32;
  item->f_a8 = 0x3f800000;
  item->f_34 = slot;
  item->f_95 = 0;
  item->f_24 = slot;
  item->f_28 = 0;
  item->f_2c = 0;
  item->f_30 = 0;
  item->f_3a = 0;
  return;
}
