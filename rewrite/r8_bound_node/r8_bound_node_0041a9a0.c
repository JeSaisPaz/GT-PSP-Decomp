/* GT PSP EBOOT 0x0041a9a0 - r8_bound_node_0041a9a0 */
#include "r8_bound_node.h"

u32 r8_bound_node_0041a9a0(R8BnOwner *owner, const char *name, const R8BnPair *first, const R8BnPair *second, const R8BnPair *third)
{
    R8BnHolder holder;
    R8BnObject *wrapped GT_SLOT_INIT;
    R8BnObject *object GT_SLOT_INIT;
    R8BnPair first_copy = *first;
    R8BnPair second_copy = *second;
    R8BnPair third_copy = *third;
    r8_bn_string_ctor_00265b3c(&holder, name);
    object = r8_bn_alloc_00257c20(0x2cu, 4u);
    r8_bn_base_00294220(object, &holder);
    GT_STORE_P(object->vtable , r8_bn_vt_004ce2d0);
    GT_STORE_P(object->first_function , GT_LOAD_P(const void, first_copy.function));
    object->first_adjust = first_copy.adjust;
    GT_STORE_P(object->second_function , GT_LOAD_P(const void, second_copy.function));
    object->second_adjust = second_copy.adjust;
    GT_STORE_P(object->third_function , GT_LOAD_P(const void, third_copy.function));
    object->third_adjust = third_copy.adjust;
    r8_bn_string_dtor_00265d68(&holder);
    r8_bn_wrap_00259414((GT_PTR32(R8BnObject) *) &wrapped, (GT_PTR32(R8BnObject) *) &object);
    r8_bn_add_002785c8(owner, (GT_PTR32(R8BnObject) *) &wrapped);
    return r8_bn_release_002579ec((GT_PTR32(R8BnObject) *) &wrapped);
}
