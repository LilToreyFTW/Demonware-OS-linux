/* Demonware-OS Audio Subsystem */
#ifndef AUDIO_H
#define AUDIO_H

#include "types.h"

// Audio constants
#define AUDIO_SAMPLE_RATE 44100        // Standard CD quality
#define AUDIO_CHANNELS 2               // Stereo
#define AUDIO_BITS_PER_SAMPLE 16       // 16-bit audio
#define AUDIO_BUFFER_SIZE 4096         // Audio buffer size
#define AUDIO_MAX_DEVICES 8            // Maximum audio devices
#define AUDIO_MAX_STREAMS 16           // Maximum audio streams
#define AUDIO_MAX_MIXER_CHANNELS 32    // Maximum mixer channels

// Audio formats
typedef enum {
    AUDIO_FORMAT_PCM_U8 = 0,          // 8-bit unsigned PCM
    AUDIO_FORMAT_PCM_S16 = 1,         // 16-bit signed PCM
    AUDIO_FORMAT_PCM_S32 = 2,         // 32-bit signed PCM
    AUDIO_FORMAT_FLOAT32 = 3,         // 32-bit float
    AUDIO_FORMAT_MP3 = 4,             // MP3 compressed
    AUDIO_FORMAT_WAV = 5,             // WAV container
    AUDIO_FORMAT_OGG = 6,             // OGG Vorbis
    AUDIO_FORMAT_FLAC = 7             // FLAC lossless
} audio_format_t;

// Audio device types
typedef enum {
    AUDIO_DEVICE_NONE = 0,            // No device
    AUDIO_DEVICE_PLAYBACK = 1,        // Playback device
    AUDIO_DEVICE_CAPTURE = 2,         // Capture device
    AUDIO_DEVICE_FULL_DUPLEX = 3      // Full duplex device
} audio_device_type_t;

// Audio device states
typedef enum {
    AUDIO_DEVICE_UNINITIALIZED = 0,   // Device not initialized
    AUDIO_DEVICE_STOPPED = 1,        // Device stopped
    AUDIO_DEVICE_PLAYING = 2,        // Device playing
    AUDIO_DEVICE_RECORDING = 3,       // Device recording
    AUDIO_DEVICE_ERROR = 4            // Device error
} audio_device_state_t;

// Audio stream states
typedef enum {
    AUDIO_STREAM_STOPPED = 0,        // Stream stopped
    AUDIO_STREAM_PLAYING = 1,        // Stream playing
    AUDIO_STREAM_PAUSED = 2,         // Stream paused
    AUDIO_STREAM_EOS = 3,            // End of stream
    AUDIO_STREAM_ERROR = 4           // Stream error
} audio_stream_state_t;

// Mixer channel types
typedef enum {
    MIXER_CHANNEL_MASTER = 0,        // Master volume
    MIXER_CHANNEL_PCM = 1,           // PCM output
    MIXER_CHANNEL_WAVE = 2,          // Wave output
    MIXER_CHANNEL_MIDI = 3,          // MIDI output
    MIXER_CHANNEL_CD = 4,            // CD audio
    MIXER_CHANNEL_LINE = 5,          // Line input
    MIXER_CHANNEL_MIC = 6,           // Microphone
    MIXER_CHANNEL_SPDIF = 7,         // S/PDIF output
    MIXER_CHANNEL_CUSTOM = 8         // Custom channel
} mixer_channel_t;

// Audio device structure
typedef struct {
    char name[64];                   // Device name
    char driver[32];                 // Driver name
    audio_device_type_t type;        // Device type
    audio_device_state_t state;      // Device state
    audio_format_t format;           // Default format
    uint32_t sample_rate;            // Sample rate
    uint8_t channels;                // Number of channels
    uint8_t bits_per_sample;         // Bits per sample
    uint32_t buffer_size;            // Buffer size
    uint32_t period_size;            // Period size
    uint16_t vendor_id;              // Vendor ID
    uint16_t device_id;              // Device ID
    uint8_t card_number;             // Card number
    uint8_t device_number;           // Device number
    uint8_t subdevice_number;        // Subdevice number
    uint8_t is_default;              // Is default device
    uint8_t supports_mmap;           // Supports mmap
    uint8_t supports_noninterleaved; // Supports non-interleaved
    void* private_data;              // Driver private data
} audio_device_t;

// Audio stream structure
typedef struct {
    char name[64];                   // Stream name
    audio_device_t* device;          // Associated device
    audio_format_t format;           // Stream format
    uint32_t sample_rate;            // Sample rate
    uint8_t channels;                // Number of channels
    uint8_t bits_per_sample;         // Bits per sample
    audio_stream_state_t state;      // Stream state
    uint32_t buffer_size;            // Buffer size
    uint8_t* buffer;                 // Audio buffer
    uint32_t buffer_pos;             // Current buffer position
    uint32_t buffer_fill;            // Amount of data in buffer
    uint32_t total_samples;          // Total samples
    uint32_t samples_played;         // Samples played
    uint32_t samples_recorded;       // Samples recorded
    uint8_t is_looping;              // Stream is looping
    uint8_t is_muted;                // Stream is muted
    float volume;                    // Stream volume (0.0-1.0)
    float pan;                       // Pan position (-1.0 to 1.0)
    void (*callback)(struct audio_stream* stream, void* buffer, uint32_t size); // Callback
    void* user_data;                 // User data
} audio_stream_t;

// Mixer channel structure
typedef struct {
    mixer_channel_t type;            // Channel type
    char name[32];                   // Channel name
    float volume;                    // Channel volume (0.0-1.0)
    float balance;                   // Channel balance (-1.0 to 1.0)
    uint8_t muted;                   // Channel muted
    uint8_t solo;                    // Channel solo
    uint32_t min_volume;             // Minimum volume
    uint32_t max_volume;             // Maximum volume
    uint8_t has_volume_control;      // Has volume control
    uint8_t has_balance_control;     // Has balance control
    uint8_t has_mute_control;        // Has mute control
} mixer_channel_t;

// Audio mixer structure
typedef struct {
    mixer_channel_t channels[AUDIO_MAX_MIXER_CHANNELS]; // Mixer channels
    uint8_t channel_count;           // Number of channels
    float master_volume;             // Master volume (0.0-1.0)
    uint8_t master_muted;            // Master muted
    uint32_t sample_rate;            // Mixer sample rate
    uint8_t channels;                // Mixer channels
    audio_format_t format;           // Mixer format
    uint8_t* mix_buffer;             // Mixing buffer
    uint32_t mix_buffer_size;        // Mix buffer size
} audio_mixer_t;

// Audio codec structure
typedef struct {
    char name[32];                   // Codec name
    char extension[8];               // File extension
    audio_format_t format;           // Audio format
    uint8_t can_decode;              // Can decode
    uint8_t can_encode;              // Can encode
    uint32_t sample_rate;            // Supported sample rate
    uint8_t channels;                // Supported channels
    uint8_t bits_per_sample;         // Supported bits per sample
    int (*decode)(const uint8_t* input, uint32_t input_size,
                  uint8_t* output, uint32_t* output_size); // Decode function
    int (*encode)(const uint8_t* input, uint32_t input_size,
                  uint8_t* output, uint32_t* output_size); // Encode function
} audio_codec_t;

// Audio subsystem state
typedef struct {
    audio_device_t devices[AUDIO_MAX_DEVICES]; // Audio devices
    audio_stream_t streams[AUDIO_MAX_STREAMS]; // Audio streams
    audio_mixer_t mixer;             // Audio mixer
    audio_codec_t codecs[16];         // Available codecs
    uint32_t device_count;            // Number of devices
    uint32_t stream_count;            // Number of streams
    uint32_t codec_count;             // Number of codecs
    audio_device_t* default_playback; // Default playback device
    audio_device_t* default_capture;  // Default capture device
    uint8_t initialized;              // Audio subsystem initialized
    uint8_t running;                  // Audio subsystem running
    uint32_t global_time;             // Global audio time
} audio_state_t;

// Audio statistics
typedef struct {
    uint32_t samples_played;          // Total samples played
    uint32_t samples_recorded;        // Total samples recorded
    uint32_t bytes_processed;         // Total bytes processed
    uint32_t underruns;               // Playback underruns
    uint32_t overruns;                // Capture overruns
    uint32_t dropouts;                // Audio dropouts
    float cpu_usage;                  // CPU usage percentage
    uint32_t active_streams;          // Number of active streams
} audio_stats_t;

// Audio functions
char audio_init(void);
char audio_shutdown(void);
char audio_start(void);
char audio_stop(void);
char audio_update(void);

// Device management
char audio_enumerate_devices(void);
char audio_get_device_list(audio_device_t** devices, uint32_t* count);
audio_device_t* audio_get_default_playback_device(void);
audio_device_t* audio_get_default_capture_device(void);
char audio_set_default_playback_device(audio_device_t* device);
char audio_set_default_capture_device(audio_device_t* device);
char audio_open_device(audio_device_t* device);
char audio_close_device(audio_device_t* device);

// Stream management
audio_stream_t* audio_create_stream(const char* name, audio_device_t* device);
char audio_destroy_stream(audio_stream_t* stream);
char audio_stream_play(audio_stream_t* stream);
char audio_stream_stop(audio_stream_t* stream);
char audio_stream_pause(audio_stream_t* stream);
char audio_stream_resume(audio_stream_t* stream);
char audio_stream_set_volume(audio_stream_t* stream, float volume);
char audio_stream_set_pan(audio_stream_t* stream, float pan);
char audio_stream_set_mute(audio_stream_t* stream, uint8_t muted);
char audio_stream_set_loop(audio_stream_t* stream, uint8_t looping);
char audio_stream_write(audio_stream_t* stream, const void* data, uint32_t size);
char audio_stream_read(audio_stream_t* stream, void* data, uint32_t size);

// Mixer functions
char audio_mixer_init(void);
char audio_mixer_set_master_volume(float volume);
char audio_mixer_set_channel_volume(mixer_channel_t channel, float volume);
char audio_mixer_set_channel_balance(mixer_channel_t channel, float balance);
char audio_mixer_mute_channel(mixer_channel_t channel, uint8_t muted);
char audio_mixer_solo_channel(mixer_channel_t channel, uint8_t solo);
float audio_mixer_get_master_volume(void);
float audio_mixer_get_channel_volume(mixer_channel_t channel);
char audio_mixer_get_channel_info(mixer_channel_t channel, mixer_channel_t* info);

// Codec functions
char audio_register_codec(const audio_codec_t* codec);
char audio_unregister_codec(const char* name);
audio_codec_t* audio_find_codec(const char* extension);
char audio_decode_file(const char* filename, uint8_t** output, uint32_t* size);
char audio_encode_file(const char* filename, const uint8_t* input, uint32_t size, audio_format_t format);

// Utility functions
char audio_convert_format(const uint8_t* input, uint32_t input_size, audio_format_t input_format,
                          uint8_t* output, uint32_t* output_size, audio_format_t output_format);
char audio_resample(const uint8_t* input, uint32_t input_size, uint32_t input_rate,
                    uint8_t* output, uint32_t* output_size, uint32_t output_rate);
char audio_mix_channels(const uint8_t* input1, const uint8_t* input2, uint8_t* output, uint32_t size);
char audio_apply_volume(const uint8_t* input, uint8_t* output, uint32_t size, float volume);
char audio_apply_pan(const uint8_t* input, uint8_t* output_left, uint8_t* output_right, uint32_t size, float pan);

// Statistics functions
char audio_get_stats(audio_stats_t* stats);
char audio_reset_stats(void);

// Built-in codec and driver registration
char audio_register_builtin_codecs(void);
char audio_register_builtin_drivers(void);

// Driver interface
typedef struct {
    char name[32];                   // Driver name
    char version[16];                 // Driver version
    uint16_t vendor_id;              // Vendor ID
    uint16_t device_id;              // Device ID
    char (*probe)(uint16_t vendor, uint16_t device); // Probe function
    char (*init)(audio_device_t* device); // Initialize function
    char (*open)(audio_device_t* device); // Open function
    char (*close)(audio_device_t* device); // Close function
    char (*write)(audio_device_t* device, const void* buffer, uint32_t size); // Write function
    char (*read)(audio_device_t* device, void* buffer, uint32_t size); // Read function
    char (*ioctl)(audio_device_t* device, uint32_t cmd, void* arg); // IOCTL function
} audio_driver_t;

// Built-in drivers
extern audio_driver_t ac97_driver;
extern audio_driver_t hda_driver;
extern audio_driver_t sb16_driver;

#endif // AUDIO_H
