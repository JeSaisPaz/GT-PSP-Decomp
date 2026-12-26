#ifndef R8U_STREAM_WRAP_H
#define R8U_STREAM_WRAP_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uStreamObject {
    u8 pad0[4];
    GT_PTR32(u8) impl;
} __attribute__((packed)) R8uStreamObject;
#ifdef __mips__
_Static_assert(sizeof(R8uStreamObject) == 8, "R8uStreamObject size");
#endif
typedef struct R8uRefBox {
    GT_PTR32(u8) value;
} __attribute__((packed)) R8uRefBox;
#ifdef __mips__
_Static_assert(sizeof(R8uRefBox) == 4, "R8uRefBox size");
#endif

extern void r8u_value_op_0029eb88(R8uRefBox * self, u8 value);
R8uRefBox *r8u_stream_wrap_0042d4d8(R8uRefBox *self, u32 value_word);
extern void r8u_value_op_0029e06c(R8uRefBox * self, s32 value);
R8uRefBox *r8u_stream_wrap_0042d598(R8uRefBox *self, s32 value_word);
extern void r8u_stream_op_002a4f88(R8uStreamObject * self, void *);
R8uStreamObject *r8u_stream_wrap_0042d7cc(R8uStreamObject *self, void *object2);
extern void r8u_stream_op_002a5028(R8uStreamObject * self, void *);
R8uStreamObject *r8u_stream_wrap_0042d850(R8uStreamObject *self, void *object2);
extern void r8u_stream_op_002a50b8(R8uStreamObject * self, void *);
R8uStreamObject *r8u_stream_wrap_0042d8d0(R8uStreamObject *self, void *object2);
extern void r8u_stream_op_002a5158(R8uStreamObject * self, void *);
R8uStreamObject *r8u_stream_wrap_0042d954(R8uStreamObject *self, void *object2);
extern void r8u_stream_op_002a51f8(R8uStreamObject * self, void *);
R8uStreamObject *r8u_stream_wrap_0042d9d8(R8uStreamObject *self, void *object2);
extern void r8u_stream_op_002a5240(R8uStreamObject * self, u32);
R8uStreamObject *r8u_stream_wrap_0042da00(R8uStreamObject *self, u32 value2);
extern void r8u_stream_op_002a52d0(R8uStreamObject * self, u32);
R8uStreamObject *r8u_stream_wrap_0042da80(R8uStreamObject *self, u32 value2);
extern void r8u_stream_op_002a5360(R8uStreamObject * self, u16 value);
R8uStreamObject *r8u_stream_wrap_0042db00(R8uStreamObject *self, u16 value);
extern void r8u_stream_op_002a53f0(R8uStreamObject * self, s32 value);
R8uStreamObject *r8u_stream_wrap_0042db84(R8uStreamObject *self, s16 value);
extern void r8u_stream_op_002a5480(R8uStreamObject * self, u8 value);
R8uStreamObject *r8u_stream_wrap_0042dc08(R8uStreamObject *self, u8 value);
extern void r8u_stream_op_002a5510(R8uStreamObject * self, s32 value);
R8uStreamObject *r8u_stream_wrap_0042dc8c(R8uStreamObject *self, s8 value);
extern void r8u_stream_op_002a55a0(R8uStreamObject * self, u8 value);
R8uStreamObject *r8u_stream_wrap_0042dd10(R8uStreamObject *self, u8 value);
extern void r8u_stream_op_002a5b68(R8uStreamObject * self, void *);
R8uStreamObject *r8u_stream_wrap_0042ead4(R8uStreamObject *self, void *object2);
extern void r8u_stream_op_002a5d34(R8uStreamObject * self, void *);
R8uStreamObject *r8u_stream_wrap_0042ff1c(R8uStreamObject *self, void *object2);

#endif
