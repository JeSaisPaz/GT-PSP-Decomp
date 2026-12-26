/* GT PSP EBOOT 0x00057da8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00057da8(GenObj_front_04_arg0_9ab094 *object)
{
  GenObj_front_04_00057da8_tmp *entry;
  u32 result;
  gen_callee_a875ed_003304e0(((void *) object) + 8);
  entry = GT_LOAD_P(GenObj_front_04_00057da8_tmp, object->f_0);
  result = 0;
  if (entry->f_19 != '\0')
  {
    result = entry->f_88;
  }
  result = gen_callee_0c69a5_0005d9a8(GT_LOAD_P(s32, object->f_4), entry->f_7c, entry->f_80, entry->f_84, result);
  gen_callee_bdf83c_0033057c(((void *) object) + 8);
  return result;
}
