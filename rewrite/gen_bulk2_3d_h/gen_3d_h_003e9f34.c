/* GT PSP EBOOT 0x003e9f34 - leaf helper */
#include "gen_bulk2_3d_h.h"

void gen_3d_h_003e9f34(GenObj_3d_h_arg0_09cce2 *object, u32 value2, u32 value3)
{
  void *handle;
  s32 *handle2;
  GenObj_3d_h_003e9f34_ptr2 *entry;
  if (((void *) GT_LOAD_P(GenObj_3d_h_003e9f34_ptr2, object->f_0)) != object)
  {
    entry = GT_LOAD_P(GenObj_3d_h_003e9f34_ptr2, object->f_0);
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
        handle = gen_callee_00257c20(0xc, 4);
        if ((((void *) handle) + 8) != 0)
        {
          gen_callee_001f9ac8(((void *) handle) + 8, &entry->f_8);
        }
        gen_callee_00358078(handle, value3);
        gen_callee_003e9e24(object, entry);
      }
      entry = (void *) handle2;
    }
    while (((void *) object) != handle2);
  }
  return;
}
