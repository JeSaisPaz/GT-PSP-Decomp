/* GT PSP EBOOT 0x002a2cbc - leaf helper */
#include "r5_up55.h"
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

GenObj_up55_arg0_32c584 *r5_up55_002a2cbc(GenObj_up55_arg0_32c584 *source_object, s8 source, GenObj_up55_arg2_682b06 *target_object, s32 input, u32 target)
{
  u8 *data_ptr;
  s32 byte_position;
  u32 slot;
  u32 stride;
  u32 inner_position;
  if (((u32) (input - target_object->f_0)) <= target)
  {
    target = input - target_object->f_0;
  }
  callee_002911b8(source_object, target);
  if (target == 0)
  {
    byte_position = target_object->f_0;
  }
  else
  {
    inner_position = 0;
    stride = target;
    do
    {
      stride = stride - 1;
      data_ptr = (void *) (((u8 *) GT_LOAD_P(void, target_object->f_0_ptr)) + inner_position);
      slot = inner_position;
      if (source != '\0')
      {
        slot = stride;
      }
      inner_position = inner_position + 1;
      *((u8 *) (GT_LOAD_P(void, GT_LOAD_P(GenObj_up55_GenObjNest_002a2cbc_1, source_object->f_0)->f_14_ptr) + (s32) slot)) = *data_ptr;
    }
    while (target != inner_position);
    byte_position = target_object->f_0;
  }
  target_object->f_0 = byte_position + target;
  return source_object;
}
