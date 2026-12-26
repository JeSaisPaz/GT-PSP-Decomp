#ifndef R8_DESTROY_RANGE_H
#define R8_DESTROY_RANGE_H

#include "../include/gt_types.h"

typedef struct R8DrElement4 { u32 value; } R8DrElement4;
typedef struct R8DrElement16 { u32 words[4]; } R8DrElement16;
#ifdef __mips__
_Static_assert(sizeof(R8DrElement4) == 4, "R8DrElement4 size");
_Static_assert(sizeof(R8DrElement16) == 16, "R8DrElement16 size");
#endif
extern void r8_dr_target_002579ec(R8DrElement4 *element);
extern void r8_dr_target_001f5b74(R8DrElement16 *element);
extern void r8_dr_target_00265d68(R8DrElement4 *element);

void r8_destroy_range_003fe6b8(R8DrElement4 *first, R8DrElement4 *last);
void r8_destroy_range_0040e284(R8DrElement16 *first, R8DrElement16 *last);
void r8_destroy_range_00416b38(R8DrElement4 *first, R8DrElement4 *last);
void r8_destroy_range_00420f98(R8DrElement4 *first, R8DrElement4 *last);
void r8_destroy_range_00426d88(R8DrElement4 *first, R8DrElement4 *last);
void r8_destroy_range_00431154(R8DrElement4 *first, R8DrElement4 *last);
void r8_destroy_range_00437b10(R8DrElement4 *first, R8DrElement4 *last);

#endif
