/* GT PSP EBOOT 0x000595e0 - leaf helper */
#include "gen_sg2_c2.h"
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

void gen_sg2_c2_000595e0(GenObj_sg2_c2_arg0_d83ee2 *object)
{
  GenObj_sg2_c2_000595e0_ptr *entry;
  u32 *handle;
  u32 *handle2;
  GenObj_sg2_c2_000595e0_ptr4 *entry2;
  s32 offset;
  offset = 0;
  handle2 = ((void *) object) + 0x128;
  handle = ((void *) object) + 0x58;
  GT_STORE_P(object->f_0 , GT_LOAD_P(void, gen_ptr_0049b588));
  gen_callee_3a5675_000a319c(((void *) object) + 0x50);
  gen_callee_3a5675_000a319c(((void *) object) + 0x120);
  object->f_15 = 1;
  object->f_30 = 0xffffffff;
  object->f_16 = 0;
  object->f_17 = 0;
  object->f_1c = 0xffffffff;
  object->f_20 = 0xffffffff;
  object->f_24 = 0xffffffff;
  object->f_28 = 0;
  object->f_4c = 0;
  object->f_2c = 0xffffffff;
  object->f_18 = 0;
  gen_callee_65709b_00332018(((void *) object) + 4, 0, 0x11);
  entry = (void *) object;
  entry2 = (void *) object;
  do
  {
    gen_callee_d71e9d_0009393c(handle);
    offset = offset + 1;
    gen_callee_d71e9d_0009393c(handle2);
    handle = (u32 *) (((u8 *) handle) + 48);
    entry2->f_40 = 0;
    handle2 = (u32 *) (((u8 *) handle2) + 48);
    entry2 = (GenObj_sg2_c2_000595e0_ptr4 *) (((u8 *) entry2) + 1);
    entry->f_44 = 0xffffffff;
    entry = ((void *) entry) + 4;
  }
  while (offset != 2);
  offset = 0;
  entry = (GenObj_sg2_c2_000595e0_ptr *) (((u8 *) object) + 184);
  do
  {
    offset = offset + 1;
    gen_callee_d71e9d_0009393c(entry);
    entry = (GenObj_sg2_c2_000595e0_ptr *) (((u8 *) entry) + 48);
    object->f_118 = 0xffffffff;
    object = (GenObj_sg2_c2_arg0_d83ee2 *) (((u8 *) object) + 4);
  }
  while (offset != 2);
  return;
}
