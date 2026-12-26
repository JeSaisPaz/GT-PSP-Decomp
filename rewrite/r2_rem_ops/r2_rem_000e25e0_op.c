/* GT PSP EBOOT 0x000e25e0 - guarded virtual call after feature check */
#include "r2_rem_ops.h"

u32 r2_rem_000e25e0_op(GenSelf_000e25e0 *value, u32 value2_word, u32 value3)
{
  u8 value2 = (u8) value2_word;
  GenObj_000e25e0 *object;

  if (r2_ext_000e111c(value) != 0)
  {
    r2_ext_000e2548(value);
    object = GT_LOAD_P(GenObj_000e25e0, value->f_0);
    GT_LOAD_FN(GenVfn_000e25e0_1, GT_LOAD_P(GenVt_000e25e0, object->f_0)->f_68)(object, (u8)(value2 & 0xffu), value3);
  }
  return 1;
}
