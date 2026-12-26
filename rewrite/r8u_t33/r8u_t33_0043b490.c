/* GT PSP EBOOT 0x0043b490 - walk a node list and invoke vtable slot 0. */
#include "r8u_t33.h"

u32 r8u_t33_0043b490(GT_PTR32(struct R8uT33Node) *list, GT_PTR32(struct R8uT33Node) *end, u32 value)
{
  struct R8uT33Node *node = GT_LOAD_P(struct R8uT33Node, *list);
  struct R8uT33Node *stop = GT_LOAD_P(struct R8uT33Node, *end);

  while (node != stop)
  {
    struct R8uT33Obj0Call *object = (struct R8uT33Obj0Call *)GT_LOAD_P(struct R8uT33ObjC, node->f_4);
    GT_LOAD_FN(GtFn_R8uT33Vt0Call_f_0, GT_LOAD_P(struct R8uT33Vt0Call, object->f_0)->f_0)(object, value);
    node = GT_LOAD_P(struct R8uT33Node, node->f_0);
  }
  return value;
}
