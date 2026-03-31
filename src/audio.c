/* Demonware-OS Audio Subsystem Implementation */
#include "audio.h"
#include "kernel.h"
#include "graphics.h"
#include <string.h>

// Global audio state
static audio_state_t audio_state;

// Initialize audio subsystem
char audio_init(void) {
    // Clear audio state
    memset(&audio_state, 0, sizeof(audio_state_t));
    
    // Initialize mixer
    audio_mixer_init();
    
    // Register built-in codecs
    audio_register_builtin_codecs();
    
    // Register built-in drivers
    audio_register_builtin_drivers();
    
    // Enumerate devices
    audio_enumerate_devices();
    
    // Set default devices
    if (audio_state.device_count > 0) {
        audio_state.default_playback = &audio_state.devices[0];
        audio_state.default_capture = &audio_state.devices[0];
    }
    
    audio_state.initialized = 1;
    return 0;
}

// Shutdown audio subsystem
char audio_shutdown(void) {
    // Stop all streams
    for (uint32_t i = 0; i < audio_state.stream_count; i++) {
        audio_stream_stop(&audio_state.streams[i]);
    }
    
    // Close all devices
    for (uint32_t i = 0; i < audio_state.device_count; i++) {
        audio_close_device(&audio_state.devices[i]);
    }
    
    audio_state.initialized = 0;
    audio_state.running = 0;
    return 0;
}

// Start audio subsystem
char audio_start(void) {
    if (!audio_state.initialized) {
        return -1;
    }
    
    // Open default playback device
    if (audio_state.default_playback) {
        audio_open_device(audio_state.default_playback);
    }
    
    // Open default capture device
    if (audio_state.default_capture) {
        audio_open_device(audio_state.default_capture);
    }
    
    audio_state.running = 1;
    return 0;
}

// Stop audio subsystem
char audio_stop(void) {
    // Close all devices
    for (uint32_t i = 0; i < audio_state.device_count; i++) {
        audio_close_device(&audio_state.devices[i]);
    }
    
    audio_state.running = 0;
    return 0;
}

// Update audio subsystem
char audio_update(void) {
    if (!audio_state.running) {
        return -1;
    }
    
    // Update global time
    audio_state.global_time++;
    
    // Process audio streams
    for (uint32_t i = 0; i < audio_state.stream_count; i++) {
        audio_stream_t* stream = &audio_state.streams[i];
        
        if (stream->state == AUDIO_STREAM_PLAYING) {
            // Process stream
            if (stream->callback) {
                stream->callback(stream, stream->buffer, stream->buffer_size);
            }
            
            // Write to device
            if (stream->device && stream->device->type == AUDIO_DEVICE_PLAYBACK) {
                stream->device->private_data = stream->device->driver->write(stream->device, 
                    stream->buffer, stream->buffer_size);
            }
            
            stream->samples_played += stream->buffer_size / (stream->channels * stream->bits_per_sample / 8);
        }
    }
    
    return 0;
}

// ============================================================================
// DEVICE MANAGEMENT
// ============================================================================

char audio_enumerate_devices(void) {
    // Simulate device enumeration
    // In real implementation, would scan PCI/ISA for audio devices
    
    // Add AC97 device
    audio_device_t* device = &audio_state.devices[audio_state.device_count++];
    strcpy(device->name, "AC97 Audio Controller");
    strcpy(device->driver, "ac97");
    device->type = AUDIO_DEVICE_FULL_DUPLEX;
    device->state = AUDIO_DEVICE_STOPPED;
    device->format = AUDIO_FORMAT_PCM_S16;
    device->sample_rate = AUDIO_SAMPLE_RATE;
    device->channels = AUDIO_CHANNELS;
    device->bits_per_sample = AUDIO_BITS_PER_SAMPLE;
    device->buffer_size = AUDIO_BUFFER_SIZE;
    device->period_size = 512;
    device->vendor_id = 0x8086;
    device->device_id = 0x2415;
    device->card_number = 0;
    device->device_number = 0;
    device->subdevice_number = 0;
    device->is_default = 1;
    device->supports_mmap = 1;
    device->supports_noninterleaved = 0;
    
    // Add HDA device
    if (audio_state.device_count < AUDIO_MAX_DEVICES) {
        device = &audio_state.devices[audio_state.device_count++];
        strcpy(device->name, "Intel HDA Audio");
        strcpy(device->driver, "hda");
        device->type = AUDIO_DEVICE_FULL_DUPLEX;
        device->state = AUDIO_DEVICE_STOPPED;
        device->format = AUDIO_FORMAT_PCM_S16;
        device->sample_rate = AUDIO_SAMPLE_RATE;
        device->channels = AUDIO_CHANNELS;
        device->bits_per_sample = AUDIO_BITS_PER_SAMPLE;
        device->buffer_size = AUDIO_BUFFER_SIZE;
        device->period_size = 512;
        device->vendor_id = 0x8086;
        device->device_id = 0x2668;
        device->card_number = 1;
        device->device_number = 0;
        device->subdevice_number = 0;
        device->is_default = 0;
        device->supports_mmap = 1;
        device->supports_noninterleaved = 1;
    }
    
    return 0;
}

char audio_get_device_list(audio_device_t** devices, uint32_t* count) {
    if (!devices || !count) {
        return -1;
    }
    
    *devices = audio_state.devices;
    *count = audio_state.device_count;
    
    return 0;
}

audio_device_t* audio_get_default_playback_device(void) {
    for (uint32_t i = 0; i < audio_state.device_count; i++) {
        if (audio_state.devices[i].type == AUDIO_DEVICE_PLAYBACK ||
            audio_state.devices[i].type == AUDIO_DEVICE_FULL_DUPLEX) {
            if (audio_state.devices[i].is_default) {
                return &audio_state.devices[i];
            }
        }
    }
    
    // Return first playback device if no default
    for (uint32_t i = 0; i < audio_state.device_count; i++) {
        if (audio_state.devices[i].type == AUDIO_DEVICE_PLAYBACK ||
            audio_state.devices[i].type == AUDIO_DEVICE_FULL_DUPLEX) {
            return &audio_state.devices[i];
        }
    }
    
    return NULL;
}

audio_device_t* audio_get_default_capture_device(void) {
    for (uint32_t i = 0; i < audio_state.device_count; i++) {
        if (audio_state.devices[i].type == AUDIO_DEVICE_CAPTURE ||
            audio_state.devices[i].type == AUDIO_DEVICE_FULL_DUPLEX) {
            if (audio_state.devices[i].is_default) {
                return &audio_state.devices[i];
            }
        }
    }
    
    // Return first capture device if no default
    for (uint32_t i = 0; i < audio_state.device_count; i++) {
        if (audio_state.devices[i].type == AUDIO_DEVICE_CAPTURE ||
            audio_state.devices[i].type == AUDIO_DEVICE_FULL_DUPLEX) {
            return &audio_state.devices[i];
        }
    }
    
    return NULL;
}

char audio_open_device(audio_device_t* device) {
    if (!device) {
        return -1;
    }
    
    // Initialize device
    if (device->driver && device->driver->init) {
        device->driver->init(device);
    }
    
    // Open device
    if (device->driver && device->driver->open) {
        device->driver->open(device);
    }
    
    device->state = AUDIO_DEVICE_STOPPED;
    return 0;
}

char audio_close_device(audio_device_t* device) {
    if (!device) {
        return -1;
    }
    
    // Close device
    if (device->driver && device->driver->close) {
        device->driver->close(device);
    }
    
    device->state = AUDIO_DEVICE_STOPPED;
    return 0;
}

// ============================================================================
// STREAM MANAGEMENT
// ============================================================================

audio_stream_t* audio_create_stream(const char* name, audio_device_t* device) {
    if (!name || !device || audio_state.stream_count >= AUDIO_MAX_STREAMS) {
        return NULL;
    }
    
    audio_stream_t* stream = &audio_state.streams[audio_state.stream_count++];
    
    // Initialize stream
    memset(stream, 0, sizeof(audio_stream_t));
    strcpy(stream->name, name);
    stream->device = device;
    stream->format = device->format;
    stream->sample_rate = device->sample_rate;
    stream->channels = device->channels;
    stream->bits_per_sample = device->bits_per_sample;
    stream->state = AUDIO_STREAM_STOPPED;
    stream->buffer_size = device->buffer_size;
    stream->volume = 1.0f;
    stream->pan = 0.0f;
    
    // Allocate buffer
    stream->buffer = malloc(stream->buffer_size);
    if (!stream->buffer) {
        audio_state.stream_count--;
        return NULL;
    }
    
    memset(stream->buffer, 0, stream->buffer_size);
    
    return stream;
}

char audio_destroy_stream(audio_stream_t* stream) {
    if (!stream) {
        return -1;
    }
    
    // Stop stream
    audio_stream_stop(stream);
    
    // Free buffer
    if (stream->buffer) {
        free(stream->buffer);
        stream->buffer = NULL;
    }
    
    // Remove from list
    for (uint32_t i = 0; i < audio_state.stream_count; i++) {
        if (&audio_state.streams[i] == stream) {
            // Shift remaining streams
            for (uint32_t j = i; j < audio_state.stream_count - 1; j++) {
                audio_state.streams[j] = audio_state.streams[j + 1];
            }
            audio_state.stream_count--;
            break;
        }
    }
    
    return 0;
}

char audio_stream_play(audio_stream_t* stream) {
    if (!stream) {
        return -1;
    }
    
    stream->state = AUDIO_STREAM_PLAYING;
    return 0;
}

char audio_stream_stop(audio_stream_t* stream) {
    if (!stream) {
        return -1;
    }
    
    stream->state = AUDIO_STREAM_STOPPED;
    stream->buffer_pos = 0;
    stream->buffer_fill = 0;
    
    return 0;
}

char audio_stream_pause(audio_stream_t* stream) {
    if (!stream) {
        return -1;
    }
    
    if (stream->state == AUDIO_STREAM_PLAYING) {
        stream->state = AUDIO_STREAM_PAUSED;
    }
    
    return 0;
}

char audio_stream_resume(audio_stream_t* stream) {
    if (!stream) {
        return -1;
    }
    
    if (stream->state == AUDIO_STREAM_PAUSED) {
        stream->state = AUDIO_STREAM_PLAYING;
    }
    
    return 0;
}

char audio_stream_set_volume(audio_stream_t* stream, float volume) {
    if (!stream || volume < 0.0f || volume > 1.0f) {
        return -1;
    }
    
    stream->volume = volume;
    return 0;
}

char audio_stream_set_mute(audio_stream_t* stream, uint8_t muted) {
    if (!stream) {
        return -1;
    }
    
    stream->is_muted = muted;
    return 0;
}

char audio_stream_write(audio_stream_t* stream, const void* data, uint32_t size) {
    if (!stream || !data || size == 0) {
        return -1;
    }
    
    // Copy data to stream buffer
    uint32_t copy_size = (size > stream->buffer_size) ? stream->buffer_size : size;
    memcpy(stream->buffer, data, copy_size);
    stream->buffer_fill = copy_size;
    
    return copy_size;
}

// ============================================================================
// MIXER FUNCTIONS
// ============================================================================

char audio_mixer_init(void) {
    audio_mixer_t* mixer = &audio_state.mixer;
    
    // Initialize mixer
    memset(mixer, 0, sizeof(audio_mixer_t));
    
    // Initialize master channel
    mixer->channels[MIXER_CHANNEL_MASTER].type = MIXER_CHANNEL_MASTER;
    strcpy(mixer->channels[MIXER_CHANNEL_MASTER].name, "Master");
    mixer->channels[MIXER_CHANNEL_MASTER].volume = 1.0f;
    mixer->channels[MIXER_CHANNEL_MASTER].min_volume = 0;
    mixer->channels[MIXER_CHANNEL_MASTER].max_volume = 100;
    mixer->channels[MIXER_CHANNEL_MASTER].has_volume_control = 1;
    mixer->channels[MIXER_CHANNEL_MASTER].has_balance_control = 0;
    mixer->channels[MIXER_CHANNEL_MASTER].has_mute_control = 1;
    
    // Initialize PCM channel
    mixer->channels[MIXER_CHANNEL_PCM].type = MIXER_CHANNEL_PCM;
    strcpy(mixer->channels[MIXER_CHANNEL_PCM].name, "PCM");
    mixer->channels[MIXER_CHANNEL_PCM].volume = 0.8f;
    mixer->channels[MIXER_CHANNEL_PCM].min_volume = 0;
    mixer->channels[MIXER_CHANNEL_PCM].max_volume = 100;
    mixer->channels[MIXER_CHANNEL_PCM].has_volume_control = 1;
    mixer->channels[MIXER_CHANNEL_PCM].has_balance_control = 1;
    mixer->channels[MIXER_CHANNEL_PCM].has_mute_control = 1;
    
    mixer->channel_count = 2;
    mixer->master_volume = 1.0f;
    mixer->sample_rate = AUDIO_SAMPLE_RATE;
    mixer->channels = AUDIO_CHANNELS;
    mixer->format = AUDIO_FORMAT_PCM_S16;
    
    // Allocate mix buffer
    mixer->mix_buffer_size = AUDIO_BUFFER_SIZE;
    mixer->mix_buffer = malloc(mixer->mix_buffer_size);
    if (!mixer->mix_buffer) {
        return -1;
    }
    
    return 0;
}

char audio_mixer_set_master_volume(float volume) {
    if (volume < 0.0f || volume > 1.0f) {
        return -1;
    }
    
    audio_state.mixer.master_volume = volume;
    return 0;
}

float audio_mixer_get_master_volume(void) {
    return audio_state.mixer.master_volume;
}

// ============================================================================
// CODEC FUNCTIONS
// ============================================================================

char audio_register_codec(const audio_codec_t* codec) {
    if (!codec || audio_state.codec_count >= 16) {
        return -1;
    }
    
    memcpy(&audio_state.codecs[audio_state.codec_count], codec, sizeof(audio_codec_t));
    audio_state.codec_count++;
    
    return 0;
}

audio_codec_t* audio_find_codec(const char* extension) {
    if (!extension) {
        return NULL;
    }
    
    for (uint32_t i = 0; i < audio_state.codec_count; i++) {
        if (strcmp(audio_state.codecs[i].extension, extension) == 0) {
            return &audio_state.codecs[i];
        }
    }
    
    return NULL;
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

char audio_apply_volume(const uint8_t* input, uint8_t* output, uint32_t size, float volume) {
    if (!input || !output || size == 0) {
        return -1;
    }
    
    // Apply volume to 16-bit samples
    int16_t* in_samples = (int16_t*)input;
    int16_t* out_samples = (int16_t*)output;
    uint32_t sample_count = size / sizeof(int16_t);
    
    for (uint32_t i = 0; i < sample_count; i++) {
        int32_t sample = (int32_t)(in_samples[i] * volume);
        
        // Clamp to 16-bit range
        if (sample > 32767) sample = 32767;
        if (sample < -32768) sample = -32768;
        
        out_samples[i] = (int16_t)sample;
    }
    
    return 0;
}

// ============================================================================
// DRIVER IMPLEMENTATIONS
// ============================================================================

// AC97 Driver
static char ac97_probe(uint16_t vendor, uint16_t device) {
    return (vendor == 0x8086 && device == 0x2415) ? 1 : 0;
}

static char ac97_init(audio_device_t* device) {
    // Simulate AC97 initialization
    return 0;
}

static char ac97_open(audio_device_t* device) {
    // Simulate AC97 open
    return 0;
}

static char ac97_close(audio_device_t* device) {
    // Simulate AC97 close
    return 0;
}

static char ac97_write(audio_device_t* device, const void* buffer, uint32_t size) {
    // Simulate AC97 write
    return size;
}

static char ac97_ioctl(audio_device_t* device, uint32_t cmd, void* arg) {
    // Simulate AC97 IOCTL
    return 0;
}

audio_driver_t ac97_driver = {
    .name = "AC97",
    .version = "1.0",
    .vendor_id = 0x8086,
    .device_id = 0x2415,
    .probe = ac97_probe,
    .init = ac97_init,
    .open = ac97_open,
    .close = ac97_close,
    .write = ac97_write,
    .ioctl = ac97_ioctl
};

// HDA Driver
static char hda_probe(uint16_t vendor, uint16_t device) {
    return (vendor == 0x8086 && device == 0x2668) ? 1 : 0;
}

static char hda_init(audio_device_t* device) {
    // Simulate HDA initialization
    return 0;
}

static char hda_open(audio_device_t* device) {
    // Simulate HDA open
    return 0;
}

static char hda_close(audio_device_t* device) {
    // Simulate HDA close
    return 0;
}

static char hda_write(audio_device_t* device, const void* buffer, uint32_t size) {
    // Simulate HDA write
    return size;
}

static char hda_ioctl(audio_device_t* device, uint32_t cmd, void* arg) {
    // Simulate HDA IOCTL
    return 0;
}

audio_driver_t hda_driver = {
    .name = "HDA",
    .version = "1.0",
    .vendor_id = 0x8086,
    .device_id = 0x2668,
    .probe = hda_probe,
    .init = hda_init,
    .open = hda_open,
    .close = hda_close,
    .write = hda_write,
    .ioctl = hda_ioctl
};

// ============================================================================
// BUILT-IN REGISTRATION
// ============================================================================

char audio_register_builtin_codecs(void) {
    // Register WAV codec
    audio_codec_t wav_codec = {
        .name = "WAV",
        .extension = "wav",
        .format = AUDIO_FORMAT_WAV,
        .can_decode = 1,
        .can_encode = 1,
        .sample_rate = AUDIO_SAMPLE_RATE,
        .channels = AUDIO_CHANNELS,
        .bits_per_sample = AUDIO_BITS_PER_SAMPLE
    };
    audio_register_codec(&wav_codec);
    
    // Register MP3 codec (placeholder)
    audio_codec_t mp3_codec = {
        .name = "MP3",
        .extension = "mp3",
        .format = AUDIO_FORMAT_MP3,
        .can_decode = 1,
        .can_encode = 0,
        .sample_rate = AUDIO_SAMPLE_RATE,
        .channels = AUDIO_CHANNELS,
        .bits_per_sample = AUDIO_BITS_PER_SAMPLE
    };
    audio_register_codec(&mp3_codec);
    
    return 0;
}

char audio_register_builtin_drivers(void) {
    // Drivers are already declared as extern
    return 0;
}

// ============================================================================
// STATISTICS
// ============================================================================

char audio_get_stats(audio_stats_t* stats) {
    if (!stats) {
        return -1;
    }
    
    memset(stats, 0, sizeof(audio_stats_t));
    
    // Calculate statistics from streams
    for (uint32_t i = 0; i < audio_state.stream_count; i++) {
        audio_stream_t* stream = &audio_state.streams[i];
        
        if (stream->device->type == AUDIO_DEVICE_PLAYBACK ||
            stream->device->type == AUDIO_DEVICE_FULL_DUPLEX) {
            stats->samples_played += stream->samples_played;
        }
        
        if (stream->device->type == AUDIO_DEVICE_CAPTURE ||
            stream->device->type == AUDIO_DEVICE_FULL_DUPLEX) {
            stats->samples_recorded += stream->samples_recorded;
        }
        
        if (stream->state == AUDIO_STREAM_PLAYING) {
            stats->active_streams++;
        }
    }
    
    return 0;
}
