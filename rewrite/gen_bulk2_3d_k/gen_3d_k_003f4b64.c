/* GT PSP EBOOT 0x003f4b64 - leaf helper */
#include "gen_bulk2_3d_k.h"

void gen_3d_k_003f4b64(GenObj_3d_k_arg0_c1eb49 *object)
{
  u32 *handle;
  GenObj_3d_k_003f4b64_ptr3 *entry;
  GenObj_3d_k_003f4b64_ptr3 *entry2;
  entry2 = GT_LOAD_P(GenObj_3d_k_003f4b64_ptr3, object->f_0);
  if (((void *) entry2) != object)
  {
    handle = GT_LOAD_P(void, entry2->f_0);
    while (1)
    {
      entry = (void *) handle;
      gen_callee_002579ec(((void *) entry2) + 8);
      gen_callee_00257c54(entry2, 0xc, 4);
      if (((void *) entry) == object)
        break;
      handle = GT_LOAD_P(void, entry->f_0);
      entry2 = entry;
    }

  }
  return;
}
