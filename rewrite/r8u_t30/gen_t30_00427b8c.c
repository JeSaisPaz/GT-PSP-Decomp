/* GT PSP EBOOT 0x00427b8c - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t30_00427b8c_tmp *gen_t30_00427b8c(GenObj_t30_arg0_5c4f79 *value, s32 value2, GenObj_t30_arg2_9d3597 *value3, GenObj_t30_arg3_39ef91 *object4)
{
  GenObj_t30_00427b8c_tmp *entry;
  u32 word;
  u32 result;
  if ((value2 != 0) || ((result = 1, (((void *) value3) != (((void *) value) + 4)) && ((result = 0, object4->f_0 < value3->f_10)))))
  {
    result = 1;
  }
  entry = gen_callee2_00257c20(0x24, 4);
  if ((((void *) entry) + 0x10) != 0)
  {
    gen_callee_0026572c(((void *) entry) + 0x10, object4);
    word = object4->f_8;
    entry->f_14 = object4->f_4;
    entry->f_18 = word;
    gen_callee_00384f44(((void *) entry) + 0x1c, ((void *) object4) + 0xc);
    entry->f_20 = object4->f_10;
  }
  gen_callee_0035b2b8(result, entry, value3, ((void *) value) + 4);
  value->f_14 = value->f_14 + 1;
  return entry;
}
