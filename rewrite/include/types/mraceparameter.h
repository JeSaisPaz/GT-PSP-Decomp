/*
 * Shared MRaceParameter / RaceParameter class types (guest 32-bit layout,
 * 0xd07ec-0xd1da8). Owner: Race3 (race setup and rules).
 */
#ifndef GT_TYPES_MRACEPARAMETER_H
#define GT_TYPES_MRACEPARAMETER_H

#include "../gt_types.h"

typedef struct RaceParameter {
    u32 unk_00;                        /* +0x00 default 0x66000000 */
    u16 race_type;                     /* +0x04 be16 */
    u16 start_type;                    /* +0x06 be16 */
    u16 complete_type;                 /* +0x08 be16 (0 laps, 2 time/none) */
    u16 finish_type;                   /* +0x0A be16 */
    u16 race_limit_laps;               /* +0x0C be16 */
    u16 race_limit_minute;             /* +0x0E be16 */
    u32 time_to_start;                 /* +0x10 be32 (ms) */
    u32 time_to_finish;                /* +0x14 be32 (ms) */
    u16 over_entry_max;                /* +0x18 be16 */
    u16 racers_cap;                    /* +0x1A be16 (0x800 encoded means -?); default 4 */
    u32 class_id;                      /* +0x1C be32 */
    u32 unk_20;                        /* +0x20 be32 default -1 */
    u8 course_layout_no;               /* +0x24 */
    s8 lucky_slot_id;                  /* +0x25 default -1 */
    u8 unk_26;                         /* +0x26 */
    u8 unk_27;                         /* +0x27 */
    u32 unk_28;                        /* +0x28 be32 default -1 */
    u32 unk_2c;                        /* +0x2C be32 default -1 */
    u16 packet_timeout_interval;       /* +0x30 be16 */
    u16 packet_timeout_latency;        /* +0x32 be16 */
    u16 packet_timeout_lag;            /* +0x34 be16 */
    u16 racers_max;                    /* +0x36 be16 */
    u32 unk_38;                        /* +0x38 */
    u32 unk_3c;                        /* +0x3C */
    u16 grid_list[4];                  /* +0x40 be16, default 0xFFFF */
    s8 penalty_level;                  /* +0x48 */
    s8 auto_start_with_session;        /* +0x49 */
    s8 auto_end_session_with_finish;   /* +0x4A */
    s8 immediate_finish;               /* +0x4B */
    s8 online_on;                      /* +0x4C */
    s8 endless;                        /* +0x4D */
    u8 has_grid_list;                  /* +0x4E */
    s8 with_ghost;                     /* +0x4F */
    s8 grid_sort_type;                 /* +0x50 */
    s8 accumulation;                   /* +0x51 */
    s8 unk_52;                         /* +0x52 */
    s8 unk_53;                         /* +0x53 */
    s8 unk_54;                         /* +0x54 */
    s8 disable_collision;              /* +0x55 */
    s8 penalty_condition;              /* +0x56 */
    s8 academy_event;                  /* +0x57 */
    s8 delay_start_second[4];          /* +0x58 */
    u8 unk_5c[4];                      /* +0x5C */
    u8 use_launch_data;                /* +0x60 */
    u8 launch_speed[4];                /* +0x61 */
    u8 pad_65;                         /* +0x65 alignment */
    u16 launch_position[4];            /* +0x66 be16 */
    u8 boost_a[3];                     /* +0x6E values 0..2 */
    s8 rolling_player_grid;            /* +0x71 default -1 */
    u8 boost_b[3];                     /* +0x72 values 0..2 */
    u8 unk_75;                         /* +0x75 */
    u8 unk_76[4];                      /* +0x76 */
    u16 event_v[4];                    /* +0x7A be16 */
    u8 penalty_data[0x92];             /* +0x82..+0x113 embedded penalty block */
    u8 penalty_set;                    /* +0x114 */
    u8 pad_115;                        /* +0x115 */
    u8 tail_pad[2];                    /* +0x116..+0x117 (C struct alignment) */
} RaceParameter;

typedef struct RaceParameterHandle {
    GT_PTR32(RaceParameter) data;               /* +0x00 */
} RaceParameterHandle;

typedef struct MRaceParameter {
    u32 base_00[5];                    /* +0x00 script object base */
    GT_PTR32(RaceParameterHandle) handle;       /* +0x14 */
} MRaceParameter;

_Static_assert(sizeof(RaceParameter) == 0x118, "RaceParameter size");
_Static_assert(offsetof(RaceParameter, penalty_data) == 0x82, "penalty block");
_Static_assert(offsetof(RaceParameter, penalty_set) == 0x114, "penalty set flag");
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(RaceParameterHandle) == 4, "RaceParameterHandle size");
_Static_assert(sizeof(MRaceParameter) == 0x18, "MRaceParameter script object size");
_Static_assert(offsetof(MRaceParameter, handle) == 0x14, "MRaceParameter handle");
#endif

#endif /* GT_TYPES_MRACEPARAMETER_H */
