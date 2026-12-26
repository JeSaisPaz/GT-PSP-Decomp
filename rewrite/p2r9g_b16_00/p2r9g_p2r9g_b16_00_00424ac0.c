/* GT PSP EBOOT 0x00424ac0 - std::map<holder, ...>::insert(value): libstdc++'s _M_insert_unique with a
 * script-side "less" functor. Returns the pair (node, inserted) in the two result words. */
#include "p2r9g_b16_00.h"
#include "../include/script_less.h"

u64 p2r9g_p2r9g_b16_00_00424ac0(Arg0Object_0f015b *object, s32 *object2)
{
  void *comparator = GT_LOAD_P(void, object->ptr_0);
  LocalView_p2r9g_b16_00_00424ac0_ptr4 *parent = ((void *) object) + 4;
  LocalView_p2r9g_b16_00_00424ac0_ptr4 *node = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00424ac0_ptr4, object->ptr_8);
  u32 less = 1;

  while (node != 0)
  {
    parent = node;
    less = script_less(comparator, object2, &node->s32_10);
    node = (void *) (less != 0 ? GT_LOAD_P(void, node->ptr_8) : GT_LOAD_P(void, node->ptr_c));
  }
  node = parent;
  if (less == 0 || (void *) parent != GT_LOAD_P(void, object->voidptr_c))
  {
    if (less != 0)
      node = (void *) FUN_91c7_0035b174(node);
    if (script_less(comparator, &node->s32_10, object2) == 0)
      return gt_u32_from_ptr(node);
  }
  return ((u64) 1 << 32) | gt_u32_from_ptr(FUN_00424918(object, 0, parent, object2));
}
