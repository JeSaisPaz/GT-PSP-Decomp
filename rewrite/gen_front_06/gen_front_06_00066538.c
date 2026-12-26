/* GT PSP EBOOT 0x00066538 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_06_00066538(GenObj_front_06_arg0_48f79e *object)
{
  s32 offset;
  GenObj_front_06_00066538_ptr *entry;
  u32 *handle;
  handle = ((void *) object) + 0x4238;
  entry = ((void *) object) + 0xc;
  object->f_0 = 0;
  object->f_4 = 0;
  gen_callee_4d5867_00071038(((void *) object) + 8, handle);
  object->f_420c = 0;
  object->f_420e = 0;
  gen_callee_43eac0_00324dcc(((void *) object) + 0x4210);
  offset = 0;
  do
  {
    offset = offset + 1;
    entry->f_83 = 0;
    entry = ((void *) entry) + 0x84;
  }
  while (offset != 0x80);
  gen_callee_3ee67a_00068e44(handle);
  GT_STORE_P(object->f_4240 , gen_tbl_004bb6c0);
  return gen_callee_c55f71_00066f48(handle, &object->f_4240_ptr1);
}
