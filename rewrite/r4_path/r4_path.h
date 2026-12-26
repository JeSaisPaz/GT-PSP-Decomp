/*
 * GT PSP EBOOT (EU UCES01245 v2.00) - Range 4 path property wrappers.
 */
#ifndef GT_R4_PATH_H
#define GT_R4_PATH_H
#include "../r4_prop/r4_prop.h"
u32 r4_callee_003815e0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e0c14(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257ad8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002579ec(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001e8f44(u32 a0, u32 a1, u32 a2, u32 a3);
extern u8 r4_data_004f2ed8[];

#define R4PATH_LOOKUP ((u32)(uintptr_t)r4_data_004f2ed8)

static __inline__ __attribute__((unused)) void r4path_reset_value(u32 self, u32 offset, u32 local, u32 a2, u32 a3)
{
    u32 val;
    (void)r4_callee_001e0c14(local, R4PATH_LOOKUP, a2, a3);
    val = r4p_ld32a(local);
    if (self + offset != local)
        (void)r4_callee_00257ad8(self + offset, val, a2, a3);
    (void)r4_callee_002579ec(local, 0u, a2, a3);
}

static __inline__ __attribute__((unused)) void r4path_path_setter(u32 self, u32 path, u32 offset, u32 a2, u32 a3)
{
    u32 local = 0u;
    (void)r4_callee_003815e0(self + offset, path, a2, a3);
    r4path_reset_value(self, (offset + 0x20u) & 0xffffffffu, (u32)(uintptr_t)&local, a2, a3);
    r4p_st32a(self + 0x60u, r4p_ld32a(self + 0x60u) & ~0x80u);
}

static __inline__ __attribute__((unused)) void r4path_path_setter_t(void *self, void *path, u32 offset, void *a2, void *a3)
{
    r4path_path_setter((u32)(uintptr_t)self, (u32)(uintptr_t)path, offset, (u32)(uintptr_t)a2, (u32)(uintptr_t)a3);
}

void r4_path_setter_001eedc8(void *self, void *path, void *a2, void *a3);
void r4_path_setter_001eee30(void *self, void *path, void *a2, void *a3);
void r4_path_setter_001eee98(void *self, void *path, void *a2, void *a3);
void r4_path_setter_001eefd0(void *self, void *path, void *a2, void *a3);
void r4_path_setter_001ef038(void *self, void *path, void *a2, void *a3);
void r4_path_setter_001ef0a0(void *self, void *path, void *a2, void *a3);
void r4_path_to_setter_001f06e4(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_path_to_setter_001f08d0(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_path_to_setter_001f0a1c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_path_to_setter_001f0b68(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_path_to_setter_001f0f4c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_path_to_setter_001f1098(void *self, void *visitor, void *a2, void *a3, float fvalue5);

#endif
