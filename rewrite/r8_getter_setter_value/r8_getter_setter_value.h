#ifndef R8_GETTER_SETTER_VALUE_H
#define R8_GETTER_SETTER_VALUE_H

#include "../include/gt_types.h"

typedef struct R8GsvFnWord { u32 raw; } R8GsvFnWord;
typedef struct R8GsvObject { GT_PTR32(const u8) vtable; } __attribute__((packed)) R8GsvObject;
typedef struct R8GsvBaseBox { GT_PTR32(R8GsvObject) object; } R8GsvBaseBox;
typedef struct R8GsvSelf40 {
    u8 pad0[0x14];
    u32 getter_function;
    u32 getter_adjust;
    u8 pad1c[8];
    u32 setter_function;
    u32 setter_adjust;
} R8GsvSelf40;
typedef struct R8GsvSelf32 {
    u8 pad0[0x14];
    u32 getter_function;
    u32 getter_adjust;
    u32 setter_function;
    u32 setter_adjust;
} R8GsvSelf32;
_Static_assert(sizeof(R8GsvSelf40) == 0x2c, "R8GsvSelf40 size");
_Static_assert(sizeof(R8GsvSelf32) == 0x24, "R8GsvSelf32 size");
typedef R8GsvObject *(*R8GsvGetterFn)(R8GsvObject *object, R8GsvObject *base, u32 field, u32 tagged);
typedef void (*R8GsvSetterFn)(R8GsvObject *object, u32 value);
typedef struct R8GsvGetterSlot { GT_FNPTR32(R8GsvGetterFn) fn; } __attribute__((packed)) R8GsvGetterSlot;
typedef struct R8GsvSetterSlot { GT_FNPTR32(R8GsvSetterFn) fn; } __attribute__((packed)) R8GsvSetterSlot;

extern u32 r8_gsv_convert_00388590(u32 value);
extern u32 r8_gsv_convert_003e5068(u32 value);
extern u32 r8_gsv_convert_003efbf8(u32 value);

void r8_getter_setter_value_003e7334(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003e75e0(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003ee3a8(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003eea78(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003ef67c(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003efd60(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003f01d0(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003f2664(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003f2910(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003f7ee4(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003f886c(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003f9a8c(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003fb398(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003fc364(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_003ffe9c(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_004001dc(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_0040167c(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_00401bcc(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_00403970(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_00406460(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_0040670c(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_00407c20(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_0040b1d8(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_004110ec(R8GsvSelf32 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_0041130c(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_004198c4(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_0041a858(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_00428f48(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);
void r8_getter_setter_value_00433144(R8GsvSelf40 *self, const R8GsvBaseBox *base_holder, u32 incoming);

#endif
