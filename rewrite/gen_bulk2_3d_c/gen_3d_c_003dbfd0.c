/* GT PSP EBOOT 0x003dbfd0 - release a reference and return its saved value */
#include "gen_bulk2_3d_c.h"

u32 gen_3d_c_003dbfd0(u32 reserved, u32 *reference)
{
  u32 saved;
  (void)reserved;
  saved = *reference;
  gen_callee_00358094(reference);
  gen_callee3_00331254(reference);
  return saved;
}
