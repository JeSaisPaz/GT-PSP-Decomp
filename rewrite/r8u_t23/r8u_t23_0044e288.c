/* GT PSP EBOOT 0x0044e288 - leaf helper */
#include "r8u_t23.h"

void r8u_t23_0044e288(GenObj_t23_arg0_fbed61 *object)
{
  s32 state;
  GenObj_t23_0044e288_ptr *entry;
  GenObj_t23_0044e288_ptr2 *entry2;
  entry = GT_LOAD_P(GenObj_t23_0044e288_ptr, object->f_0);
  if (((void *) entry) != object)
  {
    state = entry->f_14;
    while (1)
    {
      entry2 = GT_LOAD_P(GenObj_t23_0044e288_ptr2, entry->f_0);
      if (state != 0)
      {
        gen_callee3_00360654(state);
      }
      gen_callee2_00331254(entry);
      if (((void *) entry2) == object)
        break;
      state = entry2->f_14;
      entry = (void *) entry2;
    }

  }
  return;
}
