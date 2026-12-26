/* GT PSP EBOOT 0x00435670 - r8_make_native_method_00435670 */
#include "r8_make_native_method.h"

void r8_make_native_method_00435670(R8MnmOwner *owner, const char *name, const R8MnmPair *method, const R8MnmPair *data)
{
    R8MnmHolder holder;
    R8MnmObject *wrapped GT_SLOT_INIT;
    R8MnmObject *object GT_SLOT_INIT;
    R8MnmPair method_copy = *method;
    R8MnmPair data_copy = *data;
    r8_mnm_string_ctor_00265b3c(&holder, name);
    object = r8_mnm_alloc_00257c20(0x24u, 4u);
    r8_mnm_base_0027c214(object, &holder);
    GT_STORE_P(object->vtable , r8_mnm_vt_004d1848);
    GT_STORE_P(object->first_function , GT_LOAD_P(const void, method_copy.function));
    object->first_adjust = method_copy.adjust;
    GT_STORE_P(object->second_function , GT_LOAD_P(const void, data_copy.function));
    object->second_adjust = data_copy.adjust;
    r8_mnm_string_dtor_00265d68(&holder);
    r8_mnm_wrap_00259414((GT_PTR32(R8MnmObject) *) &wrapped, (GT_PTR32(R8MnmObject) *) &object);
    r8_mnm_add_002785c8(owner, (GT_PTR32(R8MnmObject) *) &wrapped);
    r8_mnm_release_002579ec((GT_PTR32(R8MnmObject) *) &wrapped);
    (void)r8_mnm_default_fn_003827ac;
}
