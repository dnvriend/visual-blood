#include <AudioToolbox/AudioToolbox.h>
#include <CoreAudio/CoreAudio.h>
#include <CoreFoundation/CoreFoundation.h>
#include <math.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* kAudioObjectPropertyElementMain is enum constant 0 (macOS 12+ replacement for ElementMaster). */
static const AudioObjectPropertyElement AIO_ELEMENT_MAIN = (AudioObjectPropertyElement)0u;

/* =========================================================================
 * Device Enumeration (CoreAudio HAL)
 * ========================================================================= */

typedef struct {
    uint32_t device_id;
    uint32_t input_channels;
    uint32_t output_channels;
    uint32_t name_len;
    double nominal_sample_rate;
    uint32_t is_default_in;
    uint32_t is_default_out;
} AioDeviceInfo;

static uint32_t aio_query_default_device(AudioObjectPropertySelector selector) {
    AudioObjectPropertyAddress addr = {
        selector,
        kAudioObjectPropertyScopeGlobal,
        AIO_ELEMENT_MAIN,
    };
    AudioDeviceID dev_id = kAudioObjectUnknown;
    UInt32 size = sizeof(dev_id);
    OSStatus err = AudioObjectGetPropertyData(kAudioObjectSystemObject, &addr, 0, NULL, &size, &dev_id);
    if (err != noErr) {
        return 0u;
    }
    return (uint32_t)dev_id;
}

uint32_t aio_default_output_device(void) {
    return aio_query_default_device(kAudioHardwarePropertyDefaultOutputDevice);
}

uint32_t aio_default_input_device(void) {
    return aio_query_default_device(kAudioHardwarePropertyDefaultInputDevice);
}

uint32_t aio_device_count(void) {
    AudioObjectPropertyAddress addr = {
        kAudioHardwarePropertyDevices,
        kAudioObjectPropertyScopeGlobal,
        AIO_ELEMENT_MAIN,
    };
    UInt32 size = 0;
    OSStatus err = AudioObjectGetPropertyDataSize(kAudioObjectSystemObject, &addr, 0, NULL, &size);
    if (err != noErr || size < sizeof(AudioDeviceID)) {
        return 0u;
    }
    return (uint32_t)(size / sizeof(AudioDeviceID));
}

static uint32_t aio_count_scope_channels(AudioDeviceID dev_id, AudioObjectPropertyScope scope) {
    AudioObjectPropertyAddress addr = {
        kAudioDevicePropertyStreamConfiguration,
        scope,
        AIO_ELEMENT_MAIN,
    };
    UInt32 size = 0;
    if (AudioObjectGetPropertyDataSize(dev_id, &addr, 0, NULL, &size) != noErr || size == 0) {
        return 0u;
    }
    AudioBufferList *abl = (AudioBufferList *)malloc(size);
    if (abl == NULL) {
        return 0u;
    }
    uint32_t total = 0u;
    if (AudioObjectGetPropertyData(dev_id, &addr, 0, NULL, &size, abl) == noErr) {
        for (UInt32 i = 0; i < abl->mNumberBuffers; i++) {
            total += (uint32_t)abl->mBuffers[i].mNumberChannels;
        }
    }
    free(abl);
    return total;
}

static CFStringRef aio_copy_device_uid(AudioDeviceID dev_id) {
    AudioObjectPropertyAddress addr = {
        kAudioDevicePropertyDeviceUID,
        kAudioObjectPropertyScopeGlobal,
        AIO_ELEMENT_MAIN,
    };
    CFStringRef uid = NULL;
    UInt32 size = sizeof(uid);
    if (AudioObjectGetPropertyData(dev_id, &addr, 0, NULL, &size, &uid) != noErr) {
        return NULL;
    }
    return uid;
}

int32_t aio_device_info(uint32_t index, AioDeviceInfo *out_info, uint8_t *name_buf, size_t name_cap) {
    if (out_info == NULL) {
        return -1;
    }
    memset(out_info, 0, sizeof(*out_info));

    AudioObjectPropertyAddress addr = {
        kAudioHardwarePropertyDevices,
        kAudioObjectPropertyScopeGlobal,
        AIO_ELEMENT_MAIN,
    };
    UInt32 size = 0;
    OSStatus err = AudioObjectGetPropertyDataSize(kAudioObjectSystemObject, &addr, 0, NULL, &size);
    if (err != noErr || size < sizeof(AudioDeviceID)) {
        return -2;
    }
    uint32_t count = (uint32_t)(size / sizeof(AudioDeviceID));
    if (index >= count) {
        return -3;
    }

    AudioDeviceID *devs = (AudioDeviceID *)malloc(size);
    if (devs == NULL) {
        return -4;
    }
    err = AudioObjectGetPropertyData(kAudioObjectSystemObject, &addr, 0, NULL, &size, devs);
    if (err != noErr) {
        free(devs);
        return (int32_t)err;
    }
    AudioDeviceID dev_id = devs[index];
    free(devs);

    out_info->device_id = (uint32_t)dev_id;
    out_info->input_channels = aio_count_scope_channels(dev_id, kAudioDevicePropertyScopeInput);
    out_info->output_channels = aio_count_scope_channels(dev_id, kAudioDevicePropertyScopeOutput);
    out_info->is_default_in = ((uint32_t)dev_id == aio_default_input_device()) ? 1u : 0u;
    out_info->is_default_out = ((uint32_t)dev_id == aio_default_output_device()) ? 1u : 0u;

    AudioObjectPropertyAddress sr_addr = {
        kAudioDevicePropertyNominalSampleRate,
        kAudioObjectPropertyScopeGlobal,
        AIO_ELEMENT_MAIN,
    };
    Float64 sr = 0.0;
    UInt32 sr_size = sizeof(sr);
    if (AudioObjectGetPropertyData(dev_id, &sr_addr, 0, NULL, &sr_size, &sr) == noErr) {
        out_info->nominal_sample_rate = (double)sr;
    }

    AudioObjectPropertyAddress name_addr = {
        kAudioObjectPropertyName,
        kAudioObjectPropertyScopeGlobal,
        AIO_ELEMENT_MAIN,
    };
    CFStringRef cf_name = NULL;
    UInt32 name_size = sizeof(cf_name);
    if (AudioObjectGetPropertyData(dev_id, &name_addr, 0, NULL, &name_size, &cf_name) == noErr && cf_name != NULL) {
        char tmp[512];
        memset(tmp, 0, sizeof(tmp));
        if (CFStringGetCString(cf_name, tmp, (CFIndex)sizeof(tmp), kCFStringEncodingUTF8)) {
            size_t len = strlen(tmp);
            if (name_buf != NULL && name_cap > 0) {
                size_t copy_len = (len < name_cap) ? len : name_cap;
                memcpy(name_buf, tmp, copy_len);
                out_info->name_len = (uint32_t)copy_len;
            }
        }
        CFRelease(cf_name);
    }

    return 0;
}

/* =========================================================================
 * Full-Duplex Lock-Free SPSC AudioQueue Playback Stream
 * ========================================================================= */

#define AIO_OUT_RING_FRAMES 32768u
#define AIO_OUT_RING_MASK (AIO_OUT_RING_FRAMES - 1u)
#define AIO_OUT_AQ_BUFFERS 4u
#define AIO_OUT_AQ_FRAMES 256u

typedef struct {
    AudioQueueRef queue;
    AudioQueueBufferRef buffers[AIO_OUT_AQ_BUFFERS];
    float ring[AIO_OUT_RING_FRAMES * 2u];
    uint32_t channels;
    uint32_t sample_rate;
    _Atomic uint64_t read_pos;
    _Atomic uint64_t write_pos;
    _Atomic uint64_t flush_to;
    _Atomic int paused;
    _Atomic int active;
} AioOutState;

static AioOutState g_out;

static inline float aio_sanitize_sample(float s) {
    if (!isfinite(s)) {
        return 0.0f;
    }
    if (s > 1.0f) {
        return 1.0f;
    }
    if (s < -1.0f) {
        return -1.0f;
    }
    return s;
}

static void aio_out_callback(void *user_data, AudioQueueRef aq, AudioQueueBufferRef buf) {
    AioOutState *st = (AioOutState *)user_data;
    float *out = (float *)buf->mAudioData;
    const uint32_t frames = AIO_OUT_AQ_FRAMES;
    const uint32_t ch = (st->channels == 1u) ? 1u : 2u;
    const uint32_t total_samples = frames * ch;

    if (!atomic_load_explicit(&st->active, memory_order_acquire) ||
        atomic_load_explicit(&st->paused, memory_order_acquire)) {
        memset(out, 0, total_samples * sizeof(float));
        buf->mAudioDataByteSize = total_samples * sizeof(float);
        AudioQueueEnqueueBuffer(aq, buf, 0, NULL);
        return;
    }

    uint64_t r = atomic_load_explicit(&st->read_pos, memory_order_relaxed);
    uint64_t ft = atomic_load_explicit(&st->flush_to, memory_order_acquire);
    if (r < ft) {
        r = ft;
    }
    uint64_t w = atomic_load_explicit(&st->write_pos, memory_order_acquire);
    uint64_t avail = (w > r) ? (w - r) : 0u;
    uint32_t to_copy = (avail < (uint64_t)frames) ? (uint32_t)avail : frames;

    if (ch == 2u) {
        for (uint32_t i = 0; i < to_copy; i++) {
            uint64_t idx = (r + i) & AIO_OUT_RING_MASK;
            out[i * 2u] = aio_sanitize_sample(st->ring[idx * 2u]);
            out[i * 2u + 1u] = aio_sanitize_sample(st->ring[idx * 2u + 1u]);
        }
    } else {
        for (uint32_t i = 0; i < to_copy; i++) {
            uint64_t idx = (r + i) & AIO_OUT_RING_MASK;
            out[i] = aio_sanitize_sample(st->ring[idx * 2u]);
        }
    }

    if (to_copy < frames) {
        memset(out + to_copy * ch, 0, (frames - to_copy) * ch * sizeof(float));
    }

    atomic_store_explicit(&st->read_pos, r + to_copy, memory_order_release);
    buf->mAudioDataByteSize = total_samples * sizeof(float);
    AudioQueueEnqueueBuffer(aq, buf, 0, NULL);
}

int32_t aio_out_open(uint32_t device_id, uint32_t sample_rate, uint8_t channels) {
    if (atomic_load_explicit(&g_out.active, memory_order_acquire)) {
        return 0;
    }
    memset(&g_out, 0, sizeof(g_out));
    uint32_t sr = (sample_rate > 0u) ? sample_rate : 44100u;
    uint32_t ch = (channels == 1u) ? 1u : 2u;
    g_out.sample_rate = sr;
    g_out.channels = ch;

    atomic_store_explicit(&g_out.read_pos, 0, memory_order_relaxed);
    atomic_store_explicit(&g_out.write_pos, 0, memory_order_relaxed);
    atomic_store_explicit(&g_out.flush_to, 0, memory_order_relaxed);
    atomic_store_explicit(&g_out.paused, 0, memory_order_relaxed);

    CFStringRef uid = NULL;
    if (device_id != 0u) {
        uid = aio_copy_device_uid((AudioDeviceID)device_id);
        if (uid == NULL) {
            return (int32_t)kAudioHardwareBadDeviceError;
        }
    }

    AudioStreamBasicDescription fmt;
    memset(&fmt, 0, sizeof(fmt));
    fmt.mSampleRate = (Float64)sr;
    fmt.mFormatID = kAudioFormatLinearPCM;
    fmt.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
    fmt.mFramesPerPacket = 1;
    fmt.mChannelsPerFrame = ch;
    fmt.mBitsPerChannel = 32;
    fmt.mBytesPerFrame = ch * sizeof(float);
    fmt.mBytesPerPacket = fmt.mBytesPerFrame;

    OSStatus err = AudioQueueNewOutput(&fmt, aio_out_callback, &g_out, NULL, NULL, 0, &g_out.queue);
    if (err != noErr || g_out.queue == NULL) {
        if (uid != NULL) CFRelease(uid);
        return (int32_t)err;
    }

    if (uid != NULL) {
        err = AudioQueueSetProperty(g_out.queue, kAudioQueueProperty_CurrentDevice, &uid, sizeof(uid));
        CFRelease(uid);
        if (err != noErr) {
            AudioQueueDispose(g_out.queue, true);
            g_out.queue = NULL;
            return (int32_t)err;
        }
    }

    const UInt32 byte_size = AIO_OUT_AQ_FRAMES * ch * sizeof(float);
    atomic_store_explicit(&g_out.active, 1, memory_order_release);

    for (uint32_t i = 0; i < AIO_OUT_AQ_BUFFERS; i++) {
        err = AudioQueueAllocateBuffer(g_out.queue, byte_size, &g_out.buffers[i]);
        if (err != noErr) {
            atomic_store_explicit(&g_out.active, 0, memory_order_release);
            AudioQueueDispose(g_out.queue, true);
            g_out.queue = NULL;
            return (int32_t)err;
        }
        memset(g_out.buffers[i]->mAudioData, 0, byte_size);
        g_out.buffers[i]->mAudioDataByteSize = byte_size;
        AudioQueueEnqueueBuffer(g_out.queue, g_out.buffers[i], 0, NULL);
    }

    (void)AudioQueueSetParameter(g_out.queue, kAudioQueueParam_Volume, 1.0f);
    err = AudioQueueStart(g_out.queue, NULL);
    if (err != noErr) {
        atomic_store_explicit(&g_out.active, 0, memory_order_release);
        AudioQueueDispose(g_out.queue, true);
        g_out.queue = NULL;
        return (int32_t)err;
    }
    return 0;
}

uint64_t aio_out_write(const float *interleaved_f32, uint64_t frame_count) {
    if (!atomic_load_explicit(&g_out.active, memory_order_acquire) ||
        interleaved_f32 == NULL || frame_count == 0u) {
        return 0u;
    }
    uint64_t w = atomic_load_explicit(&g_out.write_pos, memory_order_relaxed);
    uint64_t r = atomic_load_explicit(&g_out.read_pos, memory_order_acquire);
    uint64_t ft = atomic_load_explicit(&g_out.flush_to, memory_order_relaxed);
    if (r < ft) {
        r = ft;
    }
    uint64_t used = (w > r) ? (w - r) : 0u;
    if (used >= AIO_OUT_RING_FRAMES) {
        return 0u;
    }
    uint64_t space = AIO_OUT_RING_FRAMES - used;
    uint64_t n = (frame_count < space) ? frame_count : space;
    uint32_t ch = g_out.channels;

    if (ch == 2u) {
        for (uint64_t i = 0; i < n; i++) {
            uint64_t idx = (w + i) & AIO_OUT_RING_MASK;
            g_out.ring[idx * 2u] = interleaved_f32[i * 2u];
            g_out.ring[idx * 2u + 1u] = interleaved_f32[i * 2u + 1u];
        }
    } else {
        for (uint64_t i = 0; i < n; i++) {
            uint64_t idx = (w + i) & AIO_OUT_RING_MASK;
            float s = interleaved_f32[i];
            g_out.ring[idx * 2u] = s;
            g_out.ring[idx * 2u + 1u] = s;
        }
    }
    atomic_store_explicit(&g_out.write_pos, w + n, memory_order_release);
    return n;
}

uint64_t aio_out_buffered(void) {
    if (!atomic_load_explicit(&g_out.active, memory_order_acquire)) {
        return 0u;
    }
    uint64_t w = atomic_load_explicit(&g_out.write_pos, memory_order_relaxed);
    uint64_t r = atomic_load_explicit(&g_out.read_pos, memory_order_acquire);
    uint64_t ft = atomic_load_explicit(&g_out.flush_to, memory_order_relaxed);
    if (r < ft) {
        r = ft;
    }
    return (w > r) ? (w - r) : 0u;
}

int32_t aio_out_pause(uint8_t paused) {
    if (!atomic_load_explicit(&g_out.active, memory_order_acquire) || g_out.queue == NULL) {
        return -1;
    }
    atomic_store_explicit(&g_out.paused, paused ? 1 : 0, memory_order_release);
    OSStatus err = paused ? AudioQueuePause(g_out.queue) : AudioQueueStart(g_out.queue, NULL);
    return (int32_t)err;
}

void aio_out_flush(void) {
    if (!atomic_load_explicit(&g_out.active, memory_order_acquire)) {
        return;
    }
    uint64_t w = atomic_load_explicit(&g_out.write_pos, memory_order_relaxed);
    atomic_store_explicit(&g_out.flush_to, w, memory_order_release);
}

void aio_out_close(void) {
    if (!atomic_load_explicit(&g_out.active, memory_order_acquire)) {
        return;
    }
    atomic_store_explicit(&g_out.active, 0, memory_order_release);
    if (g_out.queue != NULL) {
        AudioQueueStop(g_out.queue, true);
        AudioQueueDispose(g_out.queue, true);
        g_out.queue = NULL;
    }
}

/* =========================================================================
 * Full-Duplex Lock-Free SPSC AudioQueue Recording Stream
 * ========================================================================= */

#define AIO_IN_RING_FRAMES 65536u
#define AIO_IN_RING_MASK (AIO_IN_RING_FRAMES - 1u)
#define AIO_IN_AQ_BUFFERS 4u
#define AIO_IN_AQ_FRAMES 512u

typedef struct {
    AudioQueueRef queue;
    AudioQueueBufferRef buffers[AIO_IN_AQ_BUFFERS];
    float ring[AIO_IN_RING_FRAMES * 2u];
    uint32_t channels;
    uint32_t sample_rate;
    _Atomic uint64_t read_pos;
    _Atomic uint64_t write_pos;
    _Atomic uint32_t peak_l_bits;
    _Atomic uint32_t peak_r_bits;
    _Atomic int active;
} AioInState;

static AioInState g_in;

static inline uint32_t aio_f32_to_bits(float v) {
    uint32_t bits = 0u;
    memcpy(&bits, &v, sizeof(bits));
    return bits;
}

static inline float aio_bits_to_f32(uint32_t bits) {
    float v = 0.0f;
    memcpy(&v, &bits, sizeof(v));
    return v;
}

static inline void aio_atomic_max_f32(_Atomic uint32_t *slot, float candidate) {
    uint32_t cur_bits = atomic_load_explicit(slot, memory_order_relaxed);
    while (aio_bits_to_f32(cur_bits) < candidate) {
        uint32_t new_bits = aio_f32_to_bits(candidate);
        if (atomic_compare_exchange_weak_explicit(
                slot, &cur_bits, new_bits, memory_order_release, memory_order_relaxed)) {
            break;
        }
    }
}

static void aio_in_callback(
    void *user_data,
    AudioQueueRef aq,
    AudioQueueBufferRef buf,
    const AudioTimeStamp *start_time,
    UInt32 num_packets,
    const AudioStreamPacketDescription *packet_descs
) {
    (void)start_time;
    (void)num_packets;
    (void)packet_descs;

    AioInState *st = (AioInState *)user_data;
    if (!atomic_load_explicit(&st->active, memory_order_acquire)) {
        return;
    }

    const uint32_t ch = (st->channels == 1u) ? 1u : 2u;
    const uint32_t bytes_per_frame = ch * (uint32_t)sizeof(float);
    const uint32_t in_frames = (bytes_per_frame > 0u) ? (buf->mAudioDataByteSize / bytes_per_frame) : 0u;
    const float *src = (const float *)buf->mAudioData;

    if (in_frames > 0u && src != NULL) {
        float pk_l = 0.0f;
        float pk_r = 0.0f;

        uint64_t w = atomic_load_explicit(&st->write_pos, memory_order_relaxed);
        uint64_t r = atomic_load_explicit(&st->read_pos, memory_order_acquire);
        uint64_t used = (w > r) ? (w - r) : 0u;
        uint64_t space = (used < AIO_IN_RING_FRAMES) ? (AIO_IN_RING_FRAMES - used) : 0u;
        uint64_t n = ((uint64_t)in_frames < space) ? (uint64_t)in_frames : space;

        if (ch == 2u) {
            for (uint32_t i = 0; i < in_frames; i++) {
                float sl = src[i * 2u];
                float sr_s = src[i * 2u + 1u];
                float al = fabsf(sl);
                float ar = fabsf(sr_s);
                if (al > pk_l) pk_l = al;
                if (ar > pk_r) pk_r = ar;
                if ((uint64_t)i < n) {
                    uint64_t idx = (w + (uint64_t)i) & AIO_IN_RING_MASK;
                    st->ring[idx * 2u] = sl;
                    st->ring[idx * 2u + 1u] = sr_s;
                }
            }
        } else {
            for (uint32_t i = 0; i < in_frames; i++) {
                float s = src[i];
                float a = fabsf(s);
                if (a > pk_l) pk_l = a;
                if (a > pk_r) pk_r = a;
                if ((uint64_t)i < n) {
                    uint64_t idx = (w + (uint64_t)i) & AIO_IN_RING_MASK;
                    st->ring[idx * 2u] = s;
                    st->ring[idx * 2u + 1u] = s;
                }
            }
        }

        if (n > 0u) {
            atomic_store_explicit(&st->write_pos, w + n, memory_order_release);
        }
        aio_atomic_max_f32(&st->peak_l_bits, pk_l);
        aio_atomic_max_f32(&st->peak_r_bits, pk_r);
    }

    if (atomic_load_explicit(&st->active, memory_order_acquire)) {
        AudioQueueEnqueueBuffer(aq, buf, 0, NULL);
    }
}

int32_t aio_in_open(uint32_t device_id, uint32_t sample_rate, uint8_t channels) {
    if (atomic_load_explicit(&g_in.active, memory_order_acquire)) {
        return 0;
    }
    memset(&g_in, 0, sizeof(g_in));
    uint32_t sr = (sample_rate > 0u) ? sample_rate : 44100u;
    uint32_t ch = (channels == 1u) ? 1u : 2u;
    g_in.sample_rate = sr;
    g_in.channels = ch;

    atomic_store_explicit(&g_in.read_pos, 0, memory_order_relaxed);
    atomic_store_explicit(&g_in.write_pos, 0, memory_order_relaxed);
    atomic_store_explicit(&g_in.peak_l_bits, 0u, memory_order_relaxed);
    atomic_store_explicit(&g_in.peak_r_bits, 0u, memory_order_relaxed);

    CFStringRef uid = NULL;
    if (device_id != 0u) {
        uid = aio_copy_device_uid((AudioDeviceID)device_id);
        if (uid == NULL) {
            return (int32_t)kAudioHardwareBadDeviceError;
        }
    }

    AudioStreamBasicDescription fmt;
    memset(&fmt, 0, sizeof(fmt));
    fmt.mSampleRate = (Float64)sr;
    fmt.mFormatID = kAudioFormatLinearPCM;
    fmt.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
    fmt.mFramesPerPacket = 1;
    fmt.mChannelsPerFrame = ch;
    fmt.mBitsPerChannel = 32;
    fmt.mBytesPerFrame = ch * sizeof(float);
    fmt.mBytesPerPacket = fmt.mBytesPerFrame;

    OSStatus err = AudioQueueNewInput(&fmt, aio_in_callback, &g_in, NULL, NULL, 0, &g_in.queue);
    if (err != noErr || g_in.queue == NULL) {
        if (uid != NULL) CFRelease(uid);
        return (int32_t)err;
    }

    if (uid != NULL) {
        err = AudioQueueSetProperty(g_in.queue, kAudioQueueProperty_CurrentDevice, &uid, sizeof(uid));
        CFRelease(uid);
        if (err != noErr) {
            AudioQueueDispose(g_in.queue, true);
            g_in.queue = NULL;
            return (int32_t)err;
        }
    }

    const UInt32 byte_size = AIO_IN_AQ_FRAMES * ch * sizeof(float);
    atomic_store_explicit(&g_in.active, 1, memory_order_release);

    for (uint32_t i = 0; i < AIO_IN_AQ_BUFFERS; i++) {
        err = AudioQueueAllocateBuffer(g_in.queue, byte_size, &g_in.buffers[i]);
        if (err != noErr) {
            atomic_store_explicit(&g_in.active, 0, memory_order_release);
            AudioQueueDispose(g_in.queue, true);
            g_in.queue = NULL;
            return (int32_t)err;
        }
        AudioQueueEnqueueBuffer(g_in.queue, g_in.buffers[i], 0, NULL);
    }

    err = AudioQueueStart(g_in.queue, NULL);
    if (err != noErr) {
        atomic_store_explicit(&g_in.active, 0, memory_order_release);
        AudioQueueDispose(g_in.queue, true);
        g_in.queue = NULL;
        return (int32_t)err;
    }
    return 0;
}

uint64_t aio_in_read(float *out_interleaved_f32, uint64_t max_frames) {
    if (!atomic_load_explicit(&g_in.active, memory_order_acquire) ||
        out_interleaved_f32 == NULL || max_frames == 0u) {
        return 0u;
    }
    uint64_t r = atomic_load_explicit(&g_in.read_pos, memory_order_relaxed);
    uint64_t w = atomic_load_explicit(&g_in.write_pos, memory_order_acquire);
    uint64_t avail = (w > r) ? (w - r) : 0u;
    if (avail == 0u) {
        return 0u;
    }
    uint64_t n = (max_frames < avail) ? max_frames : avail;
    uint32_t ch = g_in.channels;

    if (ch == 2u) {
        for (uint64_t i = 0; i < n; i++) {
            uint64_t idx = (r + i) & AIO_IN_RING_MASK;
            out_interleaved_f32[i * 2u] = g_in.ring[idx * 2u];
            out_interleaved_f32[i * 2u + 1u] = g_in.ring[idx * 2u + 1u];
        }
    } else {
        for (uint64_t i = 0; i < n; i++) {
            uint64_t idx = (r + i) & AIO_IN_RING_MASK;
            out_interleaved_f32[i] = g_in.ring[idx * 2u];
        }
    }
    atomic_store_explicit(&g_in.read_pos, r + n, memory_order_release);
    return n;
}

uint64_t aio_in_available(void) {
    if (!atomic_load_explicit(&g_in.active, memory_order_acquire)) {
        return 0u;
    }
    uint64_t r = atomic_load_explicit(&g_in.read_pos, memory_order_relaxed);
    uint64_t w = atomic_load_explicit(&g_in.write_pos, memory_order_acquire);
    return (w > r) ? (w - r) : 0u;
}

void aio_in_peaks(float *out_l, float *out_r) {
    uint32_t lb = atomic_exchange_explicit(&g_in.peak_l_bits, 0u, memory_order_acq_rel);
    uint32_t rb = atomic_exchange_explicit(&g_in.peak_r_bits, 0u, memory_order_acq_rel);
    if (out_l != NULL) *out_l = aio_bits_to_f32(lb);
    if (out_r != NULL) *out_r = aio_bits_to_f32(rb);
}

void aio_in_close(void) {
    if (!atomic_load_explicit(&g_in.active, memory_order_acquire)) {
        return;
    }
    atomic_store_explicit(&g_in.active, 0, memory_order_release);
    if (g_in.queue != NULL) {
        AudioQueueStop(g_in.queue, true);
        AudioQueueDispose(g_in.queue, true);
        g_in.queue = NULL;
    }
}

/* =========================================================================
 * Streaming Multi-Format Codec via Apple ExtAudioFile
 * ========================================================================= */

#define AIO_MAX_FILE_HANDLES 64u

typedef struct {
    int in_use;
    int is_writer;
    ExtAudioFileRef ext_file;
    uint32_t sample_rate;
    uint32_t channels;
    uint64_t total_frames;
} AioFileSlot;

static AioFileSlot g_files[AIO_MAX_FILE_HANDLES];
static pthread_mutex_t g_files_mu = PTHREAD_MUTEX_INITIALIZER;

static int64_t aio_alloc_slot(AioFileSlot slot) {
    pthread_mutex_lock(&g_files_mu);
    for (uint32_t i = 0; i < AIO_MAX_FILE_HANDLES; i++) {
        if (!g_files[i].in_use) {
            g_files[i] = slot;
            g_files[i].in_use = 1;
            pthread_mutex_unlock(&g_files_mu);
            return (int64_t)(i + 1u);
        }
    }
    pthread_mutex_unlock(&g_files_mu);
    return -100;
}

static AioFileSlot *aio_get_slot_locked(int64_t handle, int expect_writer) {
    if (handle <= 0 || (uint64_t)handle > AIO_MAX_FILE_HANDLES) {
        return NULL;
    }
    AioFileSlot *s = &g_files[(uint64_t)handle - 1u];
    if (!s->in_use || s->is_writer != expect_writer || s->ext_file == NULL) {
        return NULL;
    }
    return s;
}

int64_t aio_file_open_read(const uint8_t *path_ptr, size_t path_len, uint32_t target_sr, uint8_t target_ch) {
    if (path_ptr == NULL || path_len == 0u) {
        return -1;
    }
    CFURLRef url = CFURLCreateFromFileSystemRepresentation(
        kCFAllocatorDefault, (const UInt8 *)path_ptr, (CFIndex)path_len, false);
    if (url == NULL) {
        return -2;
    }

    ExtAudioFileRef ext = NULL;
    OSStatus err = ExtAudioFileOpenURL(url, &ext);
    CFRelease(url);
    if (err != noErr || ext == NULL) {
        return (err < 0) ? (int64_t)err : -(int64_t)err - 1;
    }

    AudioStreamBasicDescription file_fmt;
    memset(&file_fmt, 0, sizeof(file_fmt));
    UInt32 prop_size = sizeof(file_fmt);
    err = ExtAudioFileGetProperty(ext, kExtAudioFileProperty_FileDataFormat, &prop_size, &file_fmt);
    if (err != noErr) {
        ExtAudioFileDispose(ext);
        return (err < 0) ? (int64_t)err : -(int64_t)err - 1;
    }

    SInt64 file_frames = 0;
    prop_size = sizeof(file_frames);
    (void)ExtAudioFileGetProperty(ext, kExtAudioFileProperty_FileLengthFrames, &prop_size, &file_frames);

    double src_sr = (file_fmt.mSampleRate > 0.0) ? file_fmt.mSampleRate : 44100.0;
    uint32_t out_sr = (target_sr > 0u) ? target_sr : (uint32_t)llround(src_sr);
    if (out_sr == 0u) out_sr = 44100u;

    uint32_t out_ch = (target_ch > 0u) ? (uint32_t)target_ch : (uint32_t)file_fmt.mChannelsPerFrame;
    if (out_ch == 0u) out_ch = 2u;
    if (out_ch > 8u) out_ch = 8u;

    AudioStreamBasicDescription client_fmt;
    memset(&client_fmt, 0, sizeof(client_fmt));
    client_fmt.mSampleRate = (Float64)out_sr;
    client_fmt.mFormatID = kAudioFormatLinearPCM;
    client_fmt.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
    client_fmt.mFramesPerPacket = 1;
    client_fmt.mChannelsPerFrame = out_ch;
    client_fmt.mBitsPerChannel = 32;
    client_fmt.mBytesPerFrame = out_ch * sizeof(float);
    client_fmt.mBytesPerPacket = client_fmt.mBytesPerFrame;

    err = ExtAudioFileSetProperty(ext, kExtAudioFileProperty_ClientDataFormat, sizeof(client_fmt), &client_fmt);
    if (err != noErr) {
        ExtAudioFileDispose(ext);
        return (err < 0) ? (int64_t)err : -(int64_t)err - 1;
    }

    uint64_t est_frames = 0u;
    if (file_frames > 0) {
        if (target_sr > 0u && src_sr > 0.0 && (double)out_sr != src_sr) {
            double scaled = (double)file_frames * ((double)out_sr / src_sr);
            est_frames = (scaled > 0.0) ? (uint64_t)llround(scaled) : 0u;
        } else {
            est_frames = (uint64_t)file_frames;
        }
    }

    AioFileSlot slot;
    memset(&slot, 0, sizeof(slot));
    slot.is_writer = 0;
    slot.ext_file = ext;
    slot.sample_rate = out_sr;
    slot.channels = out_ch;
    slot.total_frames = est_frames;

    int64_t handle = aio_alloc_slot(slot);
    if (handle < 0) {
        ExtAudioFileDispose(ext);
    }
    return handle;
}

int32_t aio_file_info(int64_t handle, uint32_t *out_sr, uint32_t *out_ch, uint64_t *out_total_frames) {
    pthread_mutex_lock(&g_files_mu);
    AioFileSlot *s = aio_get_slot_locked(handle, 0);
    if (s == NULL) {
        pthread_mutex_unlock(&g_files_mu);
        return -1;
    }
    if (out_sr != NULL) *out_sr = s->sample_rate;
    if (out_ch != NULL) *out_ch = s->channels;
    if (out_total_frames != NULL) *out_total_frames = s->total_frames;
    pthread_mutex_unlock(&g_files_mu);
    return 0;
}

int64_t aio_file_read(int64_t handle, float *out_f32, uint64_t max_frames) {
    if (out_f32 == NULL || max_frames == 0u) {
        return 0;
    }
    pthread_mutex_lock(&g_files_mu);
    AioFileSlot *s = aio_get_slot_locked(handle, 0);
    if (s == NULL) {
        pthread_mutex_unlock(&g_files_mu);
        return -1;
    }
    ExtAudioFileRef ext = s->ext_file;
    uint32_t ch = s->channels;
    pthread_mutex_unlock(&g_files_mu);

    UInt32 io_frames = (max_frames > 0x7fffffffu) ? 0x7fffffffu : (UInt32)max_frames;
    AudioBufferList abl;
    abl.mNumberBuffers = 1;
    abl.mBuffers[0].mNumberChannels = ch;
    abl.mBuffers[0].mDataByteSize = io_frames * ch * (UInt32)sizeof(float);
    abl.mBuffers[0].mData = out_f32;

    OSStatus err = ExtAudioFileRead(ext, &io_frames, &abl);
    if (err != noErr) {
        return (err < 0) ? (int64_t)err : -(int64_t)err - 1;
    }
    return (int64_t)io_frames;
}

void aio_file_close(int64_t handle) {
    pthread_mutex_lock(&g_files_mu);
    AioFileSlot *s = aio_get_slot_locked(handle, 0);
    if (s != NULL) {
        ExtAudioFileRef ext = s->ext_file;
        memset(s, 0, sizeof(*s));
        pthread_mutex_unlock(&g_files_mu);
        if (ext != NULL) {
            ExtAudioFileDispose(ext);
        }
        return;
    }
    pthread_mutex_unlock(&g_files_mu);
}

/* Format IDs:
 *   0 = WAV  (16-bit int, 24-bit int, or 32-bit float)
 *   1 = AIFF (16-bit int, 24-bit int big-endian; 32-bit float uses AIFC)
 *   2 = CAF  (16-bit int, 24-bit int, or 32-bit float)
 *   3 = M4A  (MPEG-4 AAC)
 */
int64_t aio_file_open_write(
    const uint8_t *path_ptr,
    size_t path_len,
    uint32_t fmt_id,
    uint32_t sample_rate,
    uint8_t channels,
    uint8_t bit_depth
) {
    if (path_ptr == NULL || path_len == 0u || sample_rate == 0u || channels == 0u || channels > 8u) {
        return -1;
    }
    CFURLRef url = CFURLCreateFromFileSystemRepresentation(
        kCFAllocatorDefault, (const UInt8 *)path_ptr, (CFIndex)path_len, false);
    if (url == NULL) {
        return -2;
    }

    AudioFileTypeID file_type = kAudioFileWAVEType;
    AudioStreamBasicDescription file_fmt;
    memset(&file_fmt, 0, sizeof(file_fmt));
    file_fmt.mSampleRate = (Float64)sample_rate;
    file_fmt.mChannelsPerFrame = (UInt32)channels;

    if (fmt_id == 0u) {
        /* WAV */
        file_type = kAudioFileWAVEType;
        file_fmt.mFormatID = kAudioFormatLinearPCM;
        file_fmt.mFramesPerPacket = 1;
        if (bit_depth == 32u) {
            file_fmt.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
            file_fmt.mBitsPerChannel = 32;
        } else if (bit_depth == 24u) {
            file_fmt.mFormatFlags = kAudioFormatFlagIsSignedInteger | kAudioFormatFlagIsPacked;
            file_fmt.mBitsPerChannel = 24;
        } else {
            file_fmt.mFormatFlags = kAudioFormatFlagIsSignedInteger | kAudioFormatFlagIsPacked;
            file_fmt.mBitsPerChannel = 16;
        }
        file_fmt.mBytesPerFrame = (file_fmt.mBitsPerChannel / 8u) * (UInt32)channels;
        file_fmt.mBytesPerPacket = file_fmt.mBytesPerFrame;
    } else if (fmt_id == 1u) {
        /* AIFF / AIFC */
        file_fmt.mFormatID = kAudioFormatLinearPCM;
        file_fmt.mFramesPerPacket = 1;
        if (bit_depth == 32u) {
            file_type = kAudioFileAIFCType;
            file_fmt.mFormatFlags = kAudioFormatFlagIsBigEndian | kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
            file_fmt.mBitsPerChannel = 32;
        } else if (bit_depth == 24u) {
            file_type = kAudioFileAIFFType;
            file_fmt.mFormatFlags = kAudioFormatFlagIsBigEndian | kAudioFormatFlagIsSignedInteger | kAudioFormatFlagIsPacked;
            file_fmt.mBitsPerChannel = 24;
        } else {
            file_type = kAudioFileAIFFType;
            file_fmt.mFormatFlags = kAudioFormatFlagIsBigEndian | kAudioFormatFlagIsSignedInteger | kAudioFormatFlagIsPacked;
            file_fmt.mBitsPerChannel = 16;
        }
        file_fmt.mBytesPerFrame = (file_fmt.mBitsPerChannel / 8u) * (UInt32)channels;
        file_fmt.mBytesPerPacket = file_fmt.mBytesPerFrame;
    } else if (fmt_id == 2u) {
        /* CAF */
        file_type = kAudioFileCAFType;
        file_fmt.mFormatID = kAudioFormatLinearPCM;
        file_fmt.mFramesPerPacket = 1;
        if (bit_depth == 32u) {
            file_fmt.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
            file_fmt.mBitsPerChannel = 32;
        } else if (bit_depth == 24u) {
            file_fmt.mFormatFlags = kAudioFormatFlagIsSignedInteger | kAudioFormatFlagIsPacked;
            file_fmt.mBitsPerChannel = 24;
        } else {
            file_fmt.mFormatFlags = kAudioFormatFlagIsSignedInteger | kAudioFormatFlagIsPacked;
            file_fmt.mBitsPerChannel = 16;
        }
        file_fmt.mBytesPerFrame = (file_fmt.mBitsPerChannel / 8u) * (UInt32)channels;
        file_fmt.mBytesPerPacket = file_fmt.mBytesPerFrame;
    } else if (fmt_id == 3u) {
        /* M4A / MPEG-4 AAC */
        file_type = kAudioFileM4AType;
        file_fmt.mFormatID = kAudioFormatMPEG4AAC;
    } else {
        CFRelease(url);
        return -3;
    }

    ExtAudioFileRef ext = NULL;
    OSStatus err = ExtAudioFileCreateWithURL(url, file_type, &file_fmt, NULL, kAudioFileFlags_EraseFile, &ext);
    CFRelease(url);
    if (err != noErr || ext == NULL) {
        return (err < 0) ? (int64_t)err : -(int64_t)err - 1;
    }

    AudioStreamBasicDescription client_fmt;
    memset(&client_fmt, 0, sizeof(client_fmt));
    client_fmt.mSampleRate = (Float64)sample_rate;
    client_fmt.mFormatID = kAudioFormatLinearPCM;
    client_fmt.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
    client_fmt.mFramesPerPacket = 1;
    client_fmt.mChannelsPerFrame = (UInt32)channels;
    client_fmt.mBitsPerChannel = 32;
    client_fmt.mBytesPerFrame = (UInt32)channels * sizeof(float);
    client_fmt.mBytesPerPacket = client_fmt.mBytesPerFrame;

    err = ExtAudioFileSetProperty(ext, kExtAudioFileProperty_ClientDataFormat, sizeof(client_fmt), &client_fmt);
    if (err != noErr) {
        ExtAudioFileDispose(ext);
        return (err < 0) ? (int64_t)err : -(int64_t)err - 1;
    }

    AioFileSlot slot;
    memset(&slot, 0, sizeof(slot));
    slot.is_writer = 1;
    slot.ext_file = ext;
    slot.sample_rate = sample_rate;
    slot.channels = (uint32_t)channels;
    slot.total_frames = 0u;

    int64_t handle = aio_alloc_slot(slot);
    if (handle < 0) {
        ExtAudioFileDispose(ext);
    }
    return handle;
}

int32_t aio_file_write(int64_t handle, const float *in_f32, uint64_t frames) {
    if (in_f32 == NULL || frames == 0u) {
        return 0;
    }
    pthread_mutex_lock(&g_files_mu);
    AioFileSlot *s = aio_get_slot_locked(handle, 1);
    if (s == NULL) {
        pthread_mutex_unlock(&g_files_mu);
        return -1;
    }
    ExtAudioFileRef ext = s->ext_file;
    uint32_t ch = s->channels;
    pthread_mutex_unlock(&g_files_mu);

    UInt32 io_frames = (frames > 0x7fffffffu) ? 0x7fffffffu : (UInt32)frames;
    AudioBufferList abl;
    abl.mNumberBuffers = 1;
    abl.mBuffers[0].mNumberChannels = ch;
    abl.mBuffers[0].mDataByteSize = io_frames * ch * (UInt32)sizeof(float);
    abl.mBuffers[0].mData = (void *)in_f32;

    OSStatus err = ExtAudioFileWrite(ext, io_frames, &abl);
    return (int32_t)err;
}

int32_t aio_file_close_write(int64_t handle) {
    pthread_mutex_lock(&g_files_mu);
    AioFileSlot *s = aio_get_slot_locked(handle, 1);
    if (s == NULL) {
        pthread_mutex_unlock(&g_files_mu);
        return -1;
    }
    ExtAudioFileRef ext = s->ext_file;
    memset(s, 0, sizeof(*s));
    pthread_mutex_unlock(&g_files_mu);

    OSStatus err = ExtAudioFileDispose(ext);
    return (int32_t)err;
}
