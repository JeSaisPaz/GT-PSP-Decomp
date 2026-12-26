/* GT PSP EBOOT 0x001c3ec0 - MManager.registerClass native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mmanager_register_class(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                   u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *manager GT_SLOT_INIT;
    GtAdhocObject *cls GT_SLOT_INIT;

    (void)result;
    if (argc != 1u)
        return;
    manager = 0;
    adhoc_as_class_001c1850(&manager, self);
    cls = 0;
    adhoc_as_class_0028e548(&cls, argv);
    if (manager == 0)
        gt_assert_fail(s_MManager_004a23a0);
    gt_mmanager_register_class_001c3cd4(manager, (GT_PTR32(GtAdhocObject) *) &cls);
    gt_holder_release(&cls);
    gt_holder_release(&manager);
}
