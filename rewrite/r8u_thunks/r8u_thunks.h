#ifndef R8U_THUNKS_H
#define R8U_THUNKS_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef void (*R8uCallback)(void);
extern void r8u_target_0031bd24(u32 * first, u32 second);
void r8u_thunk_00438040(u32 * first, u32 second);
extern u32 * r8u_target_00440884(void);
u32 * r8u_thunk_004408f8(void);
extern u32 * r8u_target_00440a58(void);
u32 * r8u_thunk_00440b50(void);
extern u32 * r8u_target_00440cd8(void);
u32 * r8u_thunk_00440e58(void);
extern u32 * r8u_target_004414d0(void);
u32 * r8u_thunk_004416d8(void);
extern void r8u_target_0044c034(u32 first, u32 second, u32 third, R8uCallback fourth);
void r8u_thunk_0044c1d8(u32 first, u32 second, u32 third, R8uCallback fourth);

#endif
