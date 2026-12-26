/* GT PSP EBOOT 0x0043aacc - walk entries backwards and invoke slot 0. */
#include "r8u_t33.h"

u32 r8u_t33_0043aacc(GT_PTR32(struct R8uT33Node) *cursor, GT_PTR32(struct R8uT33Node) *end, u32 value)
{
  while (GT_LOAD_P(struct R8uT33Node, *cursor) != GT_LOAD_P(struct R8uT33Node, *end))
  {
    struct R8uT33Obj0Call *object;
    object = GT_LOAD_P(struct R8uT33Obj0Call, *(GT_PTR32(struct R8uT33Obj0Call) *)((u8 *)GT_LOAD_P(struct R8uT33Node, *cursor) - 8));
    GT_LOAD_FN(GtFn_R8uT33Vt0Call_f_0, GT_LOAD_P(struct R8uT33Vt0Call, object->f_0)->f_0)(object, value);
    GT_STORE_P(*cursor, (struct R8uT33Node *)((u8 *)GT_LOAD_P(struct R8uT33Node, *cursor) - 8));
  }
  return value;
}
