/* GT PSP EBOOT 0x0039737c - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_0039737c(u32 value, GenObj_38_b_nt_arg2_b293d0 *object2, GenObj_38_b_nt_arg2_b293d0 *object3)
{
  u32 word;
  u32 word2;
  u32 word3;
  u32 *handle;
  u32 *handle2;
  (void) value;
  handle2 = ((void *) object3) + 0x70;
  do
  {
    word = object3->f_4;
    word2 = object3->f_8;
    word3 = object3->f_c;
    object2->f_0 = object3->f_0;
    object3 = ((void *) object3) + 0x10;
    handle = ((void *) object2) + 0x10;
    object2->f_4 = word;
    object2->f_8 = word2;
    object2->f_c = word3;
    object2 = (void *) handle;
  }
  while (((void *) object3) != handle2);
  *handle = object3->f_0;
  return;
}
