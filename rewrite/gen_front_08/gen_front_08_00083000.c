/* GT PSP EBOOT 0x00083000 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00083000(u32 value, GenObj_front_08_arg1_c76783 *object2)
{
  (void) value;
  object2->f_8 = GenBitsF32((u32) 0x3f800000);
  object2->f_0 = GenBitsF32((u32) 0x3f800000);
  object2->f_4 = GenBitsF32((u32) 0x3f800000);
  return 0;
}
