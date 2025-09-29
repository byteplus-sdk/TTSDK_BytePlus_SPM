/**
 * @brief audio engine manager function
 * @file  bae_engine_interface.h
 */
#pragma once

#ifdef WIN32
#define BYTEAUDIO_API __declspec(dllexport)
#else
#define BYTEAUDIO_API __attribute__((__visibility__("default")))
#endif

#include "bae_defines.h"
#include "bae_report.h"
#include "bae_value.h"

namespace bae {
class IByteAudioDeviceManager;
/**
 * @brief Event callback handler.
 */
class ByteAudioEventHandler {
public:
    /**
     * @brief Destructor.
     */
    virtual ~ByteAudioEventHandler() = default;

    /**
     * @brief event notify
     * @param event_key [IN] event key, see @ByteAudioEventKey
     * @param code [IN] event code, see @ByteAudioErrorCode
     * @param msg [IN] event message
     */
    virtual void on_event(ByteAudioEventKey event_key, int code, const char* msg) {
    }

    /**
     * @brief detailed audio event info notify, only for report
     * @param ByteAudioEventInfo [IN] see @ByteAudioEventInfo
     */
    virtual void on_event_info(const ByteAudioEventInfo& info) {
    }

    /**
     * @brief notify the change of audio device state
     * @param device_id [IN] device id of audio device
     * @param device_type [IN] device type, see @ByteAudioDeviceType
     * @param device_state [IN] state of device, see @ByteAudioDeviceStateType
     * @param device_info [IN] info of changed device
     */
    virtual void on_audio_device_state_changed(const char* device_id, int device_type, int device_state,
                                               const char* device_info) {
    }

    /**
     * @brief notify the change of default audio device changed
     * @param device_type [IN] device type, see @ByteAudioDeviceType
     * @param device_info [IN] info of changed device
     */
    virtual void on_default_device_changed(int device_type, const char* device_info) {
    }

    /**
     * @brief notify the volume and mute change of current using audio device
     * @param device_type [IN] device type, see @ByteAudioDeviceType
     * @param volume [IN] volume value, range [0,  255]
     * @param muted [IN] mute status
     * @param system [IN] system type or application type on Win, always true in other platform
     * @param msg [IN] event message
     */
    virtual void on_volume_changed(int device_type, int volume, bool muted, bool system, const char* msg) {
    }

    /**
     * @brief log message callback
     * @param msg [IN] log message
     */
    virtual void on_log_message(const char* msg) {
    }

    /**
     * @brief api call message callback, at entry of api.
     * @param api_name [IN] api name, plain C string.
     * @param msg [IN] params of api call.
     */
    virtual void on_api_call(const char* api_name, const char* msg) {
    }

    /**
     * @brief api call message callback when error occurs.
     * @param api_name [IN] api name, plain C string.
     * @param error_code [IN] error code of api call, see @ByteAudioErrorCode
     * @param msg [IN] includes error code of api call and error message.
     */
    virtual void on_api_call_error(const char* api_name, int error_code, const char* msg) {
    }

    /**
    * @brief report engine info when status of streams changed, callback when byteaudio process engine strategy
    * @param msg [IN] the info including reason, status of streams and others with format of json as below: <br>
                      input_streams: list input streams with stream_id <br>
                      output_streams: list output streams with stream_id <br>
                      aux_streams: list aux streams with stream_id <br>
                      ext_info: other engine info, such as options(engine/device), scenario, and some important engine states
    */
    virtual void on_engine_info(const char* msg) {
    }

    /**
    * @brief callback android update notifications about the recording configuration
    * @param callback_info [IN] the callback info including: audio_source_id/client_audio_source/audio_source/is_client_silenced/is_by_self
    * @note  with json array format
    */
    virtual void on_android_record_callback(const char* callback_info) {
    }
};

/**
 * @brief Audio filter callback for external effect process.
 */
class ByteAudioFilter {
public:
    /**
     * @brief Destructor.
     */
    virtual ~ByteAudioFilter() = default;

    /**
     * @brief Callback stream buffer for external process.
     * @param buffer [OUT] stream buffer refer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int on_process(ByteAudioStreamBuffer& buffer) = 0;

    /**
     * @brief filter may use different samplerate and channel number, so need to have a specific timestamp
     */
    unsigned int timestamp = 0;

    int32_t expected_sample_rate = -1;
    int32_t expected_channels_num = -1;
};

class ByteAudioInputSink;
/**
 * @brief Input stream, charge of record/preprocess/mix/encode and push stream buffer to external SDK/APP.
 */
class ByteAudioInputStream {
public:
    /**
     * @brief Get name of stream.
     * @return name of stream
     */
    virtual const char* get_name() = 0;

    /**
     * @brief Get id of stream.
     * @note id is unique and defined incrementally by engine in order of time.
     * @return id of stream
     */
    virtual uint32_t get_id() const = 0;

    /**
     * @brief Adjust volume gain.
     * @param gain [IN] stream volume gain, scope: 0 ~ 400 (default 100)
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_gain(int gain) = 0;

    /**
     * @brief whether mute the output of input stream, have no effects on playout/aux mix
     * @param mute [IN] true: mute the output of input stream <br>
     *                  false: unmute the output of input stream <br>
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_mute(bool mute) = 0;

    /**
     * @brief Set stream format.
     * @param stream_format [IN] see @ByteAudioStreamFormat
     * @return error code, refer to @ByteAudioErrorCode
     * @attention only valid before start_stream
     */
    virtual int set_stream_format(ByteAudioStreamFormat stream_format) = 0;

    /**
     * @brief Update stream format after push_buffer, this is an api without a mutex.
     * @param stream_format [IN] see @ByteAudioStreamFormat
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int update_stream_format(ByteAudioStreamFormat stream_format) = 0;

    /**
     * @brief Set Options value.
     * @param key [IN] option key, see @ByteAudioStreamOptionKey
     * @param value [IN] option value, refer to @ByteAudioStreamOptionKey to set RXValue with correct type
     * @return error code, refer to @ByteAudioErrorCode
     * @attention only valid before start_stream
     */
    virtual int set_value(int key, ByteAudioValue value) = 0;

    /**
     * @brief Get Options value.
     * @param key [IN] option key, see @ByteAudioStreamOptionKey
     * @param value [OUT] pointer of RXValue
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int get_value(int key, ByteAudioValue* value) = 0;

    /**
     * @brief Start stream, apply stream format and options, will offer stream buffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int start_stream() = 0;

    /**
     * @brief Stop stream, apply stream format and options, will no longer offer stream buffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int stop_stream() = 0;

    /**
     * @brief Register see @ByteAudioInputSink for offer stream buffer.
     * @param sink [IN] refer to @ByteAudioInputSink
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_input_stream_sink(ByteAudioInputSink* sink) = 0;

    /**
     * @brief report statistic of InputStream
     * @return error code, refer to @ByteAudioInputStreamReport
     */
    virtual ByteAudioInputStreamReport get_report_stats() = 0;

    /**
     * @brief set stream sync info for send with rtp packet
     * @param stream_sync_info [IN] send value in rtp packet
     * @param info_size [IN] send value size
     * @param repeat_times [IN] repeat send time, use 0 to send 1 times
     * @return if the queue size full return false, inside the audio input the size of queue is 25
     */
    virtual int32_t set_stream_sync_info(const char* stream_sync_info, size_t info_size, size_t repeat_times) = 0;
};

/**
 * @brief Input sink for offer stream buffer external SDK/APP, register to input stream.
 */
class ByteAudioInputSink {
public:
    virtual ~ByteAudioInputSink() = default;

    /**
     * @brief Callback stream buffer from input stream.
     * @param stream [IN] handle of input stream
     * @param buf [OUT] stream buffer, refer to @ByteAudioStreamBuffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int on_push_audio_buffer(ByteAudioInputStream* stream, ByteAudioStreamBuffer& buf) = 0;
};

class ByteAudioAuxSink;
class ByteAudioAuxFrameObserver;
/**
 * @brief Aux stream, charge of mix file/pcm_stream into input/output stream.
 */
class ByteAudioAuxStream {
public:
    virtual ~ByteAudioAuxStream() = default;

    /**
     * @brief Get name of stream.
     * @return name of stream
     */
    virtual const char* get_name() = 0;

    /**
     * @brief Get id of stream.
     * @return id of stream
     * @note id is unique and defined incrementally by engine in order of time.
     */
    virtual uint32_t get_id() const = 0;

    /**
     * @brief Adjust volume gain.
     * @param gain [IN] stream volume gain, scope: 0 ~ 400 (default 100)
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_gain(int gain) = 0;

    /**
     * @brief get current volume gain.
     * @return gain value
     */
    virtual int get_gain() = 0;

    /**
     * @brief Set stream format.
     * @param stream_format [IN] see @ByteAudioStreamFormat
     * @return error code, refer to @ByteAudioErrorCode
     * @attention only valid before start_stream
     */
    virtual int set_stream_format(ByteAudioStreamFormat stream_format) = 0;

    /**
     * @brief Get stream format
     * @return current stream format
     */
    virtual ByteAudioStreamFormat get_stream_format() = 0;

    /**
     * @brief Set Options value.
     * @param key [IN] option key, see @ByteAudioStreamOptionKey
     * @param value [OUT] option value, refer to @ByteAudioStreamOptionKey to set RXValue with correct type
     * @return error code, refer to @ByteAudioErrorCode
     * @attention only valid before start_stream
     */
    virtual int set_value(int key, ByteAudioValue value) = 0;

    /**
     * @brief Get Options value.
     * @param key [IN] option key, see @ByteAudioStreamOptionKey
     * @param value [OUT] pointer of RXValue
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int get_value(int key, ByteAudioValue* value) = 0;

    /**
     * @brief Pause stream.
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int pause_stream() = 0;

    /**
     * @brief Resume stream.
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int resume_stream() = 0;

    /**
     * @brief preload stream
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int preload_stream() = 0;

    /**
     * @brief unload stream
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int unload_stream() = 0;

    /**
     * @brief Start stream, apply stream format and options.
     *        will offer stream buffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int start_stream() = 0;

    /**
     * @brief Stop stream, apply stream format and options.
     *        will no longer offer stream buffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int stop_stream() = 0;

    /**
     * @brief Register @ByteAudioAuxSink to pcm stream type aux stream.
     * @param sink [IN] refer to @ByteAudioInputSink
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_aux_stream_sink(ByteAudioAuxSink* sink) = 0;

    /**
    * @brief Register @ByteAudioAuxFrameObserver .
    * @param sink [IN] refer to @ByteAudioAuxFrameObserver
    * @return error code, refer to @ByteAudioErrorCode
    */
    virtual int set_aux_frame_observer(ByteAudioAuxFrameObserver* observer) = 0;

    /**
     * @brief Set path to file aux stream.
     * @param path [IN] set aux audio resources path
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_aux_stream_source_path(const char* path) = 0;

    /**
     * @brief Add input_stream name to aux_stream for mix.
     * @param stream_name [IN] refer to an input_stream name
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int add_input_stream_name_for_mix(const char* stream_name) = 0;

    /**
     * @brief push pcm stream to aux stream.
     * @param buffer [OUT] refer to @ByteAudioStreamBuffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int push_audio_frame(ByteAudioStreamBuffer& buffer) = 0;

    /**
     * @brief Clear input_stream name to aux_stream for mix.
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int clear_input_stream_name_for_mix() = 0;

    /**
     * @brief report statistic of AuxStream
     * @return report statistic, refer to @ByteAudioAuxStreamReport
     */
    virtual ByteAudioAuxStreamReport get_report_stats() = 0;
};

/**
 * @brief Aux sink for pull stream buffer and notify mix event, register to aux stream.
 */
class ByteAudioAuxSink {
public:
    /**
     * @brief Destructor.
     */
    virtual ~ByteAudioAuxSink() = default;

    /**
     * @brief Pull stream buffer from external SDK/APP.
     * @param stream [IN] refer to @ByteAudioAuxStream
     * @param buf [OUT] refer to @ByteAudioStreamBuffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int on_pull_audio_buffer(ByteAudioAuxStream* stream, ByteAudioStreamBuffer& buf) = 0;

    /**
     * @brief Notify external SDK/APP input mixing begin.
     * @param stream [IN] refer to @ByteAudioAuxStream
     */
    virtual void on_aux_mixing_begin(ByteAudioAuxStream* stream) = 0;
    /**
     * @brief Notify external SDK/APP input mixing end.
     * @param stream [IN] refer to @ByteAudioAuxStream
     */
    virtual void on_aux_mixing_end(ByteAudioAuxStream* stream) = 0;
    /**
     * @brief Notify aux mixing progress.
     * @param stream [IN] refer to @ByteAudioAuxStream
     * @param progress [IN] the progress of mix
     */
    virtual void on_aux_mixing_progress(ByteAudioAuxStream* stream, int64_t progress, int32_t duration) {
    }
    /**
     * @brief Notify aux start status
     * @param stream [IN] refer to @ByteAudioAuxStream
     * @param start_ok [IN] aux mix start result
     */
    virtual void on_aux_mixing_start_error(ByteAudioAuxStream* stream, bool start_ok) {
    }
};

class ByteAudioAuxFrameObserver {
public:
    /**
     * @brief Destructor.
     */
    virtual ~ByteAudioAuxFrameObserver() = default;

    virtual void on_aux_audio_frame(ByteAudioAuxStream* stream, int32_t song_id, ByteAudioStreamBuffer& buf) = 0;
};

class ByteAudioOutputSink;
class ByteAudioOutputFrameObserver;
/**
 * @brief Output stream: pull stream buffer from external SDK/APP, and decode/mix/postprocess/playout.
 */
class ByteAudioOutputStream {
public:
    /**
     * @brief Get name of stream.
     * @return name of stream
     */
    virtual const char* get_name() = 0;

    /**
     * @brief Get id of stream.
     * @return id of stream
     * @note id is unique and defined incrementally by engine in order of time.
     */
    virtual uint32_t get_id() const = 0;

    /**
     * @brief Adjust volume gain.
     * @param gain [IN] stream volume gain, scope: 0 ~ 400 (default 100)
     * @param fade_interval [IN] stream volume fade interval : default 2000ms
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_gain(int gain, int fade_interval) = 0;

    /**
    * @brief Adjust direction.
    * @param info [in], source information about the remote stream
    * @return error code, refer to @ByteAudioErrorCode
    */
    virtual int set_direction(ByteAudioSpatialRenderInfo info) = 0;

    /**
     * @brief Adjust volume gain.
     * @param gain [IN] stream volume gain, scope: 0 ~ 400 (default 100)
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_gain(int gain) = 0;

    /**
     * @brief whether mute the output of output stream, have no effects on input/aux mix
     * @param mute [IN] true: mute the output of output stream <br>
     *                  false: unmute the output of output stream
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_mute(bool mute) = 0;

    /**
     * @brief Set stream format.
     * @param stream_format [IN] see @ByteAudioStreamFormat
     * @return error code, refer to @ByteAudioErrorCode
     * @attention only valid before start_stream
     */
    virtual int set_stream_format(ByteAudioStreamFormat stream_format) = 0;

    /**
     * @brief Set Options value.
     * @param key [IN] option key, see @ByteAudioStreamOptionKey
     * @param value [IN] option value, refer to @ByteAudioStreamOptionKey to set RXValue with correct type
     * @return error code, refer to @ByteAudioErrorCode
     * @attention only valid before start_stream
     */
    virtual int set_value(int key, ByteAudioValue value) = 0;

    /**
     * @brief Get Options value.
     * @param key [IN] option key, see @ByteAudioStreamOptionKey
     * @param value [OUT] pointer of RXValue
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int get_value(int key, ByteAudioValue* value) = 0;

    /**
     * @brief Start stream, apply stream format and options.
     *        will offer stream buffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int start_stream() = 0;

    /**
     * @brief Stop stream, apply stream format and options.
     *        will no longer offer stream buffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int stop_stream() = 0;

    /**
     * @brief Register @ByteAudioOutputSink for feed stream buffer into output stream.
     * @param sink [IN] refer to @ByteAudioOutputSink
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_output_stream_sink(ByteAudioOutputSink* sink) = 0;

    /**
     * @brief Register @ByteAudioOutputFrameObserver for callback audio frame.
     * @param observer [IN] refer to @ByteAudioOutputFrameObserver
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_frame_observer(ByteAudioOutputFrameObserver* observer) = 0;

    /**
     * @brief report statistic of OutPutStream
     * @return error code, refer to @ByteAudioOutPutStreamReport
     */
    virtual ByteAudioOutputStreamReport get_report_stats() = 0;
};

/**
 * @brief Output sink pull offer stream buffer external SDK/APP, register to output stream.
 */
class ByteAudioOutputSink {
public:
    virtual ~ByteAudioOutputSink() = default;

    /**
     * @brief Feed stream buffer into output stream when this func callback
     * @param stream [IN] handle of output stream
     * @param buf [OUT] stream buffer, refer to @ByteAudioStreamBuffer
     * @param options [IN] pull options, only used for RealX jitterbuffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int on_pull_audio_buffer(ByteAudioOutputStream* stream, ByteAudioStreamBuffer& buf,
                                     ByteAudioPullBufferOptions* options) = 0;
};

/**
 * @brief audio decoded data observer for each output stream 
 */
class ByteAudioOutputFrameObserver {
public:
    /**
     * @brief Callback the decoded pcm stream buffer from output stream.
     * @param stream [IN] handle of output stream
     * @param buf [OUT] stream buffer, refer to @ByteAudioStreamBuffer
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int on_audio_frame_decoded(ByteAudioOutputStream* stream, ByteAudioStreamBuffer& buf) = 0;
};

/**
 * @brief audio engine interface, provide all engine related methods
 */
class IByteAudioEngine {
public:
    /**
     * @brief options for create_engine, no effect for now
     */
    struct CreateOptions {
        bool has_real_device_ = true;
        bool enable_uplink_ = true;
        bool enable_downlink_ = true;
        bool enable_aux_ = true;
        bool enable_share_ = true;
    };

    /**
     * @brief Get a shared intance of IByteAudioEngine <br>
     *        The reference count of the shared intance will be increased
     * @return pointer of IByteAudioEngine
     */
    static IByteAudioEngine* get_engine_instance();

    /**
     * @brief Decrease the reference count of the shared intance of IByteAudioEngine
     * @return the rest reference count of the shared intance 
     * @attention The static engine instance will be deleted when reference count equals to zero <br>
     *            If user not invoke release_engine_instance, the static engine will never be destroyed until process terminate
    */
    static int release_engine_instance();

    /**
     * @brief Create a new ByteAudio Engine.
     * @param options [IN] engine create config
     * @return pointer of IByteAudioEngine
     * @attention The instance returned from create_engine does not support realx audio device <br>
     *            and user should maintain the life cycle of this engine instace <br>
     *            If user want to use realx audio device, please use the instance returned by get_engine_instance()
     */
    BYTEAUDIO_API static IByteAudioEngine* create_engine(const CreateOptions& options);

    /**
     * @brief destroy the audio engine returned by create_engine().
     * @param engine [IN] pointer of IByteAudioEngine
     */
    BYTEAUDIO_API static void destroy_engine(IByteAudioEngine* engine);

    /**
     * @brief get the audio device manager for this engine
     * @return pointer of IByteAudioDeviceManager
     * @attention If the audio engine is created by get_engine_instance(), this point of IByteAudioDeviceManager <br>
     *            support real audio device, if created by create_engine() then will no real device ability
     */
    virtual IByteAudioDeviceManager* get_audio_device_manager() = 0;

    /**
     * @brief Set server configure.
     * @param cfg [IN] type of json string, contains server configure info
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_server_configure(const char* cfg) = 0;

    /**
     * @brief Add event handler to ByteAudio. ByteAudio can notify event to every external listener.
     * @param event_handler [IN] refer to @ByteAudioEventHandler
     */
    virtual void add_event_handler(ByteAudioEventHandler* event_handler) = 0;

    /**
     * @brief Remove event handler from ByteAudio. If once removed, ByteAudio no longer notify event to external listener
     * @param event_handler [IN] refer to @ByteAudioEventHandler
     */
    virtual void remove_event_handler(ByteAudioEventHandler* event_handler) = 0;

    /**
     * @brief Create a new input stream.
     * @param name [IN] name of stream called by external SDK/APP
     * @return handle of @ByteAudioInputStream
     * @attention The uesr needs hold the @ByteAudioInputStream handle, and must release it by destroy_input_stream after used
     */
    virtual ByteAudioInputStream* create_input_stream(const char* name) = 0;

    /**
     * @brief Destory a input stream.
     * @param input_stream [IN] handle of @ByteAudioInputStream
     */
    virtual void destroy_input_stream(ByteAudioInputStream* input_stream) = 0;

    /**
     * @brief Create a new output stream.
     * @param name [IN] name of stream called by external SDK/APP
     * @return handle of @ByteAudioOutputStream
     * @attention The external needs hold the @ByteAudioOutputStream handle, and must release it by destroy_output_stream after used
     */
    virtual ByteAudioOutputStream* create_output_stream(const char* name) = 0;

    /**
     * @brief Destory a output stream.
     * @param output_stream [IN] handle of @ByteAudioOutputStream
     */
    virtual void destroy_output_stream(ByteAudioOutputStream* output_stream) = 0;

    /**
     * @brief Create a new aux stream.
     * @param name [IN] name of stream called by external SDK/APP
     * @return handle of @ByteAudioAuxStream
     * @attention The external needs hold the @ByteAudioAuxStream handle, and must release it by destroy_aux_stream after used
     */
    virtual ByteAudioAuxStream* create_aux_stream(const char* name) = 0;

    /**
     * @brief Destory a aux stream.
     * @param aux_stream [IN] handle of @ByteAudioAuxStream
     */
    virtual void destroy_aux_stream(ByteAudioAuxStream* aux_stream) = 0;

    /**
     * @brief set mac device id for screen audio capture.
     * @param guid [IN] the guid indicates a device unique id
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_screen_device_id(const char* guid) = 0;

    /**
     * @brief Enable/Disable screen audio capture.
     * @param enable [IN] whether to enable or disable screen audio capture (default disabled).
     * @param is_external_source [IN] whether if external screen source.
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int enable_screen_capture(bool enable, bool is_external_source = false) = 0;

    /**
     * @brief Push share audio buffer for audio record in ios and android.
     * @param buffer [IN] stream buffer for push data. ByteAudio will copy memory.
     * @return error code, refer to @ByteAudioErrorCode
     * @attention only valid when enable_screen_capture() set true
     */
    virtual int push_external_screen_buffer(ByteAudioStreamBuffer* buffer) = 0;

    /**
     * @brief register external filter process sink for audio preprocess, this filter is used after headset ear monitor.
     * @param filter [IN] the callback sink for usage of external process.
     * @param position [IN] the position of filter
     */
    virtual void register_audio_filter(ByteAudioFilterPosition position, ByteAudioFilter* filter) = 0;

    /**
     * @brief unregister external filter process sink for audio preprocess.
     * @param filter [IN] the callback sink for usage of external process.
     * @param position [IN] the position of filter
     */
    virtual void unregister_audio_filter(ByteAudioFilterPosition position, ByteAudioFilter* filter) = 0;

    /**
     * @brief Set audio mode strategy table
     * @param table [IN] the strategy table of audio mode
     */
    virtual int set_audio_mode_strategy(const ByteAudioModeStrategyTable& table) = 0;

    /**
     * @brief get engine input report statistics
     * @return report statistics, refer to @ByteAudioEngineInputReport
     */
    virtual ByteAudioEngineInputReport get_engine_input_report() = 0;

    /**
     * @brief get engine output report statistics
     * @return report statistics, refer to @ByteAudioEngineOutputReport
     */
    virtual ByteAudioEngineOutputReport get_engine_output_report() = 0;

    /**
     * @brief set optional values to engine.
     * @param key [IN] option key, defined in private interface. refer to @ByteAudioEngineOptionKey
     * @param value [IN] value to be set.
     * @return error code, refer to @ByteAudioErrorCode.
     * @note valid at all times.
     */
    virtual int set_value(int key, ByteAudioValue value) = 0;

    /**
     * @brief get an engine key value.
     * @param key [IN] option key, defined in private interface. refer to @ByteAudioEngineOptionKey
     * @param value [IN] value to be set.
     * @return error code, refer to @ByteAudioErrorCode.
     * @note valid at all times.
     */
    virtual int get_value(int key, ByteAudioValue* value) = 0;

    /**
     * @brief get the size of the key value in bytes
     * @param key [IN] option key, defined in private interface. refer to @ByteAudioEngineOptionKey
     * @param size [OUT] size of the memory about the key
     * @return error code, refer to @ByteAudioErrorCode.
     * @note valid at all times.
     */
    virtual int get_value_size(int key, uint32_t* size) = 0;

    /**
     * @brief Stop push reference buffer of priority
     * @param priority [IN] larger value has a higher priority, lower priority push will ignore when higher priority exists.
     * @return error code, 0: success
     */
    virtual int stop_push_external_reference_buffer(size_t priority = 0) = 0;

    /**
     * @brief Push reference buffer for the front aec.
     * @attention only valid when aec scene set 2
     * @param buffer [IN] stream buffer for push data. ByteAudio will copy memory.
     * @param priority [IN] larger value has a higher priority, lower priority push will ignore when higher priority exists.
     * @return error code, 0: success
     */
    virtual int push_external_reference_buffer(size_t trackId, ByteAudioStreamBuffer& buffer, size_t priority = 0) = 0;

    /**
     * @brief set audio sample callback
     * @param context [IN] sample register instance
     * @param callback [IN] static callback method
     */
    virtual void set_audio_sample_callback(void* context, void (*callback)(void*, int, const char*)) = 0;

    /**
     * @brief start audio sample
     * @param path: the folder to contain the dump files
     * @param mode: mode, 0 for standard mode ,i.e. only dump AEC_in, before_encoder and mix_out; 100 for full mode. dump as possible as it can
     * @return error code
     */
    virtual int start_audio_sample(const char* path, AudioSampleConfigure config) = 0;

    /**
     * @brief stop audio sample
     * @return error code
     */
    virtual int stop_audio_sample() = 0;
};

BYTEAUDIO_API IByteAudioEngine* get_engine_instance();

BYTEAUDIO_API int release_engine_instance();

BYTEAUDIO_API void set_engine_context(void* env, void* context);

}  
