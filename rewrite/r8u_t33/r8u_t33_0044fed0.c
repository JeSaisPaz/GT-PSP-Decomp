/* GT PSP EBOOT 0x0044fed0 - decode one byte through a compressed trie/table node. */
#include "r8u_t33.h"

s32 r8u_t33_0044fed0(struct R8uT33DecodeNode *node, u32 offset)
{
  u8 state;
  char out[16];

  if (GT_LOAD_P(const u8, node->base) != 0)
    return (s32)(s8)GT_LOAD_P(const u8, node->base)[(s32) offset];

  state = node->state;
  do
  {
    while (state == 1u)
    {
      struct R8uT33DecodeNode *child = GT_LOAD_P(struct R8uT33DecodeNode, node->f_18.child);
      if (offset < child->f_0)
      {
        state = child->state;
        node = child;
      }
      else
      {
        node = GT_LOAD_P(struct R8uT33DecodeNode, node->next);
        offset -= child->f_0;
        state = node->state;
      }
    }
    if (((s32) state) < 2)
      break;
    if (((s32) state) < 4)
    {
      struct R8uT33DecodeObj *obj = GT_LOAD_P(struct R8uT33DecodeObj, node->f_18.obj);
      GT_LOAD_FN(GtFn_R8uT33DecodeVt_f_8, GT_LOAD_P(struct R8uT33DecodeVt, obj->f_0)->f_8)(obj, offset, 1u, out);
      return (s32)(s8)out[0];
    }
  }
  while (state != 0u);
  return (s32)(s8)GT_LOAD_P(const u8, node->f_18.bytes)[(s32) offset];
}
