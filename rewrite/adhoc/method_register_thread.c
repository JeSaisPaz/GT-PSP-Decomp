/* GT PSP EBOOT 0x0025e010 - register the Thread class methods. */
#include "adhoc.h"

u32 adhoc_method_register_thread(GtAdhocClassInfo *cls)
{
    GtAdhocString *name GT_SLOT_INIT;
    GtAdhocObject *instance;
    u8 alloc_tmp[16];

    name = 0;
    gt_string_from_cstr(&name, s_Thread_004ac33c, alloc_tmp);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_set_name, GT_LOAD_P(const GtAdhocValueVtbl, cls->vtbl)->set_name)(cls, (GT_PTR32(GtAdhocString) *) &name);
    gt_string_drop_cow(name, alloc_tmp);
    instance = (GtAdhocObject *)gt_thread_global_00272a94();
    if (instance != 0)
        gt_obj_retain_weak(instance);
    if (GT_LOAD_P(GtAdhocObject, cls->instance) != 0)
        gt_obj_release_weak(GT_LOAD_P(GtAdhocObject, cls->instance));
    GT_STORE_P(cls->instance , instance);
    gt_class_register_fn_0038450c(cls, gt_data_004f2f14, gt_fn_0025eb08);
    gt_class_register_property_00386004(cls, gt_data_004f2f24, gt_fn_00260340);
    gt_class_register_property_00386004(cls, gt_data_004f2f34, gt_fn_00260198);
    gt_class_register_getter_0038951c(cls, s_is_alive_004ac344, gt_fn_0025de58, 0);
    native_register_method_direct(cls, s_resume_004ac350, gt_fn_00260198);
    return native_register_method_direct(cls, s_wrap_004ac358, gt_fn_002602c8);
}
