/* GT PSP EBOOT 0x002be730 - leaf helper */
#include "r5_up115.h"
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

void *r5_up115_002be730(void *source, GenObj_up115_arg1_44f765 *source_object, u32 input)
{
  u8 byte_position;
  s32 status;
  s32 slot;
  GenObj_up115_002be730_ptr *node;
  GenObj_up115_002be730_tmp3 *next_node;
  next_node = GT_LOAD_P(GenObj_up115_002be730_tmp3, source_object->f_0);
  status = callee_002be6c8(source_object);
  node = (void *) (&next_node->f_8);
  if (0 < status)
  {
    slot = 0;
    if (input == next_node->f_8)
    {
      label_1:
      callee_464f25_002be6d4(source, gt_u32_from_ptr(node));

      return source;
    }
    byte_position = next_node->f_a;
    while (1)
    {
      slot = slot + 1;
      node = ((void *) node) + byte_position;
      if (status == slot)
        break;
      if (input == node->f_0)
        goto label_1;
      byte_position = node->f_2;
    }

  }
  callee_e86059_002be6d4(source, 0);
  return source;
}
