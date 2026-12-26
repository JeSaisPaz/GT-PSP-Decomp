/* GT PSP EBOOT 0x003ea778 - leaf helper */
#include "gen_bulk2_3d_h.h"

void gen_3d_h_003ea778(GenObj_3d_h_arg0_38c75a *object, u32 value2)
{
  void *handle;
  s32 *handle2;
  GenObj_3d_h_003ea778_ptr2 *entry;
  if (((void *) GT_LOAD_P(GenObj_3d_h_003ea778_ptr2, object->f_0)) != object)
  {
    entry = GT_LOAD_P(GenObj_3d_h_003ea778_ptr2, object->f_0);
    do
    {
      handle = GT_LOAD_P(void, entry->f_8);
      handle2 = GT_LOAD_P(void, entry->f_0);
      if (handle == 0)
      {
        gen_callee_00257b7c(gen_str_0049ef7c);
      }
      handle = gen_callee_00272f20(handle, value2);
      if (handle != 0)
      {
        gen_callee_00358094(entry);
        gen_callee_002579ec(&entry->f_8);
        gen_callee_00257c54(entry, 0xc, 4);
      }
      entry = (void *) handle2;
    }
    while (((void *) object) != handle2);
  }
  return;
}
