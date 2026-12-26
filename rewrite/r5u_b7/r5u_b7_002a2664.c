/* GT PSP EBOOT 0x002a2664 - insert a key into the stream map if missing and write its value */
#include "r5u_b7.h"

void r5u_b7_002a2664(R5uB7Stream_002a2664 *stream, R5uB7StrSlot_002a2664 *key)
{
  void *node;
  R5uB7Pair_002a2664 entry;
  u8 alloc_tmp;
  u32 value;

  node = r5u_callee_00409a48(&stream->f_4, key);
  if ((void *)node == (void *)&stream->f_4.f_4)
  {
    value = stream->f_18;
    r5u_callee_00384f44(&entry.f_0, key);
    entry.f_4 = value;
    (void)r5u_callee_00409ef8(&stream->f_4, &entry);
    r5u_b7_release_string(GT_LOAD_P(u8, entry.f_0), &alloc_tmp);
  }
  else
  {
    value = ((R5uB7MapNode_002a2664 *)node)->f_14;
  }
  r5u_callee_002a1e90(stream, value);
}
