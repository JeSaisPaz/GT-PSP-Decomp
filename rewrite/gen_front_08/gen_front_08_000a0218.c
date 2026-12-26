/* GT PSP EBOOT 0x000a0218 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_000a0218(GenObj_front_08_arg0_bcc972 *object)
{
  s32 state;
  u8 word;
  state = GT_LOAD_FN(GenVfn_000a0218_1, GT_LOAD_P(GenVt_000a0218_object, object->f_0)->f_64)(object);
  word = 0;
  if ((state != 0) && (((s8) object->f_2f8) != '\0'))
  {
    word = GT_LOAD_P(GenObj_front_08_GenObjNest_000a0218_1, object->f_1e4)->f_43f;
  }
  return (u8) (word);
}
