/* GT PSP EBOOT 0x002c8f00 - leaf helper */
#include "r5_up110.h"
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

void r5_up110_002c8f00(GenObj_up110_arg0_231248 *source_object, s32 source, void *input, s32 target)
{
  s32 byte_position;
  if (input != 0)
  {
    callee_00332018(input, 0, source * target);
  }
  if (source != 0)
  {
    byte_position = 0;
    do
    {
      source_object->f_4 = byte_position;
      byte_position = byte_position + 1;
      GT_STORE_P(source_object->f_0_ptr1 , input);
      input = (void *) (((u8 *) input) + target);
      source_object->f_8 = 0;
      source_object->f_c = 0;
      source_object->f_10 = 0;
      source_object = ((void *) source_object) + 0x14;
    }
    while (source != byte_position);
  }
  return;
}
