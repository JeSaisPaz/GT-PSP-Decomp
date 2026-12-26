#ifndef R8_GETTER_SETTER_ARGS_H
#define R8_GETTER_SETTER_ARGS_H

#include "../include/gt_types.h"

typedef struct R8GsaObject { GT_PTR32(const u8) vtable; } __attribute__((packed)) R8GsaObject;
typedef struct R8GsaBaseBox { GT_PTR32(R8GsaObject) object; } R8GsaBaseBox;
typedef struct R8GsaSelf {
    u8 pad0[0x14];
    u32 getter_function;
    u32 getter_adjust;
    u32 setter_function;
    u32 setter_adjust;
} R8GsaSelf;
_Static_assert(sizeof(R8GsaSelf) == 0x24, "R8GsaSelf size");
typedef R8GsaObject *(*R8GsaGetterFn)(R8GsaObject *object, u32 field, R8GsaObject *base, u32 third,
                                      u32 fourth, u32 tagged, u32 forwarded6, u32 forwarded7);
typedef void (*R8GsaSetterFn)(R8GsaObject *object, u32 first, u32 third, u32 fourth);
typedef struct R8GsaGetterSlot { GT_FNPTR32(R8GsaGetterFn) fn; } __attribute__((packed)) R8GsaGetterSlot;
typedef struct R8GsaSetterSlot { GT_FNPTR32(R8GsaSetterFn) fn; } __attribute__((packed)) R8GsaSetterSlot;
static inline R8GsaObject *r8_gsa_adjust(R8GsaObject *object, u32 adjust)
{
    return (R8GsaObject *)((u8 *)object + (u32)((s32)adjust >> 1));
}
static inline R8GsaGetterFn r8_gsa_getter(R8GsaObject *object, u32 field, u32 adjust)
{
    if ((adjust & 1u) != 0u)
        return GT_LOAD_FN(R8GsaGetterFn, ((const R8GsaGetterSlot *)((const u8 *)GT_LOAD_P(const u8, object->vtable) + field))->fn);
    { union { u32 word; GT_FNPTR32(R8GsaGetterFn) fn; } u; u.word = field; return GT_LOAD_FN(R8GsaGetterFn, u.fn); }
}
static inline R8GsaSetterFn r8_gsa_setter(R8GsaObject *object, u32 field, u32 adjust)
{
    if ((adjust & 1u) != 0u)
        return GT_LOAD_FN(R8GsaSetterFn, ((const R8GsaSetterSlot *)((const u8 *)GT_LOAD_P(const u8, object->vtable) + field))->fn);
    { union { u32 word; GT_FNPTR32(R8GsaSetterFn) fn; } u; u.word = field; return GT_LOAD_FN(R8GsaSetterFn, u.fn); }
}

void r8_getter_setter_args_00420248(R8GsaSelf *self, u32 first, const R8GsaBaseBox *base_holder, u32 third, u32 fourth, u32 unused5, u32 forwarded6, u32 forwarded7);
void r8_getter_setter_args_00420620(R8GsaSelf *self, u32 first, const R8GsaBaseBox *base_holder, u32 third, u32 fourth, u32 unused5, u32 forwarded6, u32 forwarded7);
void r8_getter_setter_args_00425904(R8GsaSelf *self, u32 first, const R8GsaBaseBox *base_holder, u32 third, u32 fourth, u32 unused5, u32 forwarded6, u32 forwarded7);
void r8_getter_setter_args_004260c0(R8GsaSelf *self, u32 first, const R8GsaBaseBox *base_holder, u32 third, u32 fourth, u32 unused5, u32 forwarded6, u32 forwarded7);
void r8_getter_setter_args_004265e4(R8GsaSelf *self, u32 first, const R8GsaBaseBox *base_holder, u32 third, u32 fourth, u32 unused5, u32 forwarded6, u32 forwarded7);
void r8_getter_setter_args_00428bc4(R8GsaSelf *self, u32 first, const R8GsaBaseBox *base_holder, u32 third, u32 fourth, u32 unused5, u32 forwarded6, u32 forwarded7);
void r8_getter_setter_args_0042957c(R8GsaSelf *self, u32 first, const R8GsaBaseBox *base_holder, u32 third, u32 fourth, u32 unused5, u32 forwarded6, u32 forwarded7);
void r8_getter_setter_args_0042998c(R8GsaSelf *self, u32 first, const R8GsaBaseBox *base_holder, u32 third, u32 fourth, u32 unused5, u32 forwarded6, u32 forwarded7);

#endif
