#ifndef R8_PAIR_CALL_D_H
#define R8_PAIR_CALL_D_H

#include "../include/gt_types.h"

typedef struct R8PcdPair { u32 first, second; } R8PcdPair;
typedef struct R8PcdVtbl { u32 slot[1]; } R8PcdVtbl;
typedef struct R8PcdOwner { GT_PTR32(const R8PcdVtbl) vtbl; } R8PcdOwner;
_Static_assert(sizeof(R8PcdPair) == 8, "R8PcdPair size");
#ifdef __mips__
_Static_assert(sizeof(R8PcdOwner) == 4, "R8PcdOwner size");
#endif
extern const R8PcdVtbl r8_pcd_vtbl_0047724c[];

extern const R8PcdPair r8_pcd_static_004878ac;
extern const R8PcdPair r8_pcd_static_004886cc;
extern const R8PcdPair r8_pcd_static_004889b0;
extern const R8PcdPair r8_pcd_static_00488aa0;
extern const R8PcdPair r8_pcd_static_00488dd0;
extern const R8PcdPair r8_pcd_static_00489c98;
extern const R8PcdPair r8_pcd_static_00489f5c;
extern const R8PcdPair r8_pcd_static_00489f64;
extern const R8PcdPair r8_pcd_static_00489f6c;
extern void r8_pcd_callee_003e66b8(R8PcdOwner *owner, const char *name, const R8PcdPair *first, const R8PcdPair *second, const void *t0, u32 t1, u32 t2, u32 t3);
extern void r8_pcd_callee_003f3e0c(R8PcdOwner *owner, const char *name, const R8PcdPair *first, const R8PcdPair *second, const void *t0, u32 t1, u32 t2, u32 t3);
extern void r8_pcd_callee_003fa330(R8PcdOwner *owner, const char *name, const R8PcdPair *first, const R8PcdPair *second, const void *t0, u32 t1, u32 t2, u32 t3);
extern void r8_pcd_callee_003fb920(R8PcdOwner *owner, const char *name, const R8PcdPair *first, const R8PcdPair *second, const void *t0, u32 t1, u32 t2, u32 t3);
extern void r8_pcd_callee_003ff234(R8PcdOwner *owner, const char *name, const R8PcdPair *first, const R8PcdPair *second, const void *t0, u32 t1, u32 t2, u32 t3);
extern void r8_pcd_callee_0040c7d4(R8PcdOwner *owner, const char *name, const R8PcdPair *first, const R8PcdPair *second, const void *t0, u32 t1, u32 t2, u32 t3);
extern void r8_pcd_callee_00410234(R8PcdOwner *owner, const char *name, const R8PcdPair *first, const R8PcdPair *second, const void *t0, u32 t1, u32 t2, u32 t3);
extern void r8_pcd_callee_00410388(R8PcdOwner *owner, const char *name, const R8PcdPair *first, const R8PcdPair *second, const void *t0, u32 t1, u32 t2, u32 t3);
extern void r8_pcd_callee_004104dc(R8PcdOwner *owner, const char *name, const R8PcdPair *first, const R8PcdPair *second, const void *t0, u32 t1, u32 t2, u32 t3);

void r8_pair_call_d_003e67c0(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra);
void r8_pair_call_d_003f3f14(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra);
void r8_pair_call_d_003fa438(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra);
void r8_pair_call_d_003fba28(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra);
void r8_pair_call_d_003ff33c(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra);
void r8_pair_call_d_0040c8dc(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra);
void r8_pair_call_d_0041033c(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra);
void r8_pair_call_d_00410490(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra);
void r8_pair_call_d_004105e4(R8PcdOwner *owner, const char *name, const R8PcdPair *source, const void *extra);

#endif
