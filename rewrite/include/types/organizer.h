/*
 * Shared MOrganizer / Organizer class types (guest 32-bit layout,
 * 0x257a8-0x31???). Owner: Race3 (race setup and rules).
 */
#ifndef GT_TYPES_ORGANIZER_H
#define GT_TYPES_ORGANIZER_H

#include "../gt_types.h"
#include "mraceoperator.h"

/* One entry record in OrganizerData's entries[4] array (0x50 bytes each). */
typedef struct OrganizerEntry {
    u8 code[4];                        /* +0x00: 4-byte entry/country code */
    s8 driver_lookup[2];               /* +0x04: per-driver state bytes */
    char name[0x10];                   /* +0x06..+0x15: 16 bytes */
    u8 unk_16;                         /* +0x16 */
    u8 active;                         /* +0x17 */
    u8 is_host;                        /* +0x18 */
    u8 unk_19;                         /* +0x19 */
    u8 unk_1a;                         /* +0x1A */
    u8 unk_1b;                         /* +0x1B */
    u8 unk_1c;                         /* +0x1C */
    u8 unk_1d;                         /* +0x1D */
    u16 race_operator_slot;            /* +0x1E */
    u8 pad_20[4];                      /* +0x20..0x23 */
    s32 driver_index;                  /* +0x24 */
    s32 value_28;                      /* +0x28 */
    u32 value_2c;                      /* +0x2C */
    u8 pad_30[8];                      /* +0x30..0x37 */
    s32 value_38;                      /* +0x38 */
    s32 value_3c;                      /* +0x3C */
    s32 value_40;                      /* +0x40 */
    s32 value_44;                      /* +0x44 */
    s32 value_48;                      /* +0x48 */
    u8 pad_4c[4];                      /* +0x4C..0x4F */
} OrganizerEntry;

/* Entry-list object referenced by OrganizerData+0x5B4 (0x44 bytes). */
typedef struct OrganizerEntryList {
    u32 unk_00;                        /* +0x00 */
    GT_PTR32(void) slot_handle[4][2];           /* +0x04: [slot 0..3][0..1] */
    s8 selected_index[4];              /* +0x24 */
    u8 pad_28[4];                      /* +0x28..+0x2B */
    u32 used_mask;                     /* +0x2C: bit mask per slot */
    u8 pad_30[0x14];                   /* +0x30..+0x43 */
} OrganizerEntryList;

/* Race display object at OrganizerData+0x600 / +0x2238 (0x1C38 bytes each). */
typedef struct RaceDisplayData {
    u8 opaque[0x1C38];
} RaceDisplayData;

/* One per-car report record inside RaceDisplayData (guest size 0x14c). */
typedef struct RaceDisplayRecord {
    u8 opaque[0x14C];
} RaceDisplayRecord;

/* Active display state returned by the display helper (0x8F768). */
typedef struct RaceDisplayState {
    u8 unk_00[4];                      /* +0x0000 */
    s16 order_count;                   /* +0x0004 */
    s16 best_order_count;              /* +0x0006 */
    u8 unk_08[0x550];                  /* +0x0008..+0x0557 */
    s16 order_list[4];                 /* +0x0558 */
    s16 best_order_list[4];            /* +0x0560 */
    u8 unk_568[0x26D0 - 0x568];        /* +0x0568..+0x26CF */
} RaceDisplayState;

/* Vehicle pit-work request passed to 0x5CAD8 / 0xD2A50 (4 u16 values). */
typedef struct RacePitWorkRequest {
    u8 pad_00;                         /* +0x00 */
    u8 field_01;                       /* +0x01 */
    u8 field_02;                       /* +0x02 */
    u8 field_03;                       /* +0x03 */
    u16 field_04;                      /* +0x04 */
    u16 field_06;                      /* +0x06 */
} RacePitWorkRequest;
_Static_assert(sizeof(RacePitWorkRequest) == 8, "RacePitWorkRequest size");

/* Pause state embedded at OrganizerData+0x3F58 (0x28 bytes). */
typedef struct OrganizerPause {
    u8 pad_00[4];                      /* +0x00..+0x03 */
    u32 init_04;                       /* +0x04 */
    u32 init_08;                       /* +0x08 */
    u32 init_0c;                       /* +0x0C */
    u32 init_10;                       /* +0x10 */
    u8 pad_14[4];                      /* +0x14..+0x17 */
    u8 unavailable;                    /* +0x18 (OrganizerData+0x3F70) */
    u8 driver_disp;                    /* +0x19 (OrganizerData+0x3F71) */
    u8 pad_1a[2];                      /* +0x1A..+0x1B */
    u8 field_1c;                       /* +0x1C */
    u8 pad_1d[3];                      /* +0x1D..+0x1F */
    u8 field_20;                       /* +0x20 */
    u8 pad_21[3];                      /* +0x21..+0x23 */
    u8 field_24;                       /* +0x24 */
    u8 pad_25[3];                      /* +0x25..+0x27 */
} OrganizerPause;

/* Camera object embedded at OrganizerData+0x5CC (0x24 bytes); its address is
 * passed to camera accessors 0x8917840 / 0x8917870 / 0x8917F54. */
typedef struct OrganizerCamera {
    u8 opaque[0x24];
} OrganizerCamera;

/* Handler table embedded at OrganizerData+0x5BC (0x10 bytes): owner followed by
 * three callback slots installed by 0x5EC90 and updated by 0x92CC8. */
typedef struct OrganizerHandlerTable {
    GT_PTR32(struct OrganizerData) owner;       /* +0x00 */
    GT_PTR32(void) callback[3];                 /* +0x04, +0x08, +0x0C */
} OrganizerHandlerTable;

/* Race state/session object (0x788 bytes) at OrganizerData+0x5AC. Only the
 * fields read by organizer rules are named; layout assertions guard them. */
typedef struct RaceState {
    u8 pad_00[4];                      /* +0x000 */
    RaceParameterHandle race_parameter; /* +0x004 embedded handle */
    u32 pad_08;                        /* +0x008 */
    RaceParameterHandle back_race_parameter; /* +0x00C embedded handle */
    u8 pad_10[0x5AA];                  /* +0x010..+0x5B9 */
    u8 loop_session_mode;              /* +0x5BA */
    u8 pad_5bb;                        /* +0x5BB */
    u8 pad_5bc[2];                     /* +0x5BC..+0x5BD */
    u8 data_synchronize_at_start;      /* +0x5BE */
    u8 pad_5bf;                        /* +0x5BF */
    u8 pad_5c0[0x64];                  /* +0x5C0..+0x623 */
    u8 driver_name_disp;               /* +0x624: driver name display flag */
    u8 pad_625[0x13];                  /* +0x625..+0x637 */
    u32 scene_quality_flags;           /* +0x638 */
    u8 pad_63c[4];                     /* +0x63C..+0x63F */
    GT_PTR32(void) network_info;                /* +0x640 */
    u8 pad_644[4];                     /* +0x644..+0x647 */
    s32 sec_to_finish_all_ms;          /* +0x648: finish-all timer (ms) */
    u8 pad_64c[0x74];                  /* +0x64C..+0x6BF */
    u64 course_code;                   /* +0x6C0 */
    u8 pad_6c8[0xC0];                  /* +0x6C8..+0x787 */
} RaceState;

/* Per-entry timing data returned by the 0xDB13C helper (+0x7c fastest lap). */
typedef struct RaceStateEntryTiming {
    u8 pad_00[0x7c];                   /* +0x00..+0x7B */
    s32 fastest_lap_time;              /* +0x7C */
} RaceStateEntryTiming;

typedef void (*GtFn_OrganizerVtbl_slots_00)(void);
typedef void (*GtFn_OrganizerVtbl_start_game_object_loop)(struct OrganizerData *);
typedef struct OrganizerVtbl {
    GT_FNPTR32(GtFn_OrganizerVtbl_slots_00) slots_00[7];         /* +0x00..0x18 */
    GT_FNPTR32(GtFn_OrganizerVtbl_start_game_object_loop) start_game_object_loop; /* +0x1c */
} OrganizerVtbl;

/* Replay-buffer handle embedded at OrganizerData+0x3F80: first word is the
 * replay buffer object used by the 0x8d... helpers, followed by a spare word. */
typedef struct OrganizerReplayBuffer {
    GT_PTR32(void) storage;                     /* +0x00 */
    u32 pad_04;                        /* +0x04 */
} OrganizerReplayBuffer;

typedef struct OrganizerData {
    GT_PTR32(const OrganizerVtbl) vtbl;         /* +0x00 */
    u8 pad_04[0x54];                   /* +0x04..0x57 */
    GT_PTR32(void) self_58;                     /* +0x58 */
    u8 pad_5c[0x34];                   /* +0x5C..0x8F */
    GT_PTR32(void) update_fixed_90;             /* +0x90 */
    GT_PTR32(void) render_variable_94;          /* +0x94 */
    GT_PTR32(void) object_98;                   /* +0x98 */
    u8 rendering_race;                 /* +0x9C */
    u8 pad_9d[0x2CF];                  /* +0x9D..+0x36B */
    GT_PTR32(void) audio_36c;                   /* +0x36C */
    u8 pad_370[0x23C];                 /* +0x370..+0x5AB */
    GT_PTR32(RaceState) race_state;             /* +0x5AC */
    GT_PTR32(void) list_5b0;                    /* +0x5B0 (container) */
    GT_PTR32(OrganizerEntryList) entry_list;    /* +0x5B4 */
    GT_PTR32(void) object_5b8;                  /* +0x5B8 */
    OrganizerHandlerTable handlers;    /* +0x5BC..+0x5CB */
    OrganizerCamera camera;            /* +0x5CC..+0x5EF */
    GT_PTR32(void) object_5f0;                  /* +0x5F0 */
    GT_PTR32(void) object_5f4;                  /* +0x5F4 */
    GT_PTR32(void) object_5f8;                  /* +0x5F8 */
    GT_PTR32(void) object_5fc;                  /* +0x5FC */
    RaceDisplayData race_display[2];   /* +0x600..+0x3E6F: double-buffered display */
    u8 pad_3e70[8];                    /* +0x3E70..+0x3E77 */
    u32 display_half_3e78;             /* +0x3E78 */
    u8 pad_3e7c[8];                    /* +0x3E7C..+0x3E83 */
    s16 entry_pending_slot[4];         /* +0x3E84 */
    u8 entry_reset_flag[4];            /* +0x3E8C */
    u8 pad_3e90[8];                    /* +0x3E90..+0x3E97 */
    u8 entry_display_flag[0xB8];       /* +0x3E98: 8 records, first byte at i*0x18 */
    GT_PTR32(RaceOperatorData) race_operator;   /* +0x3F50 (race_operator_set_organizer stores data) */
    u8 pad_3f54[4];                    /* +0x3F54..+0x3F57 */
    OrganizerPause pause;              /* +0x3F58..0x3F7F */
    OrganizerReplayBuffer replay_buffer; /* +0x3F80: replay buffer handle */
    u8 game_condition[8];              /* +0x3F88: inline game-condition object */
    u8 gadget_condition[8];            /* +0x3F90: inline gadget-condition object */
    GT_PTR32(void) sound_target;                /* +0x3F98 */
    GT_PTR32(void) race_sound;                  /* +0x3F9C */
    u8 pad_3fa0[0x38];                 /* +0x3FA0..+0x3FD7 */
    u8 flags_3fd8[4];                  /* +0x3FD8..+0x3FDB */
    u8 pad_3fdc[0x40];                 /* +0x3FDC..+0x401B */
    u8 object_401c[0x104];             /* +0x401C..+0x411F */
    OrganizerEntry entries[4];         /* +0x4120..+0x425F */
    u8 pad_4260[0x344];                /* +0x4260..+0x45A3 */
    u8 course_gadget_45a4[0x34];       /* +0x45A4..+0x45D7 */
    GT_PTR32(void) session_ptr_45d8;            /* +0x45D8 */
    GT_PTR32(void) object_45dc;                 /* +0x45DC */
    u8 pad_45e0[0x50];                 /* +0x45E0..+0x462F */
    GT_PTR32(void) client_4630;                 /* +0x4630 */
    float sec_to_finish_all;           /* +0x4634 */
} OrganizerData;

struct GtHObject;

typedef struct OrganizerHandle {
    GT_PTR32(OrganizerData) data;               /* +0x00 */
    u32 unk_04;                        /* +0x04 */
    GT_PTR32(struct GtHObject) sound_context;   /* +0x08: GtHValue holder slot (sound context) */
    GT_PTR32(struct GtHObject) race_sound;      /* +0x0c: GtHValue holder slot (race sound) */
} OrganizerHandle;

typedef struct MOrganizer {
    u32 base_00[6];                    /* +0x00..0x17 */
    GT_PTR32(OrganizerHandle) handle;           /* +0x18 */
} MOrganizer;

_Static_assert(sizeof(OrganizerEntry) == 0x50, "OrganizerEntry size");
_Static_assert(offsetof(OrganizerEntry, driver_lookup) == 0x04, "entry driver lookup bytes");
_Static_assert(offsetof(OrganizerEntry, race_operator_slot) == 0x1E, "entry slot");
_Static_assert(offsetof(OrganizerEntry, driver_index) == 0x24, "entry driver index");
_Static_assert(sizeof(RaceDisplayData) == 0x1C38, "RaceDisplayData size");
_Static_assert(sizeof(RaceDisplayState) == 0x26D0, "RaceDisplayState size");
_Static_assert(sizeof(OrganizerPause) == 0x28, "OrganizerPause size");
_Static_assert(sizeof(OrganizerCamera) == 0x24, "OrganizerCamera size");
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(OrganizerVtbl, start_game_object_loop) == 0x1c, "OrganizerVtbl slot 1c");
_Static_assert(sizeof(OrganizerEntryList) == 0x44, "OrganizerEntryList size");
_Static_assert(sizeof(OrganizerHandlerTable) == 0x10, "OrganizerHandlerTable size");
_Static_assert(sizeof(RaceState) == 0x788, "RaceState size");
_Static_assert(sizeof(OrganizerData) == 0x4638, "OrganizerData size");
_Static_assert(offsetof(OrganizerData, race_state) == 0x5AC, "race_state");
_Static_assert(offsetof(OrganizerData, entry_list) == 0x5B4, "entry_list");
_Static_assert(offsetof(OrganizerData, handlers) == 0x5BC, "handlers");
_Static_assert(offsetof(OrganizerData, race_display) == 0x600, "race_display");
_Static_assert(offsetof(OrganizerData, race_operator) == 0x3F50, "race_operator");
_Static_assert(offsetof(OrganizerData, pause) == 0x3F58, "pause");
_Static_assert(offsetof(OrganizerData, pause.unavailable) == 0x3F70, "pause unavailable");
_Static_assert(offsetof(OrganizerData, pause.driver_disp) == 0x3F71, "pause driver disp");
_Static_assert(offsetof(OrganizerData, entries) == 0x4120, "entries");
_Static_assert(offsetof(OrganizerData, course_gadget_45a4) == 0x45A4, "gadget");
_Static_assert(offsetof(OrganizerData, session_ptr_45d8) == 0x45D8, "session");
_Static_assert(offsetof(OrganizerData, replay_buffer) == 0x3F80, "replay_buffer");
_Static_assert(offsetof(OrganizerData, sound_target) == 0x3F98, "sound_target");
_Static_assert(offsetof(OrganizerData, race_sound) == 0x3F9C, "race_sound");
_Static_assert(offsetof(RaceState, driver_name_disp) == 0x624, "driver_name_disp");
_Static_assert(offsetof(RaceState, sec_to_finish_all_ms) == 0x648, "sec_to_finish_all_ms");
_Static_assert(sizeof(OrganizerReplayBuffer) == 8, "OrganizerReplayBuffer size");
_Static_assert(sizeof(RaceDisplayRecord) == 0x14C, "RaceDisplayRecord size");
_Static_assert(offsetof(OrganizerHandle, sound_context) == 0x08, "OrganizerHandle sound slot");
_Static_assert(offsetof(OrganizerHandle, race_sound) == 0x0c, "OrganizerHandle race sound slot");
_Static_assert(sizeof(MOrganizer) == 0x1C, "MOrganizer script object size");
_Static_assert(offsetof(MOrganizer, handle) == 0x18, "MOrganizer handle");
#endif

#endif /* GT_TYPES_ORGANIZER_H */
