/* GT PSP EBOOT 0x0015d784 - refresh update-task references under its lock. */
#include "r3_relax.h"

typedef void (*R3RefReleaseFn)(void *);
typedef void *(*R3TaskAcquireFn)(void *);

typedef struct R3RefVtable {
  u8 pad_00[8];
  GT_FNPTR32(R3RefReleaseFn) release_08;
  GT_FNPTR32(R3RefReleaseFn) release_0C;
} R3RefVtable;

typedef struct R3TaskVtable {
  u8 pad_00[8];
  GT_FNPTR32(R3TaskAcquireFn) acquire_08;
} R3TaskVtable;

typedef struct R3RefNode {
  GT_PTR32(const R3RefVtable) vtable_00;
  s32 refcount_04;
  s32 refcount_08;
} R3RefNode;

struct R3UpdateTask {
  GT_PTR32(const R3TaskVtable) vtable_00;   /* +0x00 */
  u8 pad_04[8];                    /* +0x04..+0x0b */
  s32 value_0C;                    /* +0x0c */
  GT_PTR32(R3RefNode) ref_10;               /* +0x10 */
  u8 pad_14[4];                    /* +0x14..+0x17 */
  u8 lock_18[0x28];                /* +0x18..+0x3f */
  s32 value_40;                    /* +0x40 */
  GT_PTR32(R3RefNode) ref_44;               /* +0x44 */
  union {
    s32 word_48;                   /* +0x48 */
    u8 byte_48;                    /* +0x48 */
  };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3UpdateTask, value_0C) == 0x0c, "R3UpdateTask value_0C");
_Static_assert(offsetof(R3UpdateTask, ref_10) == 0x10, "R3UpdateTask ref_10");
_Static_assert(offsetof(R3UpdateTask, lock_18) == 0x18, "R3UpdateTask lock_18");
_Static_assert(offsetof(R3UpdateTask, value_40) == 0x40, "R3UpdateTask value_40");
_Static_assert(offsetof(R3UpdateTask, ref_44) == 0x44, "R3UpdateTask ref_44");
_Static_assert(offsetof(R3UpdateTask, word_48) == 0x48, "R3UpdateTask word_48");
#endif

void gen_r3_rows_0015d784(R3UpdateTask *task)
{
  R3RefNode *new_ref;
  R3RefNode *old_ref;
  s32 count;

  if ((s8) task->word_48 == 0)
  {
    return;
  }
  gen_callee_003304e0(task->lock_18);
  new_ref = GT_LOAD_P(R3RefNode, task->ref_10);
  task->value_40 = task->value_0C;
  if (new_ref != GT_LOAD_P(R3RefNode, task->ref_44))
  {
    if (new_ref != 0)
    {
      new_ref->refcount_04 = new_ref->refcount_04 + 1;
    }
    old_ref = GT_LOAD_P(R3RefNode, task->ref_44);
    if (old_ref != 0)
    {
      count = old_ref->refcount_04;
      old_ref->refcount_04 = count - 1;
      if (count != 1)
      {
        GT_STORE_P(task->ref_44 , new_ref);
        goto released_old;
      }
      GT_LOAD_FN(R3RefReleaseFn, GT_LOAD_P(const R3RefVtable, old_ref->vtable_00)->release_08)(old_ref);
      count = old_ref->refcount_08;
      old_ref->refcount_08 = count - 1;
      if (count != 1)
      {
        GT_STORE_P(task->ref_44 , new_ref);
        goto released_old;
      }
      GT_LOAD_FN(R3RefReleaseFn, GT_LOAD_P(const R3RefVtable, old_ref->vtable_00)->release_0C)(old_ref);
    }
    GT_STORE_P(task->ref_44 , new_ref);
  }
  released_old:
  task->byte_48 = 0;

  new_ref = GT_LOAD_FN(R3TaskAcquireFn, GT_LOAD_P(const R3TaskVtable, task->vtable_00)->acquire_08)(task);
  if (new_ref == 0)
  {
    old_ref = GT_LOAD_P(R3RefNode, task->ref_10);
    task->value_0C = 0;
    GT_STORE_P(task->ref_10 , 0);
    if (old_ref != 0)
    {
      count = old_ref->refcount_04;
      old_ref->refcount_04 = count - 1;
      if (count == 1)
      {
        GT_LOAD_FN(R3RefReleaseFn, GT_LOAD_P(const R3RefVtable, old_ref->vtable_00)->release_08)(old_ref);
        count = old_ref->refcount_08;
        old_ref->refcount_08 = count - 1;
        if (count == 1)
        {
          GT_LOAD_FN(R3RefReleaseFn, GT_LOAD_P(const R3RefVtable, old_ref->vtable_00)->release_0C)(old_ref);
        }
      }
    }
  }
  gen_callee_0033057c(task->lock_18);
}
