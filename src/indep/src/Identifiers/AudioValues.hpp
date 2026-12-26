#pragma once

#define AUDIO_STREAM_MIN_BUFFER_FOR_16K_READ_BYTES 0x10000
#define AUDIO_STREAM_MIN_BUFFER_FOR_32K_READ_BYTES 0x18000
#define AUDIO_STREAM_MIN_BUFFER_FOR_4K_READ_BYTES  0x4000
#define AUDIO_STREAM_MIN_BUFFER_FOR_8K_READ_BYTES  0x8000
#define AUDIO_STREAM_READ_BLOCK_16K_BYTES          0x4000
#define AUDIO_STREAM_READ_BLOCK_2K_BYTES           0x800
#define AUDIO_STREAM_READ_BLOCK_32K_BYTES          0x8000
#define AUDIO_STREAM_READ_BLOCK_4K_BYTES           0x1000
#define AUDIO_STREAM_READ_BLOCK_8K_BYTES           0x2000

#define B_ANGLE_MAX_UINT                           0xFFFFu
#define B_ANGLE_THREE_QUARTER_TURN_UINT            0xc000u

#define CSIS_POOL_SLOT_BYTES                       0x88u

#define EAX_CAR_DEFAULT_ROTATION                   0x200

#define MIXER_CLEAR_SCALE_COUNT                    0x00ffffffu
#define MIXER_DOPPLER_SOUND_SPEED_MASK             0xffffu
#define MIXER_EQPWR_FRACTION_FILL                  0x3ff
#define MIXER_EQPWR_RATIO_MASK                     0x1e
#define MIXER_OUTPUT_SLOT_MASK                     0xffffu
#define MIXER_PITCH_CENTS_SIGN_BIT                 0x8000
#define MIXER_PITCH_CENTS_SIGN_EXTENSION           0xffff0000u
#define MIXER_Q15_LEADING_BIT                      0x4000
#define MIXER_ROLLOFF_DISTANCE_MASK                0x7fff
#define MIXER_SWING_MAGNITUDE_MASK                 0x7fff
#define MIXER_SWING_NEGATIVE_EXTENSION             0xffff0000u
#define MIXER_SWING_SIGN_BIT                       0x8000

#define SOUND_AZIMUTH_FRONT_LEFT                   0xE000
#define SOUND_AZIMUTH_FRONT_RIGHT                  0x2000
#define SOUND_AZIMUTH_REAR_LEFT                    0xA000
#define SOUND_AZIMUTH_REAR_RIGHT                   0x6000
#define SOUND_AZIMUTH_STEREO_LEFT                  0xC000
#define SOUND_AZIMUTH_STEREO_RIGHT                 0x4000
#define SOUND_CONN_PKT_CAR_OPEN_BYTES              0x18u
#define SOUND_CONN_PKT_CAR_SERVICE_BYTES           0xfcu
#define SOUND_CONN_PKT_HELI_OPEN_BYTES             0xcu
#define SOUND_CONN_PKT_HELI_SERVICE_BYTES          0xcu
#define SOUND_ENVELOPE_FULL_VOLUME                 0x7F0000
#define SOUND_FT16_NEGATIVE_LIMIT                  0xF8000u
#define SOUND_FT16_SAMPLE_MASK                     0x000FFFFFu
#define SOUND_FT16_SIGN_BIT                        0x80000u
#define SOUND_OUTPUT_ALIGNED_FRAME_MASK            0x0FFFFFF0
#define SOUND_OUTPUT_ALIGNED_FRAME_MASK_UINT       0x0FFFFFF0u
#define SOUND_PCM16_NEGATIVE_LIMIT_BITS            0x8000u
#define SOUND_PCM16_POSITIVE_LIMIT                 0x7FFFu
#define SOUND_RESAMPLE_FRACTION_MASK               0xFFFFu
#define SOUND_VOLUME_CURVE_END_VALUE               0x53

#define SPEECH_EVENT_DATA_ID_MASK                  0xffu
#define SPEECH_EVENT_ID_MASK                       0xffffu
#define SPEECH_PROJECT_ID_MASK                     0xffu
#define SPEECH_RANDOM_INITIAL_OFFSET               0xf22d0e56u
#define SPEECH_RANDOM_SEED_MULTIPLIER              0x10001u
