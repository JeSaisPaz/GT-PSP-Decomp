/* GT PSP EBOOT 0x0008d194 - leaf helper */
#include "gen_sg2_c4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c4_0008d194(GenObj_sg2_c4_arg0_6f809f *object)
{
  void *handle;
  GenObj_sg2_c4_0008d194_ptr *entry;
  GenObj_sg2_c4_0008d194_ptr2 *entry2;
  s32 offset;
  offset = 0;
  object->f_1c = 1;
  object->f_20 = 2;
  object->f_18 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_24 = 0;
  object->f_28 = 0;
  entry = (void *) object;
  entry2 = (void *) object;
  do
  {
    entry->f_2c = 0;
    offset = offset + 1;
    entry->f_38 = 0;
    handle = gen_callee_0c0786_0035e344(8);
    gen_callee_b0ac57_0008b3cc(handle);
    GT_STORE_P(entry->f_44_ptr1 , handle);
    entry->f_50 = 0x481907ff;
    entry->f_5c = 0;
    entry = ((void *) entry) + 4;
    entry2->f_68 = 0;
    entry2 = (GenObj_sg2_c4_0008d194_ptr2 *) (((u8 *) entry2) + 1);
  }
  while (offset != 3);
  object->f_74 = 1;
  object->f_6b = 0;
  object->f_6c = 0;
  object->f_70 = 0;
  return;
}
