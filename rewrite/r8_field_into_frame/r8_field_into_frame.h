#ifndef R8_FIELD_INTO_FRAME_H
#define R8_FIELD_INTO_FRAME_H

#include "../include/gt_types.h"

typedef struct R8FifTargetObj { GT_PTR32(const void) reserved; } R8FifTargetObj;
#ifdef __mips__
_Static_assert(sizeof(R8FifTargetObj) == 4, "R8FifTargetObj size");
#endif
typedef struct R8FifLeaf_0045d238 { u8 pad_inner[8]; u32 value; } R8FifLeaf_0045d238;
typedef struct R8FifMid_0045d238 { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d238) leaf; } R8FifMid_0045d238;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);
typedef struct R8FifLeaf_0045d274 { u8 pad_inner[20]; u32 value; } R8FifLeaf_0045d274;
typedef struct R8FifMid_0045d274 { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d274) leaf; } R8FifMid_0045d274;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);
typedef struct R8FifLeaf_0045d2b0 { u8 pad_inner[28]; u32 value; } R8FifLeaf_0045d2b0;
typedef struct R8FifMid_0045d2b0 { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d2b0) leaf; } R8FifMid_0045d2b0;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);
typedef struct R8FifLeaf_0045d2ec { u8 pad_inner[36]; u32 value; } R8FifLeaf_0045d2ec;
typedef struct R8FifMid_0045d2ec { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d2ec) leaf; } R8FifMid_0045d2ec;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);
typedef struct R8FifLeaf_0045d328 { u8 pad_inner[8]; u32 value; } R8FifLeaf_0045d328;
typedef struct R8FifMid_0045d328 { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d328) leaf; } R8FifMid_0045d328;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);
typedef struct R8FifLeaf_0045d364 { u8 pad_inner[20]; u32 value; } R8FifLeaf_0045d364;
typedef struct R8FifMid_0045d364 { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d364) leaf; } R8FifMid_0045d364;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);
typedef struct R8FifLeaf_0045d3a0 { u8 pad_inner[28]; u32 value; } R8FifLeaf_0045d3a0;
typedef struct R8FifMid_0045d3a0 { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d3a0) leaf; } R8FifMid_0045d3a0;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);
typedef struct R8FifLeaf_0045d3dc { u8 pad_inner[36]; u32 value; } R8FifLeaf_0045d3dc;
typedef struct R8FifMid_0045d3dc { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d3dc) leaf; } R8FifMid_0045d3dc;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);
typedef struct R8FifLeaf_0045d418 { u8 pad_inner[8]; u32 value; } R8FifLeaf_0045d418;
typedef struct R8FifMid_0045d418 { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d418) leaf; } R8FifMid_0045d418;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);
typedef struct R8FifLeaf_0045d454 { u8 pad_inner[20]; u32 value; } R8FifLeaf_0045d454;
typedef struct R8FifMid_0045d454 { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d454) leaf; } R8FifMid_0045d454;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);
typedef struct R8FifLeaf_0045d490 { u8 pad_inner[28]; u32 value; } R8FifLeaf_0045d490;
typedef struct R8FifMid_0045d490 { u8 pad_outer[8]; GT_PTR32(const R8FifLeaf_0045d490) leaf; } R8FifMid_0045d490;
extern void r8_fif_callee_00470a68(R8FifTargetObj *self, u32 value, void *scratch);

R8FifTargetObj *r8_field_into_frame_0045d238(R8FifTargetObj *self, const R8FifMid_0045d238 *mid);
R8FifTargetObj *r8_field_into_frame_0045d274(R8FifTargetObj *self, const R8FifMid_0045d274 *mid);
R8FifTargetObj *r8_field_into_frame_0045d2b0(R8FifTargetObj *self, const R8FifMid_0045d2b0 *mid);
R8FifTargetObj *r8_field_into_frame_0045d2ec(R8FifTargetObj *self, const R8FifMid_0045d2ec *mid);
R8FifTargetObj *r8_field_into_frame_0045d328(R8FifTargetObj *self, const R8FifMid_0045d328 *mid);
R8FifTargetObj *r8_field_into_frame_0045d364(R8FifTargetObj *self, const R8FifMid_0045d364 *mid);
R8FifTargetObj *r8_field_into_frame_0045d3a0(R8FifTargetObj *self, const R8FifMid_0045d3a0 *mid);
R8FifTargetObj *r8_field_into_frame_0045d3dc(R8FifTargetObj *self, const R8FifMid_0045d3dc *mid);
R8FifTargetObj *r8_field_into_frame_0045d418(R8FifTargetObj *self, const R8FifMid_0045d418 *mid);
R8FifTargetObj *r8_field_into_frame_0045d454(R8FifTargetObj *self, const R8FifMid_0045d454 *mid);
R8FifTargetObj *r8_field_into_frame_0045d490(R8FifTargetObj *self, const R8FifMid_0045d490 *mid);

#endif
