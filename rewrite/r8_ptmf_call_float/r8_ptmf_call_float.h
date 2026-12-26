#ifndef R8_PTMF_CALL_FLOAT_H
#define R8_PTMF_CALL_FLOAT_H

#include "../include/gt_types.h"

typedef struct R8PcallfObject { GT_PTR32(const u8) vtable; } __attribute__((packed)) R8PcallfObject;
typedef struct R8PcallfBaseBox { GT_PTR32(R8PcallfObject) object; } R8PcallfBaseBox;
typedef struct R8PcallfSelf24 {
    u8 pad0[0x14];
    u32 first_function;
    u32 first_adjust;
    u8 pad1c[8];
    u32 second_function;
    u32 second_adjust;
} R8PcallfSelf24;
typedef struct R8PcallfSelf1c {
    u8 pad0[0x14];
    u32 first_function;
    u32 first_adjust;
    u32 second_function;
    u32 second_adjust;
} R8PcallfSelf1c;
_Static_assert(sizeof(R8PcallfSelf24) == 0x2c, "R8PcallfSelf24 size");
_Static_assert(sizeof(R8PcallfSelf1c) == 0x24, "R8PcallfSelf1c size");
typedef R8PcallfObject *(*R8PcallfFirstFn)(R8PcallfObject *receiver, R8PcallfObject *base, u32 function, u32 adjust);
typedef void (*R8PcallfTailFn)(R8PcallfObject *receiver, float value);
typedef struct R8PcallfFirstSlot { GT_FNPTR32(R8PcallfFirstFn) fn; } __attribute__((packed)) R8PcallfFirstSlot;
typedef struct R8PcallfSecondSlot { GT_FNPTR32(R8PcallfTailFn) fn; } __attribute__((packed)) R8PcallfSecondSlot;
extern float r8_pcallf_convert_003885d4(u32 argument);

void r8_ptmf_call_float_003e708c(R8PcallfSelf24 *self, const R8PcallfBaseBox *holder, u32 argument);
void r8_ptmf_call_float_003ec2d4(R8PcallfSelf24 *self, const R8PcallfBaseBox *holder, u32 argument);
void r8_ptmf_call_float_003ee650(R8PcallfSelf24 *self, const R8PcallfBaseBox *holder, u32 argument);
void r8_ptmf_call_float_003f85c4(R8PcallfSelf24 *self, const R8PcallfBaseBox *holder, u32 argument);
void r8_ptmf_call_float_003fc610(R8PcallfSelf24 *self, const R8PcallfBaseBox *holder, u32 argument);
void r8_ptmf_call_float_003ffbf4(R8PcallfSelf24 *self, const R8PcallfBaseBox *holder, u32 argument);
void r8_ptmf_call_float_00401924(R8PcallfSelf24 *self, const R8PcallfBaseBox *holder, u32 argument);
void r8_ptmf_call_float_004061b8(R8PcallfSelf24 *self, const R8PcallfBaseBox *holder, u32 argument);
void r8_ptmf_call_float_00407a00(R8PcallfSelf1c *self, const R8PcallfBaseBox *holder, u32 argument);

#endif
