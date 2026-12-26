/* GT PSP EBOOT Range 1b - scene host wrappers over SceneTexSet methods. */
#ifndef GT_R1B_SCENE_H
#define GT_R1B_SCENE_H
#include "../r1b_leaves/r1b_leaves.h"

/* Wrapper receiver: +0x4 points to a container with a SceneTexSet object
 * embedded at +0x4238 (evidence: 0x65D04..0x65F64 forward field_4+0x4238). */
typedef struct R1bSceneBlock {
    u8 pad_0000[0x4238];
    SceneTexSet scene;                 /* +0x4238 */
} R1bSceneBlock;
typedef struct R1bSceneHost {
    u8 pad_00[4];
    GT_PTR32(R1bSceneBlock) block;              /* +0x04 */
} R1bSceneHost;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R1bSceneHost, block) == 0x04, "R1bSceneHost block");
_Static_assert(offsetof(R1bSceneBlock, scene) == 0x4238, "R1bSceneBlock scene");
#endif

/* SceneTexSet field setters already present as EBOOT functions; their v0 is
 * the SceneTexSetData pointer (lw v0,4(a0)). */
SceneTexSetData *ext_00066f24(SceneTexSet *self, u32 value);
SceneTexSetData *ext_00066f3c(SceneTexSet *self, u32 value);
SceneTexSetData *ext_00067074(SceneTexSet *self, u32 value);
SceneTexSetData *ext_00067098(SceneTexSet *self, u32 value);

#define scene_host_set_field_34 FUN_00065d04
#define scene_host_set_field_6c FUN_00065d10
#define scene_host_set_field_44 FUN_00065d1c
#define scene_host_set_field_7c FUN_00065d28
#define scene_host_field_48_nonzero FUN_00065e84
#define scene_host_field_50_at FUN_00065ec0
#define scene_host_field_58_at FUN_00065ecc
#define scene_host_set_pair_74 FUN_00065ef0
#define scene_host_set_halfword_330 FUN_00065f64

SceneTexSetData *scene_host_set_field_34(R1bSceneHost *self, u32 value);
SceneTexSetData *scene_host_set_field_6c(R1bSceneHost *self, u32 value);
SceneTexSetData *scene_host_set_field_44(R1bSceneHost *self, u32 value);
SceneTexSetData *scene_host_set_field_7c(R1bSceneHost *self, u32 value);
u32 scene_host_field_48_nonzero(R1bSceneHost *self, u32 index);
u32 scene_host_field_50_at(R1bSceneHost *self, u32 index);
u32 scene_host_field_58_at(R1bSceneHost *self, u32 index);
u32 scene_host_set_pair_74(R1bSceneHost *self, const R1bPair8 *pair);
SceneTexSetData *scene_host_set_halfword_330(R1bSceneHost *self, u32 index, u32 value_word);

#endif
