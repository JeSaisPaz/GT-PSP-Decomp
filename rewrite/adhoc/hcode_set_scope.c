/* GT PSP EBOOT 0x0028cbf4 - set the HCode weak scope link. */
#include "adhoc.h"

void adhoc_hcode_set_scope(GtAdhocCode *self, GtAdhocObject *scope)
{
    if (scope != 0)
        gt_obj_retain_weak(scope);
    if (GT_LOAD_P(GtAdhocObject, self->scope) != 0)
        gt_obj_release_weak(GT_LOAD_P(GtAdhocObject, self->scope));
    GT_STORE_P(self->scope , scope);
}
