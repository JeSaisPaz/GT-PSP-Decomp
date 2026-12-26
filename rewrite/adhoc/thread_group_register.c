/* GT PSP EBOOT 0x0025d310 - register the ThreadGroup class methods. */
#include "adhoc.h"

u32 adhoc_thread_group_get_current(GtAdhocClassInfo *cls)
{
    GtAdhocString *name GT_SLOT_INIT;
    GtAdhocObject *instance;
    u8 alloc_tmp[16];

    name = 0;
    gt_string_from_cstr(&name, s_ThreadGroup_004ac1f0, alloc_tmp);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_set_name, GT_LOAD_P(const GtAdhocValueVtbl, cls->vtbl)->set_name)(cls, (GT_PTR32(GtAdhocString) *) &name);
    gt_string_drop_cow(name, alloc_tmp);
    instance = (GtAdhocObject *)gt_thread_global_00272a94();
    if (instance != 0)
        gt_obj_retain_weak(instance);
    if (GT_LOAD_P(GtAdhocObject, cls->instance) != 0)
        gt_obj_release_weak(GT_LOAD_P(GtAdhocObject, cls->instance));
    GT_STORE_P(cls->instance , instance);
    gt_class_register_fn_0038450c(cls, gt_data_004f2f14, gt_fn_0025cf70);
    native_register_method_direct(cls, s_getCurrent_004ac1fc, gt_fn_0025cfb0);
    native_register_method_direct(cls, s_append_004ac208, gt_fn_0025d4a8);
    return native_register_method_direct(cls, s_run_004ac210, gt_fn_0025d1c0);
}
