/* GT PSP EBOOT 0x003f9a8c - r8_getter_setter_value_003f9a8c */
#include "r8_getter_setter_value.h"

void r8_getter_setter_value_003f9a8c(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming)
{
    R8GsvObject *base = GT_LOAD_P(R8GsvObject, base_holder->object);
    u32 getter_tagged = self->getter_adjust;
    u32 getter_field = self->getter_function;
    R8GsvObject *getter_object = (R8GsvObject *)((u8 *)base + (u32)((s32)getter_tagged >> 1));
    R8GsvGetterFn getter;
    R8GsvObject *result;
    u32 setter_tagged, setter_field, converted;
    R8GsvObject *setter_object;
    R8GsvSetterFn setter;
    if ((getter_tagged & 1u) != 0u) {
        const R8GsvGetterSlot *slot = (const R8GsvGetterSlot *)((const u8 *)GT_LOAD_P(const u8, getter_object->vtable) + getter_field);
        getter = GT_LOAD_FN(R8GsvGetterFn, slot->fn);
    } else {
        union { u32 word; GT_FNPTR32(R8GsvGetterFn) fn; } u;
        u.word = getter_field;
        getter = GT_LOAD_FN(R8GsvGetterFn, u.fn);
    }
    result = getter(getter_object, base, getter_field, getter_tagged);
    setter_tagged = self->setter_adjust;
    setter_field = self->setter_function;
    setter_object = (R8GsvObject *)((u8 *)result + (u32)((s32)setter_tagged >> 1));
    if ((setter_tagged & 1u) != 0u) {
        const R8GsvSetterSlot *slot = (const R8GsvSetterSlot *)((const u8 *)GT_LOAD_P(const u8, setter_object->vtable) + setter_field);
        setter = GT_LOAD_FN(R8GsvSetterFn, slot->fn);
    } else {
        union { u32 word; GT_FNPTR32(R8GsvSetterFn) fn; } u;
        u.word = setter_field;
        setter = GT_LOAD_FN(R8GsvSetterFn, u.fn);
    }
    converted = r8_gsv_convert_00388590(incoming);
    setter(setter_object, converted);
}
