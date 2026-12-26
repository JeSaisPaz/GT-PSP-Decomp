/* GT PSP EBOOT 0x0015d3a8 - set a linked-list keyed entry's active flag. */
#include "r3_relax.h"

typedef struct R3KeyNode {
  GT_PTR32(struct R3KeyNode) next_00;     /* +0x00 */
  u8 pad_04[4];                  /* +0x04..+0x07 */
  s32 key_08;                    /* +0x08 */
  union {
    s32 value_0C;                /* +0x0c */
    s8 sbyte_0C;                 /* +0x0c */
    u8 byte_0C;                  /* +0x0c */
  };
} R3KeyNode;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3KeyNode, next_00) == 0x00, "R3KeyNode next_00");
_Static_assert(offsetof(R3KeyNode, key_08) == 0x08, "R3KeyNode key_08");
_Static_assert(offsetof(R3KeyNode, byte_0C) == 0x0c, "R3KeyNode byte_0C");
#endif

void gen_r3_rows_0015d3a8(R3KeyNode *list, s32 key, u32 value3)
{
  R3KeyNode *node = GT_LOAD_P(struct R3KeyNode, list->next_00);
  u32 flag = value3 & 0xffu;
  if (node != list)
  {
    if (node->key_08 == key)
    {
      node->byte_0C = (node->byte_0C != 0) || (flag != 0);
      return;
    }
    for (node = GT_LOAD_P(struct R3KeyNode, node->next_00); node != list; node = GT_LOAD_P(struct R3KeyNode, node->next_00))
    {
      if (node->key_08 == key)
      {
        node->byte_0C = (node->byte_0C != 0) || (flag != 0);
        return;
      }
    }
  }
  node = gen_callee_00331da0(0x10);
  if ((void *) node != (void *) ((u8 *) 0 - 8))
  {
    node->byte_0C = (u8) flag;
    node->key_08 = key;
  }
  gen_callee_00358078(node, list);
}
