#pragma once

#define B_ASIN_FIRST_INTERVAL_SIZE       0x8000
#define B_ATAN_HIGH_FRACTION_MASK        0x3fff
#define B_ATAN_HIGH_TABLE_LIMIT          0x200000
#define B_ATAN_LOW_FRACTION_MASK         0x7ff
#define B_ATAN_LOW_TABLE_LIMIT           0x40000
#define B_ATAN_SATURATION_ANGLE          0x3fff
#define B_ATAN_TAIL_END_ANGLE            0x3fd7
#define B_ATAN_TAIL_LIMIT                0x1000000
#define B_ATAN_TAIL_START_ANGLE          0x3eba
#define B_FIXED_MAX_POSITIVE             0x7fffffff
#define B_FIXED_SIGN_BIT                 0x80000000u
#define B_TRIG_TABLE_FRACTION_MASK       0x7Fu

#define CONVEX_HULL_STACK_ALIGNMENT_BIAS 0x22u

#define SIM_RANDOM_SAMPLE_MASK           0xFFFF
#define SIM_RANDOM_SAMPLE_MASK_UINT      0xFFFFu
#define SIM_RANDOM_STATE_MASK            0xFFFFu

#define STRING_HASH32_INITIAL_MIX        0x9E3779B9u
#define STRING_HASH64_INITIAL_MIX        0x9e3779b97f4a7c13ui64
#define STRING_HASH64_SEED               0xabcdef0011223344ui64
