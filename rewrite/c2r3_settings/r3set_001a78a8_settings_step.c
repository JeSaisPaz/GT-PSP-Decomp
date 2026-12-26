/* GT PSP EBOOT 0x001a78a8 - run the settings step when allowed, ready, clearing the flag. */
#include "c2r3_settings.h"

u32 r3set_001a78a8_settings_step(R3SettingsOwner *owner)
{
    R3SettingsSlot slot;
    R3Settings *object;
    s32 allowed;

    r3_settings_open_001a6658(&slot, owner);
    object = GT_LOAD_P(R3Settings, slot.object_00);
    if (object == 0)
        r3_settings_assert_00257b7c(r3_settings_message_004a10ac);
    allowed = r3_settings_allowed_001a317c(object);
    if (allowed)
        allowed = r3_settings_ready_001a3120(object);
    if (allowed) {
        owner->clear_flag_6c = 0;
        r3_settings_apply_001a3f7c(object, owner);
    }
    return r3_settings_release_002579ec(&slot);
}
