/* GT PSP EBOOT 0x0005b6ec - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005b6ec(GenObj_front_04_arg0_df9350 *object, u32 value2, u32 value3_word, u32 value4_word)
{
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  GenObj_front_04_0005b6ec_ptr *entry;
  if (value3 != '\0')
  {
    entry = gen_callee_5a1c81_000d6588(GT_LOAD_P(GenObj_front_04_0005b6ec_ptr, object->f_0)->f_5ac, value2);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0005b6ec_1, GT_LOAD_P(GenVt_0005b6ec_ptr, entry->f_0)->f_1c)(entry, 1);
    }
    if (value4 != '\0')
    {
      gen_callee_502319_0005b66c(object, value2);
      return;
    }
  }
  return;
}
