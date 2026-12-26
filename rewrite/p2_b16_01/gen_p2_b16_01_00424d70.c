/* GT PSP EBOOT 0x00424d70 - std::map<holder, ...>::insert(hint, value): libstdc++'s _M_insert_unique with a
 * script-side "less" functor. Nodes: right child at +0xc, value (key first) at +0x10. */
#include "p2_b16_01.h"
#include "../include/script_less.h"

LocalView_p2_b16_01_00424d70_ptr *gen_p2_b16_01_00424d70(Arg0Object_68139b *object, Arg1Object_d03d33 *object2, s32 *object3)
{
  LocalView_p2_b16_01_00424d70_tmp *hint = (void *) object2;
  LocalView_p2_b16_01_00424d70_tmp *near;
  void *comparator = GT_LOAD_P(void, object->ptr_0);
  if ((void *) hint == ((void *) object) + 4)
  {
    near = GT_LOAD_P(void, object->ptr_10);
    if (object->s32_14 != 0 && script_less(comparator, &near->s32_10, object3) != 0)
      return FUN_00424918(object, 0, near, object3);
  }
  else if (script_less(comparator, object3, &hint->s32_10) != 0)
  {
    if (GT_LOAD_P(void, object->voidptr_c) == (void *) hint)
      return FUN_7d90_00424918(object, hint, hint, object3);
    near = FUN_91c7_0035b174(hint);
    if (script_less(comparator, &near->s32_10, object3) != 0)
    {
      if (near->s32_c == 0)
        return FUN_00424918(object, 0, near, object3);
      return FUN_7d90_00424918(object, hint, hint, object3);
    }
  }
  else
  {
    if (script_less(comparator, &hint->s32_10, object3) == 0)
      return (void *) hint;
    if (GT_LOAD_P(void, object->ptr_10) == (void *) hint)
      return FUN_00424918(object, 0, hint, object3);
    near = FUN_0035b100(hint);
    if (script_less(comparator, object3, &near->s32_10) != 0)
    {
      if (hint->s32_c == 0)
        return FUN_00424918(object, 0, hint, object3);
      return FUN_7d90_00424918(object, near, near, object3);
    }
  }
  return gt_ptr_from_u32((u32) FUN_00424ac0(object, object3));
}
