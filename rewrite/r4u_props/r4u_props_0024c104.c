/* GT PSP EBOOT 0x0024c104 - leaf helper */
#include "r4u_props.h"

R4uObj_0024c104_ptr *r4u_props_0024c104(u32 value, u32 value2, u32 *object3)
{
  R4uObj_0024c104_ptr *entry;
  s32 state;
  (void) value;
  entry = r4u_callee_0035e344(0x118);
  r4u_callee_00308c04(entry);
  state = r4u_callee_0030899c(entry, value2, 0, 0);
  if (state < 0)
  {
    *object3 = 0x80460005;
    if (entry != 0)
    {
      GT_LOAD_FN(R4uVfn_0024c104_1, GT_LOAD_P(R4uVt_0024c104_ptr, entry->f_0)->f_4)(entry);
      return 0;
    }
  }
  else
  {
    *object3 = 0;
  }
  return entry;
}
