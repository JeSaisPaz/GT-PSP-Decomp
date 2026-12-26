/* GT PSP EBOOT 0x003ea82c - leaf helper */
#include "gen_bulk2_3d_h.h"

void gen_3d_h_003ea82c(GenObj_3d_h_arg0_6a4a15 *object, u32 value2)
{
  s32 state;
  s32 *handle;
  GenObj_3d_h_003ea82c_ptr2 *entry;
  if (((void *) GT_LOAD_P(GenObj_3d_h_003ea82c_ptr2, object->f_0)) != object)
  {
    entry = GT_LOAD_P(GenObj_3d_h_003ea82c_ptr2, object->f_0);
    do
    {
      handle = GT_LOAD_P(void, entry->f_0);
      state = gen_callee2_001f96e0(value2, GT_LOAD_P(void, entry->f_8));
      if (state != 0)
      {
        gen_callee_00358094(entry);
        gen_callee_002579ec(&entry->f_8);
        gen_callee_00257c54(entry, 0xc, 4);
      }
      entry = (void *) handle;
    }
    while (((void *) object) != handle);
  }
  return;
}
