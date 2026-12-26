/* Gran Turismo PSP EBOOT - Range 1 render-face rewrites. */
#ifndef GT_R1_RENDER_H
#define GT_R1_RENDER_H
#include "../r1_core/r1_common.h"

/* Adhoc registration slots (EBOOT .bss addresses live behind these externs). */
extern GT_PTR32(GtAdhocClass) r1_render_adhoc_mrendercontrol_slot_004de940;
extern GT_PTR32(GtAdhocClass) r1_render_adhoc_mrendercontrolface_slot_004de95c;
extern GT_PTR32(GtAdhocClass) r1_render_adhoc_mspectatordisplayface_slot_004de978;
extern GT_PTR32(GtAdhocClass) r1_render_adhoc_mracedisplayface_slot_004de9e8;

/* Static Adhoc class registration callbacks. */
GtAdhocClass *adhoc_mrendercontrol(void);
GtAdhocClass *adhoc_mrendercontrolface(void);
GtAdhocClass *adhoc_mspectatordisplayface(void);
GtAdhocClass *adhoc_mracedisplayface(void);

/* Scene-face object with a subobject at +0x30 and a word at +0x200. */
typedef struct GtRenderSceneObject {
    GtObjectPrefix header;      /* +0x00 */
    u8 reserved_14[0x14];       /* +0x14 */
    u32 field_28;               /* +0x28 */
    u8 pad_2c[4];               /* +0x2c */
    u8 subobject_30[0x1d0];     /* +0x30 */
    u32 field_200;              /* +0x200 */
} GtRenderSceneObject;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(offsetof(GtRenderSceneObject, field_28) == 0x28, "field_28");
_Static_assert(offsetof(GtRenderSceneObject, subobject_30) == 0x30, "subobject_30");
_Static_assert(offsetof(GtRenderSceneObject, field_200) == 0x200, "field_200");
#endif

void fn_str_scene_script_caller(GtRenderSceneObject *self, u32 value);
u32 msceneface_execcomma_callee(GtRenderSceneObject *self, u32 *value);
u32 msceneface_loadcomma_callee(GtRenderSceneObject *self, u32 *value);
void msceneface_setprevie_callee(GtRenderSceneObject *self, u32 *value);
u32 mspectatordisplayfac_callee_6d24(GtObjectPrefix *self, void *argument);

/* Spectator state cleared by 0x00006a94: byte at +8 and four words at +0x0c. */
typedef struct GtSpectatorState {
    u8 reserved_00[8];      /* +0x00 */
    u8 flag_08;             /* +0x08 */
    u8 pad_09[3];           /* +0x09 */
    u32 slots[4];           /* +0x0c */
} GtSpectatorState;

/* Tracked object slot for 0x00006a54 / 0x00009b8c. */
typedef struct GtRenderWatch {
    u32 target;             /* +0x00 */
    u32 count;              /* +0x04 */
    u8 flag;                /* +0x08 */
    u8 pad_09[3];           /* +0x09 */
} GtRenderWatch;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(offsetof(GtSpectatorState, slots) == 0x0c, "slots");
_Static_assert(sizeof(GtSpectatorState) == 0x1c, "GtSpectatorState size");
_Static_assert(offsetof(GtRenderWatch, flag) == 0x08, "flag");
_Static_assert(sizeof(GtRenderWatch) == 12, "GtRenderWatch size");
#endif

void mspectatordisplayfac_callee_6a94(GtSpectatorState *state);
void mspectatordisplayfac_callee(GtRenderWatch *slot, u32 target);
void fn_str_mracedisplayf_callee(GtRenderWatch *slot, u32 target);

#endif
