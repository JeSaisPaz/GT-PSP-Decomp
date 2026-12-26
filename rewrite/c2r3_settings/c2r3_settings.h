/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x001a777c..0x001a7954 - obtain the settings object, apply when allowed, and release the guard. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_SETTINGS_H
#define C2R3_SETTINGS_H
#include "../include/gt_types.h"

typedef struct R3Settings R3Settings;
typedef struct R3SettingsOwner {
    u8 pad_0000[0x6c];
    u8 clear_flag_6c;
} R3SettingsOwner;
typedef struct R3SettingsSlot { GT_PTR32(R3Settings) object_00; u8 pad_04[12]; } R3SettingsSlot;
_Static_assert(offsetof(R3SettingsOwner, clear_flag_6c) == 0x6c, "R3SettingsOwner clear_flag_6c");
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3SettingsSlot) == 16, "R3SettingsSlot size");
#endif
extern void r3_settings_open_001a6658(R3SettingsSlot *slot, R3SettingsOwner *owner);
extern s32 r3_settings_allowed_001a317c(R3Settings *settings);
extern s32 r3_settings_ready_001a3120(R3Settings *settings);
extern void r3_settings_assert_00257b7c(const char *message);
extern u32 r3_settings_release_002579ec(R3SettingsSlot *slot);
extern const char r3_settings_message_004a10ac[];
extern void r3_settings_apply_001a3a38(R3Settings *settings, R3SettingsOwner *owner);
u32 r3set_001a777c_settings_step(R3SettingsOwner *owner);
extern void r3_settings_apply_001a3f7c(R3Settings *settings, R3SettingsOwner *owner);
u32 r3set_001a78a8_settings_step(R3SettingsOwner *owner);
extern void r3_settings_apply_001a3e14(R3Settings *settings, R3SettingsOwner *owner);
u32 r3set_001a7954_settings_step(R3SettingsOwner *owner);

#endif
