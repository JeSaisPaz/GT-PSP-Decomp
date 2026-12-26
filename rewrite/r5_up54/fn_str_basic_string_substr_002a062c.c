/* GT PSP EBOOT 0x002a062c - leaf helper */
#include "r5_up54.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *fn_str_basic_string_substr_002a062c(void *source, GenObj_up54_arg1_9eba0d *source_object)
{
  u32 status;
  if (((*((s32 *) ((void *) (((u8 *) GT_LOAD_P(void, source_object->f_0)) + (-0xc))))) == 0) || ((status = callee_003f9224(source_object, 0x2e, 0xffffffff), status == 0xffffffff)))
  {
    callee_1d57a9_00384f44(source, source_object);
  }
  else
  {
    if ((*((u32 *) ((void *) (((u8 *) GT_LOAD_P(void, source_object->f_0)) + (-0xc))))) < status)
    {
      callee_00356edc(gen_str_004aed84);
    }
    callee_667d4e_0038996c(source, source_object, status, 0xffffffff);
  }
  return source;
}
