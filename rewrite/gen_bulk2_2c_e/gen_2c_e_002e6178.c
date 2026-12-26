/* GT PSP EBOOT 0x002e6178 - leaf helper */
#include "gen_bulk2_2c_e.h"

void *gen_2c_e_002e6178(u32 value, s8 *object2, u32 value3, void *value4)
{
  void *handle;
  handle = gen_callee_002e6b24(value, object2, value3, gen_arrs8_0048dd18, gen_arrs8_0048dd10, gen_arrs8_0048dd14);
  if ((object2 != 0) && ((*object2) == '\0'))
  {
    gen_callee_002d49ec(object2, value4, value3);
  }
  return handle;
}
