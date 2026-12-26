/* GT PSP EBOOT 0x000d20b4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u8 *r2_rem_000d20b4_op(GenObj_rem_arg0_47ba05 *object)
{
  u32 word;
  s32 state;
  u32 word2;
  u8 *handle;
  handle = gen_arru8_004e5be8;
  word2 = GT_LOAD_P(GenObj_rem_GenObjNest_000d20b4_1, object->f_0)->f_28;
  word = GT_LOAD_P(GenObj_rem_GenObjNest_000d20b4_1, object->f_0)->f_2c;
  state = gen_callee_a88d66_0012bfe0((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18), (((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18), gen_arru8_004e5be8, 0x40);
  if (state == 0)
  {
    handle = 0;
  }
  return handle;
}
