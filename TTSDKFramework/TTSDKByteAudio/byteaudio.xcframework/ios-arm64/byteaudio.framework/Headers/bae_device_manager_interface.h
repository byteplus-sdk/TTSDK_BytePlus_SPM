/**
 * @brief audio device manager function
 * @file  bae_device_manager_interface.h
 */
#pragma once

#ifdef WIN32
#define BYTEAUDIO_API __declspec(dllexport)
#else
#define BYTEAUDIO_API __attribute__((__visibility__("default")))
#endif

#include "bae_defines.h"
#include "bae_value.h"

namespace bae {
/**
 * @brief audio device manager interface, provide all device related method 
 */
class IByteAudioDeviceManager {
public:
    /**
     * @brief Get the num of available devices <br>
     *        affected on mac and windows
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @return the number of available devices, see @ByteAudioErrorCode.
     */
    virtual int get_devices_num(ByteAudioDeviceType device_type) = 0;

    /**
     * @brief Select device by device type and guid <br>
     *        affected on mac and windows
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @param guid [IN] the guid indicates a device unique id
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int set_device(ByteAudioDeviceType device_type, const char* guid) = 0;

    /**
     * @brief whether to follow os default playback device <br>
     *        affected on mac and windows
     * @param followed [IN] if true byteaudio will follow to system default device changed.
     * @note  if follow system, set_device will be ignored if called.
     */
    virtual void follow_system_playback_device(bool followed) = 0;

    /**
     * @brief whether to follow os default capture device <br>
     *        affected on mac and windows
     * @param followed [IN] if true byteaudio will follow to system default device changed.
     * @note  if follow system, set_device will be ignored if called.
     */
    virtual void follow_system_capture_device(bool followed) = 0;

    /**
     * @brief Get device name and guid by device type and index <br>
     *        affected on mac and windows
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @param index [IN] the index of a device which called want to query
     * @param name [OUT] the derieved device name wanted by caller
     * @param guid [OUT] the derieved device guid wanted by caller
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int get_device_by_index(ByteAudioDeviceType device_type, int index, char name[MAX_INFO_STRING_SIZE],
                                    char guid[MAX_INFO_STRING_SIZE]) = 0;

    /**
     * @brief Get device name and guid by device type and option <br>
     *        affected on mac and windows
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @param option [IN] the option of a device which want to query, e.g. current/system_default/communication
     * @param name [OUT] the derieved device name wanted by caller
     * @param guid [OUT] the derieved device guid wanted by caller
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int get_device_by_option(ByteAudioDeviceType device_type, ByteAudioDeviceOption option,
                                     char name[MAX_INFO_STRING_SIZE], char guid[MAX_INFO_STRING_SIZE]) = 0;

    /**
     * @brief Get explicit device info by device type and guid <br>
     *        affected on mac and windows
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @param guid [IN] the guid indicates a device
     * @param info [OUT] the derieved explicit info of device
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int get_device_info(ByteAudioDeviceType device_type, const char* guid, ByteAudioDeviceInfo* info) = 0;

    /**
     * @brief check device active state, only active device can be used <br>
     *        affected on mac and windows
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @param guid [IN] the guid indicates a device
     * @return kByteAudioSuccess - device active
     *         others - device abnormal
     */
    virtual int check_device_active(ByteAudioDeviceType device_type, const char* guid) = 0;

    /**
     * @brief Start current device <br>
     *        affected on all platform
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @note Only for Video Conference for now
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int start_device(ByteAudioDeviceType device_type) = 0;

    /**
     * @brief Stop current device <br>
     *        affected on all platform
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @note Only for Video Conference for now
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int stop_device(ByteAudioDeviceType device_type) = 0;

    /**
     * @brief Set the given volume to the current capture/render/share device <br>
     *        affected on mac and windows
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @param volume [IN] integer, the value of volume the caller want to set to the device, range[0, 255]
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int set_volume(ByteAudioDeviceType device_type, int volume) = 0;

    /**
     * @brief Get the volume of the current capture/render/share device <br>
     *        affected on mac and windows
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @param volume [OUT] pointer to integer, the value of volume derieved from current device
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int get_volume(ByteAudioDeviceType device_type, int* volume) = 0;

    /**
     * @brief Mute the current capture/render/share device or not <br>
     *        affected on mac and windows
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @param mute [OUT] indicated that to mute or not to mute
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int set_mute(ByteAudioDeviceType device_type, bool mute) = 0;

    /**
     * @brief Get the mute status of the current capture/render/share device <br>
     *        affected on mac and windows
     * @param device_type [IN] indicate the type of device, e.g. capture/render/share, see @ByteAudioDeviceType
     * @param mute [OUT] pointer to bool, the state of mute derieved from current device
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int get_mute(ByteAudioDeviceType device_type, bool* muted) const = 0;

    /**
     * @brief Enable mobile route to specific routing device <br>
     *        affected on iOS and Android
     * @param routing [IN] expected audio routing see @ByteAudioRouting
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int set_audio_route(ByteAudioRouting routing) = 0;

    /**
     * @brief Enable mobile route to speakerphone <br>
     *        affected on iOS and Android
     * @param routing [IN]  param only be kByteAudioRoutingEarpiece or kByteAudioRoutingSpeakerPhone valid.
     */
    virtual int set_default_audio_route(ByteAudioRouting routing) = 0;

    /**
     * @brief Enable/disable capture or render external audio source
     * @attention only valid when has no streams
     * @param device_type: capture or render type
     * @param enable: enable or disable external audio source
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int set_external_audio_device(ByteAudioDeviceType device_type, bool enable) = 0;

    /**
     * @brief Push external audio buffer for audio record in external audio source.
     * @attention only valid when external audio source  is enabled
     * @param buffer stream buffer for push data. ByteAudio will copy memory.
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int push_external_audio_buffer(ByteAudioStreamBuffer* buffer) = 0;

    /**
     * @brief Pull external audio buffer for audio playout in external audio source.
     * @attention only valid when external audio source is enabled
     * @param buffer stream buffer for pull data. ByteAudio write memory in buffer.
     * @return error code, refer to @ByteAudioErrorCode
     */
    virtual int pull_external_audio_buffer(ByteAudioStreamBuffer* buffer) = 0;

    /**
     * @brief get current playback device
     * @return current using device see @ByteAudioRouting
     */
    virtual ByteAudioRouting get_audio_route() = 0;

    /**
     * @brief Increase reference count of enable audio router control <br>
     *        If the reference count > 0, audio route in byteaudio controll will be started <br>
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int add_enable_audio_route_reference() = 0;

    /**
     * @brief Decrease the reference count of enable audio router control <br>
     *        If the reference count equals to 0, audio route in byteaudio controll will be stopped <br>
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int remove_enable_audio_route_reference() = 0;

    /**
     * @brief Set iOS external audio session configuration.
     * @param category [IN] AVAudioSessionCategory
     * @param category_options [IN] AVAudioSessionCategoryOptions
     * @param mode [IN] AVAudioSessionMode
     * @return the result of api call, see @ByteAudioErrorCode.
     * @note only valid on iOS
     */
    virtual int set_ios_external_audio_session_configuration(const char* category, int category_options,
                                                             const char* mode) = 0;
    
    /**
     * @brief set the audio session custom category option in iOS
     * @param [in] option: category_option with JSON format
     * @return the result of api call, see @ByteAudioErrorCode.
     * @note only valid on iOS
     */
    virtual int set_ios_audio_session_option(const char* option) = 0;

    /**
     * @brief init ear monitor that can hear what you said.
     * @note only valid on Android.
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int init_hardware_ear_monitor() = 0;

    /**
     * @brief set optional values to device manager.
     * @attention valid at run times.
     * @param device_type [IN] audio device type
     * @param key [IN] option key, refer to `ByteAudioDeviceConfigKey`.
     * @param value [IN] value to be set.
     * @return the result of api call, see @ByteAudioErrorCode.
     */
    virtual int set_value(ByteAudioDeviceType device_type, int key, ByteAudioValue value) = 0;
};
}  
