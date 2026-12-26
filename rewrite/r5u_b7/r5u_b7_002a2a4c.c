/* GT PSP EBOOT 0x002a2a4c - write a node map as a string vector */
#include "r5u_b7.h"

void r5u_b7_002a2a4c(R5uB7Stream_002a2a4c *stream)
{
  u32 count;
  R5uB7Node_002a2a4c *node;
  u32 old_count;
  u32 index;
  u8 *empty GT_SLOT_INIT;
  u8 alloc_tmp;

  count = stream->f_18;
  node = GT_LOAD_P(R5uB7Node_002a2a4c, stream->f_10);
  r5u_callee_002a1e90(stream, count);
  if (count != 0)
  {
    old_count = (u32)(GT_LOAD_P(GT_PTR32(u8), stream->f_20) - GT_LOAD_P(GT_PTR32(u8), stream->f_1c));
    empty = r5u_data_00570fdc;
    if (count < old_count)
    {
      r5u_callee_0042d1e0(&stream->f_1c, GT_LOAD_P(GT_PTR32(u8), stream->f_1c) + count, GT_LOAD_P(GT_PTR32(u8), stream->f_20));
    }
    else
    {
      r5u_callee_0042cf28(&stream->f_1c, GT_LOAD_P(GT_PTR32(u8), stream->f_20), count - old_count, &empty);
    }
    r5u_b7_release_string(empty, &alloc_tmp);
    while ((void *)node != (void *)&stream->f_8)
    {
      r5u_callee_003815e0(&GT_LOAD_P(GT_PTR32(u8), stream->f_1c)[node->f_14], &node->f_10);
      node = r5u_callee_0035b100(node);
    }
    for (index = 0; index < count; index++)
    {
      r5u_callee_002a2178(stream, &GT_LOAD_P(GT_PTR32(u8), stream->f_1c)[index]);
    }
  }
}
