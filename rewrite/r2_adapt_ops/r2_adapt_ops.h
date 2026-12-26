/* GT PSP EBOOT manually adapted Range 2 operations (0x0a1cc0..0x0effff). */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef R2_ADAPT_OPS_H
#define R2_ADAPT_OPS_H

#include "../include/gt_types.h"


typedef struct R2Vec3 {
    float x_0;
    float y_4;
    float z_8;
} R2Vec3;
_Static_assert(offsetof(R2Vec3, x_0) == 0, "R2Vec3 x_0");
_Static_assert(offsetof(R2Vec3, y_4) == 4, "R2Vec3 y_4");
_Static_assert(offsetof(R2Vec3, z_8) == 8, "R2Vec3 z_8");
_Static_assert(sizeof(R2Vec3) == 12, "R2Vec3 size");

typedef struct R2CarDataRef R2CarDataRef;
typedef struct R2CarParamHandle {
    GT_PTR32(R2CarDataRef) data;
} R2CarParamHandle;
struct __attribute__((packed)) R2CarDataRef {
    u8 pad_0[0x4c8];
    GT_PTR32(u8) spec;
};
_Static_assert(offsetof(R2CarParamHandle, data) == 0, "R2CarParamHandle data");
_Static_assert(offsetof(R2CarDataRef, spec) == 0x4c8, "R2CarDataRef spec");
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R2CarParamHandle) == 4, "R2CarParamHandle size");
#endif

extern u32 r2_data_004e2de0;
extern u32 r2_data_004df0d4[];
extern void r2_ext_00140aac(u8 *object, void *, void *, void *, void *, void *);
extern void r2_ext_000c3844(u32 *self, u32 source);

float r2_clamp_turn_000a80c4(float angle);
void r2_clamp_point_000ef400(float radius, u32 unused, R2Vec3 *from, R2Vec3 *to);
void r2_store_mode_000c57a4(u32 unused_a, u32 unused_b, u32 value);
void r2_call_tiretread_holder_000c3908(u32 unused_self, u32 source);
void r2_notify_end_info_000a1cc0(R2CarParamHandle *handle, void *object2, void *object3, void *object4, void *object5, void *object6);

#endif
