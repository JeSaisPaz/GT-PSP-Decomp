/* GT PSP EBOOT 0x0024c634 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024c634(R4uObj_0024c634_value *value, R4uObj_0024c634_value2 *value2, u32 *object3, u32 *object4)
{
  R4uObj_0024c634_tmp *entry;
  if (((u16) value2->f_4) == 0)
  {
    if (GT_LOAD_P(R4uObjNest_0024c634_1, value->f_10) != 0)
    {
      *object3 = (u32) GT_LOAD_P(R4uObjNest_0024c634_1, value->f_10)->f_4;
      *object4 = (u32) GT_LOAD_P(R4uObjNest_0024c634_1, value->f_10)->f_5;
      return;
    }
    entry = GT_LOAD_P(R4uObj_0024c634_tmp, value->f_8);
  }
  else
  {
    if (GT_LOAD_P(R4uObjNest_0024c634_2, value->f_c) != 0)
    {
      *object3 = (u32) GT_LOAD_P(R4uObjNest_0024c634_2, value->f_c)->f_8;
      *object4 = (u32) GT_LOAD_P(R4uObjNest_0024c634_2, value->f_c)->f_9;
      return;
    }
    entry = GT_LOAD_P(R4uObj_0024c634_tmp, value->f_8);
  }
  *object3 = (u32) entry->f_4;
  *object4 = (u32) GT_LOAD_P(R4uObj_0024c634_tmp, value->f_8)->f_5;
  return;
}
