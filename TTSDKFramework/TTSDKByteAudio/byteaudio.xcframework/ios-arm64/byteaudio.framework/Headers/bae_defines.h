/**
 * @brief defines for audio function
 * @file  bae_defines.h
 */
#pragma once

#ifdef WIN32
#define BYTEAUDIO_API __declspec(dllexport)
#else
#define BYTEAUDIO_API __attribute__((__visibility__("default")))
#endif
#include <stdint.h>
namespace bae {
const unsigned int MAX_INFO_STRING_SIZE = 512;
/**
 * @brief ByteAudio error code.
 */
enum ByteAudioErrorCode {
    /**
     * @brief success <br>
     *        affected on all platforms
     */
    kByteAudioSuccess = 0,

    /**
     * @brief general failure <br>
     *        affected on all platforms
     * @note notify user error message if need.
     */
    kByteAudioFailure = -1,

    /**
     * @brief failure of invalid param <br>
     *        affected on all platforms
     */
    kByteAudioInvalidParam = -2,

    /**
     * @brief failure of wrong state <br>
     *        affected on all platforms
     */
    kByteAudioWrongState = -3,

    /**
     * @brief failure of no frame <br>
     *        affected on all platforms
     */
    kByteAudioNoFrame = -4,

    /**
     * @brief failure of not implemented <br>
     *        affected on all platforms
     */
    kByteAudioNotImplemented = -5,

    /**
     * @brief don't have permission to use microphone <br>
     *        affected on all platforms
     * @note  windows <br>
     *        We will get this error when we try to start capture in microphone. It starts since Windows 10 build 17063 <br>
     *        mac/iOS/Android <br>
     *        we need apply permission through App settings.
     * @attention it must promote to user that microphone need to be granted to access from system.
     */
    kByteAudioNoPermission = -6,

    /**
     * @brief failure of resource unavailable <br>
     *        affected on all platforms
     */
    kByteAudioResourceLimited = -7,

    /**
     * @brief set a device which has been plugged out <br>
     *        affected on mac and windows
     * @note  notify user error message if need <br>
     *        pop warning, indicating that the device has been removed, try another device
     */
    kByteAudioDeviceNotExists = -8,

    /**
     * @brief failure of device not support format <br>
     *        affected on all platforms
     * @note  notify user error message if need
     */
    kByteAudioDeviceFormatNotSupport = -9,

    /**
     * @brief general warning, some API return failure, but it doesn't affect function <br>
     *        affected on all platforms
     * @note  needn't take action
     */
    kByteAudioWarning = -10,

    /**
     * @brief no device in system <br>
     *        affected on mac and windows
     * @note  it must notify user that no microphone in system, remote side can't hear him <br>
     *        ask user to plug in another device
     */
    kByteAudioDeviceNoDevice = -11,

    /**
     * @brief device can't be used. <br>
     *        affected on mac and windows
     * @note  it must promote to user select another device to join meeting
     */
    kByteAudioDeviceCannotUse = -12,

    /**
     * @brief it meets system error when calling intializing device <br>
     *        affected on mac and windows
     * @note  it must promote to user select another device to join meeting
     */
    kByteAudioDeviceInitFailed = -13,

    /**
     * @brief it meets system error when starting intializing device. <br>
     *        affected on mac and windows
     * @note it must promote to user select another device to join meeting or restart the call.
     */
    kByteAudioDeviceStartFailed = -14,

    /**
     * @brief find microphone in system, but it failes when try to start capture due to coreaudio's active function <br>
     *        affected on windows
     * @note  choose another deivce <br>
     *        exit and restart the call <br>
     *        restart machine if 1&2 doesn't work
     */
    kByteAudioDeviceCoreAudioActiveError = -15,

    /**
     * @brief find device in system, but it failes when try to start due to coreaudio's initialization function <br>
     *        affected on windows
     * @note  choose another deivce <br>
     *        exit and restart the call <br>
     *        restart machine if 1&2 doesn't work <br>
     */
    kByteAudioDeviceCoreAudioInitError = -16,

    /**
     * @brief find device in system, but it failes when try to start open, intialize, get format due to service error <br>
     *        affected on windows
     * @note  suggest to restart machine.
     */
    kByteAudioDeviceCoreAudioServiceError = -17,

    /**
     * @brief device is occupied by other apps <br>
     *        affected on all platforms
     * @note  promote user that device is occupied by other APPs. Ask user to quit suspicious Apps.
     */
    kByteAudioDeviceSessionDisconnectedByExclusiveMode = -18,

    /**
     * @brief it meets system error when stopping device <br>
     *        affected on all platforms
     */
    kByteAudioDeviceStopFailed = -19,

    /**
     * @brief it meets system error when creating volume mute object <br>
     *        affected on mac and windows
     * @note  pop warning, indicating cannot do mute/unmute
     */
    kByteAudioDeviceCannotMute = -20,

    /**
     * @brief it meets system error when creating volume object <br>
     *        affected on mac and windows
     * @note  pop warning, indicating cannot adjust volume
     */
    kByteAudioDeviceCannotAdjustVolume = -21,

    /**
     * @brief android device's playback mode is not in communication mode <br>
     *        affected on Android
     */
    kByteAudioDeviceNotCommunicationMode = -22,

    /**
     * @brief property changed in system, such as format, signal processing <br>
     *        affected on mac and windows
     * @note  byteaudio will restart capture or playback internal
     */
    kByteAudioDevicePropertyChanged = -23,

    /**
     * @brief device is in background <br>
     *        affected on iOS and Android
     */
    kByteAudioDeviceInBackGround = -24,

    /**
     * @brief audio unit set property failed <br>
     *        affect on iOS
     */
    kByteAudioDeviceAudioUnitSetPropertyFailed = -25,

    /**
     * @brief it opens device successfully, but it can't get system callbacks in run-time <br>
     *        byteaudio will restart internal, but still failed <br>
     *        affected on all platforms
     * @note  promote notification that remote can't hear him due to it can't capture data from microphone if role is record <br>
     *        promote notification that he can't hear remote due to it can't play to speaker if role is playback <br>
     *        choose another device <br>
     *        restart the call <br>
     */
    kByteAudioDeviceNoCallback = -100,

    /**
     * @brief system audio data callbacks frame rate too fast <br>
     *        affected on all platforms
     * @note  try another device or restart machine
     */
    kByteAudioDeviceTooFast = -101,

    /**
     * @brief system audio data callbacks frame rate too slow <br>
     *        affected on all platforms
     * @note  try another device or restart machine
     */
    kByteAudioDeviceTooSlow = -102,

    /**
     * @brief notify when Android detect record silenced by the audio framework due to concurrent capture policy <br>
     *        available api 29 <br>
     *        affected on Android
     */
    kByteAudioDeviceAndroidSilencedBySysWarning = -103,

    /**
     * @brief the notify when android detect record silenced dismiss by the audio framework due to concurrent capture policy <br>
     *        available api 29 <br>
     *        affected on Android
     */
    kByteAudioDeviceAndroidSilencedBySysWarningDisappear = -104,

    /**
     * @brief byteaudio detect acoustic echo is leaked <br>
     *        affected on all platforms
     */
    kByteAudioDiagnoseLeakEcho = -200,

    /**
     * @brief byteaudio detect audio captured data is clipped <br>
     *        affected on all platforms
     */
    kByteAudioDiagnoseClipping = -201,

    /**
     * @brief byteaudio detect audio captured data is too noisy <br>
     *        affected on all platforms
     */
    kByteAudioDiagnoseLowSNR = -202,

    /**
     * @brief  byteaudio detect audio captured data insert muted frame <br>
     *         affected on all platforms
     */
    kByteAudioDiagnoseCaptureInsertSilence = -203,

    /**
     * @brief  byteaudio detect audio captured data all muted frame <br>
     *         affected on all platforms
     */
    kByteAudioDiagnoseCaptureSilence = -204,

    /**
     * @brief  byteaudio detect audio captured data all muted frame disappear <br>
     *         affected on all platforms
     */
    kByteAudioDiagnoseCaptureSilenceDisappear = -205,

    /**
     * @brief byteaudio detect acoustic howling <br>
     *        affected on all platforms
     */
    kByteAudioDiagnoseHowling = -206,

    /**
     * @brief byteaudio detect audio captured data is messy <br>
     *        affected on all platforms
     */
    kByteAudioDiagnoseMessySound = -207,

    /**
     * @brief byteaudio pre meeting echo detected <br>
     *        affected on all platforms
     */
    kByteAudioDiagnoseEchoDetected = -208,

    /**
     * @brief byteaudio virtual boost detected <br>
     *        affected on windows and mac
     */
    kByteAudioDiagnoseCaptureTooLow = -209,


    /**
     * @brief byteaudio audio route set_audio_route results callback code, route to <br>
     *        non built-in device except in communication scenario <br>
     *        affected on Android / IOS
     */
    kByteAudioRouteInvalidScenario = -300,

    /**
     * @brief byteaudio audio route set_audio_route results callback code, route to <br>
     *        dst-device but device not exists <br>
     *        affected on Android
     */
    kByteAudioRouteNotExists = -301,

    /**
     * @brief byteaudio audio route set_audio_route results callback code, route to <br>
     *        dst-device but system limits <br>
     *        affected on IOS
     */
    kByteAudioRouteFailedByPriority = -302,

    /**
     * @brief byteaudio audio route set_audio_route results callback code, route to <br>
     *        dst-device but no any playback or capture started <br>
     *        affected on Android / IOS
     */
    kByteAudioRouteDeviceNotStart = -303,

    /**
     * @brief byteaudio engine not support pipeline according to config setting
     */
    kByteAudioMockPipelineNotSupport = -306,
};

/**
 * @brief ByteAudio event key indicating a special event used for on_event callback method <br>
 */
enum ByteAudioEventKey {
    /**
     * @brief notify audio route changed <br>
     *        code: new route. refer to @ByteAudioRouting <br>
     *        msg: change reason <br>
     *        affected on iOS and Android
     */
    kByteAudioEventRouteChanged = 1000,

    /**
     * @brief notify audio interruption begin <br>
     *        affected on iOS
     * @note  audio capture and playback will stop
     */
    kByteAudioEventInterruptionBegin = 1001,

    /**
     * @brief notify audio interruption end <br>
     *        affected on iOS
     * @note  audio capture and playback will continue if needed
     */
    kByteAudioEventInterruptionEnd = 1002,

    /**
     * @brief notify audio media server terminate <br>
     *        affected on iOS
     * @note  audio capture and playback will stop
     */
    kByteAudioEventMediaServerTerminate = 1003,

    /**
     * @brief notify audio media server reset <br>
     *        affected on iOS
     * @note  audio capture and playback will continue if needed
     */
    kByteAudioEventMediaServerReset = 1004,

    /**
     * @brief notify switch to media mode when screen captured to avoid interrupt background screen capture <br>
     *        affected on iOS
     */
    kByteAudioEventScreenCaptureMediaMode = 1005,

    /**
     * @brief notify audio device restart event <br>
     *        affected on all platform
     */
    kByteAudioEventDeviceRestart = 1006,

    /**
     * @brief engine restart current record device three times, but the device still work badly, thus report the fail <br>
     *        affected on all platform
     */
    kByteAudioEventRecordDeviceRestartFail = 1007,

    /**
     * @brief engine restart current playout device three times, but the device still work badly, thus report the fail <br>
     *        affected on all platform
     */
    kByteAudioEventPlayoutDeviceRestartFail = 1008,

    /**
     * @brief record start event <br>
     *        code: 0 success, other: error see @ByteAudioErrorCode <br>
     *        affected on all platform
     */
    kByteAudioEventRecordingStart = 1100,

    /**
     * @brief record first frame callback <br>
     *        msg: time_since_start(milliseconds) <br>
     *        affected on all platform
     */
    kByteAudioEventRecordingFirstCallback = 1101,

    /**
     * @brief record no frame error <br>
     *        msg: check_time_seconds, start time out(seconds) <br>
     *        affected on all platform
     */
    kByteAudioEventRecordingNoCallbackError = 1102,

    /**
     * @brief record stop event <br>
     *        code: 0 success, other: error see @ByteAudioErrorCode <br>
     *        affected on all platform
     */
    kByteAudioEventRecordingStop = 1103,

    /**
     * @brief record stream interrupt error <br>
     *        affected on all platform
     */
    kByteAudioEventRecordingStreamError = 1104,

    /**
     * @brief record frame silence notify <br>
     *        affected on all platform
     */
    kByteAudioEventRecordingSilence = 1105,

    /**
     * @brief playout start event <br>
     *        code: 0 success, other: error see @ByteAudioErrorCode <br>
     *        affected on all platform
     */
    kByteAudioEventPlayoutStart = 1200,

    /**
     * @brief playout first frame callback <br>
     *        msg: time_since_start, start delay(milliseconds) <br>
     *        affected on all platform
     */
    kByteAudioEventPlayoutFirstCallback = 1201,

    /**
     * @brief playout no frame error <br>
     *        msg: check_time_seconds, start time out(seconds) <br>
     *        affected on all platform
     */
    kByteAudioEventPlayoutNoCallbackError = 1202,

    /**
     * @brief playout stop event <br>
     *        code: 0 success, other: error see @ByteAudioErrorCode <br>
     *        affected on all platform
     */
    kByteAudioEventPlayoutStop = 1203,

    /**
     * @brief playout stream interrupt error <br>
     *        affected on all platform
     */
    kByteAudioEventPlayoutStreamError = 1204,

    /**
     * @brief frst audio frame recorded of input stream <br>
     *        code: the id of stream <br>
     *        affected on all platform
     */
    kByteAudioEventInputStreamFirstRecorded = 2000,

    /**
     * @brief frst audio frame encoded of input stream <br>
     *        code: the id of stream <br>
     *        affected on all platform
     */
    kByteAudioEventInputStreamFirstEncoded = 2001,

    /**
     * @brief audio frame encode failed of input stream <br>
     *        code: the id of stream <br>
     *        affected on all platform
     */
    kByteAudioEventInputStreamEncodeFailed = 2002,

    /**
     * @brief first audio frame decoded of output stream <br>
     *        code: the id of stream <br>
     *        affected on all platform
     */
    kByteAudioEventOutputStreamFirstDecoded = 4000,

    
    
    

    /**
     * @brief system default record device changed <br>
     *        affected on mac and windows
     */
    kByteAudioEventRecordingSystemDefaultChanged = 5000,

    /**
     * @brief communication default record device changed <br>
     *        affected on mac and windows
     */
    kByteAudioEventRecordingCommDefaultChanged = 5101,

    /**
     * @brief record device add <br>
     *        affected on mac and windows
     */
    kByteAudioEventRecordingDeviceAdd = 5102,

    /**
     * @brief record device remove <br>
     *        affected on mac and windows
     */
    kByteAudioEventRecordingDeviceRemove = 5103,

    /**
     * @brief system default playout device changed <br>
     *        affected on mac and windows
     */
    kByteAudioEventPlayoutSystemDefaultChanged = 5104,

    /**
     * @brief communication default playout device changed <br>
     *        affected on mac and windows
     */
    kByteAudioEventPlayoutCommDefaultChanged = 5105,

    /**
     * @brief playout device add <br>
     *        affected on mac and windows
     */
    kByteAudioEventPlayoutDeviceAdd = 5106,

    /**
     * @brief playout device remove <br>
     *        affected on mac and windows
     */
    kByteAudioEventPlayoutDeviceRemove = 5107,

    /**
     * @brief whether is white list device (hit whitelist config). <br>
     *        affected on mac and windows  for rooms
     */
    kByteAudioEventWhiteListDevice = 5108,

    /**
     * @brief record device volume changed <br>
     *        affected on mac and windows
     */
    kByteAudioEventRecordingDeviceVolumeChanged = 5110,

    /**
     * @brief playout device volume changed <br>
     *        affected on mac and windows
     */
    kByteAudioEventPlayoutDeviceVolumeChanged = 5111,

    /**
     * @brief Audio session info report <br>
     *        affected on Android
     */
    kByteAudioEventAudioSessionInfoUpdated = 5112,

    /**
     * @brief Audio device related event report <br>
     *        affected on all platform
     */
    kByteAudioDeviceEventReport = 5200,

    /**
     * @brief Audio device support hardware earback or not <br>
     *        affected on Android
     */
    kByteAudioDeviceEventSupportHardwareEarback = 5201,

    /**
     * @brief Audio dump event report <br>
     *        affected on all platform
     */
    kByteAudioDumpEventReport = 5202,

    /**
     * @brief Audio device hardware earback released <br>
     *        affected on Android
     */
    kByteAudioDeviceEventHardwareEarbackReleased = 5203,

    /**
     * @brief Audio Model download message <br>
     *        affected on all platform
     */
    kByteAudioModelDownload = 5300,

    /**
     * @brief Audio System API releated event report <br>
     *        affected on mac and windows
     */
    kByteAudioSystemAPIEventReport = 5500,

    /**
     * @brief Audio System API freeze <br>
     *        affected on mac and windows
     * @note  freeze when invoke system audio api, the device thread will be blocked
     */
    kByteAudioSystemAPIEventReportTimeOut = 5501,

    /**
     * @brief invalid event key
     */
     kByteAudioEventKeyInvalid = 1000000,
};

/**
 * @brief ByteAudio codec type supported.
 */
enum ByteAudioCodecType {
    /**
     * @brief null
     */
    kByteAudioCodecNull = 0,

    /**
     * @brief pcm
     */
    kByteAudioCodecPCM = 10000,

    /**
     * @brief opus
     */
    kByteAudioCodecOpus = 10001,

    /**
     * @brief g711-a
     */
    kByteAudioCodecG711A = 10002,

    /**
     * @brief g711-u
     */
    kByteAudioCodecG711U = 10003,

    /**
     * @brief aac
     */
    kByteAudioCodecAAC = 10004,

    /**
     * @brief aac adts format
     */
    kByteAudioCodecAACAdts = 10005,

    /**
     * @brief g722.1
     */
    kByteAudioCodecG722_1 = 10006,

    /**
     * @brief g722
     */
    kByteAudioCodecG722 = 10007,

    /**
     * @brief invalid audio codec type
     */
    kByteAudioCodecInvalid = 10008,
};

/**
 * @brief ByteAudio aac transport type
 */
enum ByteAudioAACTransType {
    /**
     * @brief raw type
     */
    kByteAudioTTRAW = 0,

    /**
     * @brief adts type
     */
    kByteAudioTTADTS = 1,

    /**
     * @brief adif type
     */
    kByteAudioTTADIF = 2,

    /**
     * @brief latm_mcp1 type
     */
    kByteAudioTTLATM_MCP1 = 3,

    /**
     * @brief latm_mcp0 type
     */
    kByteAudioTTLATM_MCP0 = 4,

    /**
     * @brief invalid type
     */
    kByteAudioTTInvalid
};

/**
 * @brief ByteAudio routing descrption on iOS and Android
 */
enum ByteAudioRouting {
    /**
     * @brief default audio routing
     */
    kByteAudioRoutingDefault = -1,

    /**
     * @brief headset
     */
    kByteAudioRoutingHeadset = 1,

    /**
     * @brief earpiece
     */
    kByteAudioRoutingEarpiece = 2,

    /**
     * @brief speaker
     */
    kByteAudioRoutingSpeakerPhone = 3,

    /**
     * @brief headset bluetooth
     */
    kByteAudioRoutingHeadsetBluetooth = 4,

    /**
     * @brief usb-headset
     */
    kByteAudioRoutingHeadsetUSB = 5,
};

/**
 * @brief Audio device layer.
 */
enum ByteAudioDeviceLayer {
    kByteAudioLayerPlatformDefaultAudio = 0,
    kByteAudioLayerWindowsCoreAudio = 1,
    kByteAudioLayerWindowsCoreAudio2 = 2,
    kByteAudioLayerLinuxAlsaAudio = 3,
    kByteAudioLayerLinuxPulseAudio = 4,
    kByteAudioLayerAndroidJavaAudio = 5,
    kByteAudioLayerAndroidOpenSLESAudio = 6,
    kByteAudioLayerAndroidJavaInputAndOpenSLESOutputAudio = 7,
    kByteAudioLayerAndroidAAudioAudio = 8,
    kByteAudioLayerAndroidJavaInputAndAAudioOutputAudio = 9,
    kByteAudioLayerMacHALAudio = 10,
    kByteAudioLayerMacAudioUnitAudio = 11,
    kByteAudioLayerIOSAudioSoloUnitAudio = 12,
    kByteAudioLayerIOSAudioDualUnitAudio = 13,
    kByteAudioLayerDummyAudio = 14,
    kByteAudioLayerPlatformExternalAudio = 15,
};

/**
 * @brief ByteAudio device type
 */
enum ByteAudioDeviceType {
    /**
     * @brief unknown
     */
    kByteAudioDeviceUnknown = -1,

    /**
     * @brief render device
     */
    kByteAudioRenderDevice = 0,

    /**
     * @brief capture device
     */
    kByteAudioCaptureDevice = 1,

    /**
     * @brief share device <br>
     * @note  valid on mac and windows
     */
    kByteAudioShareDevice = 2,
};

/**
 * @brief Get audio device with option <br>
 *        affected on mac and windows
 */
enum ByteAudioDeviceOption {
    /**
     * @brief the opening device currently
     */
    kByteAudioCurrentUseDevice = 0,

    /**
     * @brief the system default device
     */
    kByteAudioSystemDefaultDevice,

    /**
     * @brief the communication default device
     * @note  only valid on windows
     */
    kByteAudioCommunicationDefaultDevice,
};

/**
 * @brief Audio device state <br>
 *        affected on mac and windows
 */
enum ByteAudioDeviceStateType {
    /**
     * @brief can't get this device state
     */
    kByteAudioDeviceStateUnknown = -1,

    /**
     * @brief device is active
     */
    kByteAudioDeviceStateActive = 1,

    /**
     * @brief device is disabled
     */
    kByteAudioDeviceStateDisabled = 2,

    /**
     * @brief device is not present
     */
    kByteAudioDeviceStateNotPresent = 4,

    /**
     * @brief device is unplugged
     */
    kByteAudioDeviceStateUnplugged = 8
};

/**
 * @brief Audio device generic config.
 */
enum ByteAudioDeviceConfigKey {
    /**
     * @brief unknown config, won't handle
     */
    kByteAudioUnknownConfig = -1,
    /**
     * @brief mute audio unit capture data in vpio mode, the microhpone icon disappear after ios 14 <br>
     *        affected on iOS <br>
     *        affected device type: kByteAudioCaptureDevice
     * @note  only valid in voice processing io mode
     */
    kByteAudioUnitMuteInput = 1000,

    /**
     * @brief bypass all voice processing in vpio mode <br>
     *        affected on iOS <br>
     *        affected device type: kByteAudioCaptureDevice
     * @note  only valid in voice processing io mode
     */
    kByteAudioUnitByPassProcessing = 1001,

    /**
     * @brief when virtual driver installing, no need to restart current device <br>
     *        affected on mac <br>
     *        affected device type: kByteAudioShareDevice
     */
    kByteAudioPassRestartProcessing = 1002,

    /** @brief capture dmo mode need render device guid <br>
     *         affected on windows <br>
     *         affected device type: kByteAudioCaptureDevice
     */
    kByteAudioDmoSettingsRenderDevice = 1003,

    /**
     * @brief whether use external soloAmbient/Ambient category when only play for enable ios silence mode in game scene <br>
     *        affected on iOS <br>
     *        affected device type: kByteAudioCaptureDevice
     */
    kEngineOptIOSOnlyPlayEnableSilenceMode = 1004,

    /** @brief bypasses all signal processing of the audio device <br>
     *         affected on windows <br>
     *         affected device type: kByteAudioCaptureDevice
     */
    kByteAudioByPassProcessingWin = 1005,

    /** @brief set the system default device <br>
     *         affected on mac <br>
     *         affected device type: kByteAudioCaptureDevice, kByteAudioRenderDevice
     */
    kByteAudioSetSysDefaultDevice = 1006,
};

/**
 * @brief Audio voice effect type
 */
enum ByteAudioVoiceType : int {
    /**
     * @brief original voice effect
     */
    kByteAudioVoiceOriginal = 0,

    /**
     * @brief giant voice effect
     */
    kByteAudioVoiceGiant = 1,

    /**
     * @brief chipmunk voice effect
     */
    kByteAudioVoiceChipmunk = 2,

    /**
     * @brief minionst voice effect
     */
    kByteAudioVoiceMinionst = 3,

    /**
     * @brief vibrato voice effect
     */
    kByteAudioVoiceVibrato = 4,

    /**
     * @brief robot voice effect
     */
    kByteAudioVoiceRobot = 5,

    /**
     * @brief female giant voice effect
     */
    kByteAudioVoiceFemaleGiant = 6
};

/**
 * @brief Audio sound effect type
 */
enum ByteAudioSoundEffect : int {
    /**
     * @brief original sound effect
     */
    kByteAudioSoundOriginal = 100,

    /**
     * @brief echo sound effect
     */
    kByteAudioSoundEcho = 101,

    /**
     * @brief concert sound effect
     */
    kByteAudioSoundConcert = 102,

    /**
     * @brief Ethereal sound effect
     */
    kByteAudioSoundEthereal = 103,

    /**
     * @brief ktv sound effect
     */
    kByteAudioSoundKTV = 104,

    /**
     * @brief studio sound effect
     */
    kByteAudioSoundStudio = 105,
};
/**
 * @brief Audio device property information on mac and windows
 */
struct ByteAudioDeviceProperty {
    /**
    * @brief Audio device transport type.
    */
    enum ByteAudioDeviceTransportType {
        /**
         * @brief unknown type
         */
        kByteAudioTypeUnknown = -1,

        /**
         * @brief built-in type
         */
        kByteAudioTypeBuiltIn,

        /**
         * @brief bluetooth type
         */
        kByteAudioTypeBlueTooth,

        /**
         * @brief virtual driver type
         */
        kByteAudioTypeVirtual,

        /**
         * @brief usb type
         */
        kByteAudioTypeUSB,

        /**
         * @brief display audio type
         */
        kByteAudioTypeDisplayAudio,

        /**
         * @brief pci type
         */
        kByteAudioTypePCI,

        /**
         * @brief air-play type
         */
        kByteAudioTypeAirPlay,
    };

    /**
     * @brief hands-free mode for bluetooth device
     * @note  audio device format will be 16000/24000 samplerate and 1 channel
     */
    bool handsfree_mode = false;

    /**
     * @brief stereo mode for bluetooth device
     * @note  audio device format will be 44100/48000 samplerate and 2 channel <br>
     *        hands-free mode and stereo mode can't work both
     */
    bool stereo_mode = false;
    ByteAudioDeviceTransportType transport_type = kByteAudioTypeUnknown;
};

/**
 * @brief Audio device volume ability on mac and windows
 */
struct ByteAudioDeviceVolumeAbility {
    /**
    * @brief Audio device volume ability.
    */
    enum ByteAudioAbilityType {
        /**
        * @brief unknown type
        */
        kByteAudioUnknown = -1,

        /**
        * @brief able to volume control
        */
        kByteAudioAble,

        /**
        * @brief unable to volume control
        */
        kByteAudioUnable,
    };

    /**
    * @brief able to get volume
    */
    ByteAudioAbilityType volume_gain_able = kByteAudioUnknown;

    /**
    * @brief able to set volume
    */
    ByteAudioAbilityType volume_set_able = kByteAudioUnknown;

    /**
    * @brief able to control mute status
    */
    ByteAudioAbilityType volume_mute_able = kByteAudioUnknown;
};

/**
 * @brief Audio device information on mac and windows
 */
struct BYTEAUDIO_API ByteAudioDeviceInfo {
    /**
    * @brief Audio device status.
    */
    enum ByteAudioDeviceStatus {
        /**
         * @brief unknown status
         */
        kByteAudioStatusUnkown = -1,

        /**
         * @brief normal status, device work fine
         */
        kByteAudioNormal,

        /**
         * @brief the device not exist
         */
        kByteAudioNotExist,

        /**
         * @brief the device is occupied by other apps <br>
         *        winodows <br>
         *        some apps like Cisco Teams、 Cisco proximity will open microphone with exclusive mode <br>
         *        which will cause other apps open microphone failed <br>
         *        mac <br>
         *        audio device can be opened by exclusive mode also
         */
        kByteAudioOccupiedByOthers,
    };

    ByteAudioDeviceInfo();

    ByteAudioDeviceInfo(const ByteAudioDeviceInfo& src);

    ByteAudioDeviceInfo& operator=(const ByteAudioDeviceInfo& src);

    
    void reset();

    /**
     * @brief unique id for the device
     */
    char device_id[MAX_INFO_STRING_SIZE];

    /**
     * @brief descrption name for the device
     */
    char device_name[MAX_INFO_STRING_SIZE];

    /**
     * @brief descrption short name for the device
     */
    char device_short_name[MAX_INFO_STRING_SIZE];

    /**
     * @brief container id for the device
     */
    char device_container_id[MAX_INFO_STRING_SIZE];

    /**
     * @brief vendor id for the device
     */
    int64_t device_vid;

    /**
     * @brief product id for the device
     */
    int64_t device_pid;

    /**
     * @brief type for the device
     */
    ByteAudioDeviceType device_flow;

    /**
     * @brief status for the device
     */
    ByteAudioDeviceStatus device_status;

    /**
     * @brief property for the device
     */
    ByteAudioDeviceProperty device_property;

    /**
     * @brief volume control ability for the device
     */
    ByteAudioDeviceVolumeAbility device_volume_ability;
};

/**
 * @brief Audio key operation stage for event report <br>
 *        affected on all platforms
 */
enum ByteAudioDeviceStage {
    /**
     * @brief unknown stage
     */
    kByteAudioDeviceStageUnkown = -1,

    /**
     * @brief init device resource stage
     */
    kByteAudioDeviceStageInit = 1,

    /**
     * @brief set device stage
     */
    kByteAudioDeviceStageSet = 2,

    /**
     * @brief initialize device resource stage
     */
    kByteAudioDeviceStageInitialize = 3,

    /**
     * @brief start device stage
     */
    kByteAudioDeviceStageStart = 4,

    /**
     * @brief stop device stage
     */
    kByteAudioDeviceStageStop = 5,

    /**
     * @brief terminate device stage
     */
    kByteAudioDeviceStageTerminate = 6,

    /**
     * @brief enumerate device stage
     */
    kByteAudioDeviceStageGetDeviceNumber = 7,

    /**
     * @brief get device name stage
     */
    kByteAudioDeviceStageGetDeviceName = 8,

    /**
     * @brief get device mute control ability stage
     */
    kByteAudioDeviceStageGetMuteCapability = 9,

    /**
     * @brief set device mute control stage
     */
    kByteAudioDeviceStageSetMute = 10,

    /**
     * @brief get device mute control stage
     */
    kByteAudioDeviceStageGetMute = 11,

    /**
     * @brief get device volume control ability stage
     */
    kByteAudioDeviceStageGetVolumeCapability = 12,

    /**
     * @brief set device volume control stage
     */
    kByteAudioDeviceStageSetVolume = 13,

    /**
     * @brief get device volume control stage
     */
    kByteAudioDeviceStageGetVolume = 14,

    /**
     * @brief get default device stage
     */
    kByteAudioDeviceStageGetDefaultDevice = 15,

    /**
     * @brief audio device start begin stage
     */
    kByteAudioDeviceStageStartBegin = 16,

    /**
     * @brief audio device stop begin stage
     */
    kByteAudioDeviceStageStopBegin = 17,

    /**
     * @brief receive route change event from system <br>
     *        affected on iOS and Android <br>
     *        it just records the event, no action is required
     */
    kByteAudioDeviceStageRouteChanged = 19,

    /**
     * @brief receives interruption begin from other APP <br>
     *        affected on iOS <br>
     *        it just records the event, no action is required.
     */
    kByteAudioDeviceStageInterruptionBegin = 20,

    /**
     * @brief receives interruption end from other APP <br>
     *        affected on iOS <br>
     *        it just records the event, no action is required.
     */
    kByteAudioDeviceStageInterruptionEnd = 21,

    /**
     * @brief receives mediaserver ternimate from system <br>
     *        affected on iOS <br>
     *        it just records the event, no action is required.
     */
    kByteAudioDeviceStageMediaserverTerminated = 22,

    /**
     * @brief receives mediaserver reset from system <br>
     *        affected on iOS <br>
     *        it just records the event, no action is required.
     */
    kByteAudioDeviceStageMediaserverReset = 23,

    /**
     * @brief due to no data is captured or played in certain seconds, it will do restart <br>
     *        it just records the event, no action is required.
     */
    kByteAudioDeviceStageRestart = 24,  

    /**
     * @brief ui screen captured notification <br>
     *        affected on iOS <br>
     */
    kByteAudioDeviceStageScreenCapturedDidChange = 25,

    /**
     * @brief  input stream first frame recorded
     */
    kByteAudioDeviceStageInputStreamFirstFrameRecorded = 26,

    /**
     * @brief input stream first encoded
     */
    kByteAudioDeviceStageInputStreamFirstFrameEncoded = 27,

    /**
     * @brief input stream encode failed
     */
    kByteAudioDeviceStageInputStreamEncodeFailed = 28,

    /**
     * @brief input stream first decoded
     */
    kByteAudioDeviceStageOutputStreamFirstFrameDecoded = 29,

    /**
     * @brief system default changed
     */
    kByteAudioDeviceStageSystemDefaultChanged = 30,

    /**
     * @brief device add notification
     */
    kByteAudioDeviceStageDeviceAdd = 31,

    /**
     * @brief device remote notification
     */
    kByteAudioDeviceStageDeviceRemove = 32,

    /**
     * @brief device volume change
     */
    kByteAudioDeviceStageDeviceVolumeChanged = 33,

    /**
     * @brief api time out
     */
    kByteAudioDeviceStageSystemAPIEventReportTimeOut = 34,

    /**
     * @brief ios audio session set configuration
     */
    kByteAudioDeviceStageIOSSetConfiguration = 35,

    /**
     * @brief ios audio session set override output audio port
     */
    kByteAudioDeviceStageIOSOverrideOutput = 36,

    /**
     * @brief ios audio session deactive
     */
    kByteAudioDeviceStageIOSDeactive = 37,

    /**
     * @brief android hardware ear monitor info update
     */
    kByteAudioDeviceStageUpdateEarMonitor = 41,

    /**
     * @brief run time error, such as interruption, plug in/out session disconnect <br>
     *        check device running status <br>
     *           if first frame is arrive, the error code will be kByteAudioSuccess <br>
     *           if it doesn't capture any data in 2 second, it will return error code kByteAudioDeviceNoCallback <br>
     *           if it received format change event, it will return error code kByteAudioDevicePropertyChanged <br>
     */
    kByteAudioDeviceStageDeviceRunning = 100,

    /**
     * @brief audio signal issue, such as echoling, choppy, clipping.
     */
    kByteAudioDeviceStageSignalRunning = 200
};

/**
 * @brief ByteAudio detailed infomation used for on_event_info callback method <br>
 * @note  user should manage memory in report information own
 */
struct ByteAudioEventInfo {
    /**
     * @brief type for related audio device
     */
    ByteAudioDeviceType device_type = kByteAudioDeviceUnknown;

    /**
     * @brief state code for the report
     */
    ByteAudioErrorCode rtc_error = kByteAudioSuccess;

    /**
     * @brief devie stage for the report happend
     */
    ByteAudioDeviceStage device_stage = kByteAudioDeviceStageUnkown;

    /**
     * @brief system error code return if the operation failed
     */
    int32_t system_error_code = 0;

    /**
     * @brief operation time cost if needed
     */
    int64_t elapse = 1;

    /**
     * @brief system api name
     */
    const char* system_api = "";

    /**
     * @brief call parameters in this api call
     */
    const char* call_parameters = "";

    /**
     * @brief more detailed information
     */
    const char* verbose = "";

    /**
     * @brief code location
     */
    const char* location = "";

    /**
     * @brief unique id for related audio device
     */
    const char* device_id = "";

    /**
     * @brief name for related audio device
     */
    const char* device_name = "";

    /**
     * @brief audio media mode <br>
     *        affected on ios and android
     */
    const char* media_mode = "";

    /**
     * @brief audio scenario <br>
     *        affected on ios and android
     */
    const char* scenario = "";

    /**
     * @brief unique id for device start and stop event <br>
     */
    const char* event_session_id = "";

    /**
     * @brief vendor id for related audio device
     */
    const char* device_vid = "";

    /**
     * @brief product id for related audio device
     */
    const char* device_pid = "";
};

/**
 * @brief android record detect callback info <br>
 *        see https:
 *        audio_session_id: the session number of the recording. (available api 24) <br>
 *        client_audio_source: the audio source selected by the client. (available api 24) <br>
 *        audio_source: the audio source currently used to configure the capture path. (available api 29) <br>
 *                      -1: not supported (lower than api 29) <br>
 *        is_client_silenced: whether if the audio returned to the client is currently being silenced <br>
 *                            by the audio framework due to concurrent capture policy. (available api 29) <br>
 *                            1: be silenced <br>
 *                            0: not silenced <br>
 *                            -1: not supported (lower than api 29) <br>
 *        is_by_self: whether if the info callback by AndroidRecord capture in byteaudio (available api 24) <br>
 *                    1: callback by byteaudio self <br>
 *                    0: callback by other record instance <br>
 *                    -1: not supported (using OpenSLES, can not distinguish session id)
*/
struct ByteAudioAndroidRecordCallbackInfo {
    int audio_session_id = -1;
    int client_audio_source = -1;
    int audio_source = -1;
    int is_client_silenced = -1;
    int is_by_self = -1;
};

/**
 * @brief ByteAudio aux stream mix mode <br>
 */
enum ByteAudioAuxChannelMode : int {
    /**
     * @brief default mode, will not change anything
     */
    kOriginal = 0,

    /**
     * @brief replace right channel data wiht left channel
     */
    kSelectLeftChannel = 1,

    /**
     * @brief replace left channel data wiht right channel
     */
    kSelectRightChannel = 2,

    /**
     * @brief replace left and ringth channel data wiht left and right channel mixed data
     */
    kMixTwoChannels = 3,
};

/**
 * @brief frame type, only used for nico codec
 */
enum ByteAudioNicoFrameType {
    /**
     * @brief Lost both frame
     */
    kByteAudioFrameLost = -1,

    /**
     * @brief Inbandfec packet
     */
    kByteAudioFrameTypeInbandfec,

    /**
     * @brief Lost current frame md2 data, use next frame md1 data
     */
    kByteAudioFrameTypeNext,

    /**
     * @brief Use current frame md2 data, lost next frame md1 data
     */
    kByteAudioFrameTypeCurrent,

    /**
     * @brief Use both md frame data to decode
     */
    kByteAudioFrameTypeBoth,

    /**
     * @brief Invalid frame type
     */
    kByteAudioFrameTypeInvalid
};

/**
 * @brief ByteAudio format of ByteAudioStreamBuffer.
 */
struct ByteAudioStreamFormat {
    /**
     * @brief data sample rate
     */
    int sample_rate = 0;

    /**
     * @brief number of channels
     */
    int channel_num = 0;

    /**
     * @brief encode bitrate bps <br>
     *        affected only for input stream
     */
    int bitrate_bps = 0;

    /**
     * @brief allocate bitrate bps <br>
     *        affected only for VC low_bandwidth
     */
    int alloc_bitrate_bps = 0;

    /**
     * @brief frame size in ms, default 20 <br>
     *        affected for pcm format
     */
    int framesize_ms = 20;

    /**
     * @brief transport type <br>
     *        affected for aac format
     */
    ByteAudioAACTransType aac_trans_type = kByteAudioTTInvalid;

    /**
     * @brief aot <br>
     *        affected for aac format
     */
    int aac_aot = -1;

    /**
     * @brief codec type
     */
    ByteAudioCodecType codec_type = kByteAudioCodecInvalid;

    /**
     * @brief enc use dtx
     */
    bool enc_use_dtx = false;

    /**
     * @brief stream type
     */
    bool is_screen = false;
    
};

/**
 * @brief options for output stream pull buffer
 * @note  affected only for realx jitter buffer
 */
struct ByteAudioPullBufferOptions {
    /**
     * @brief whether got buffer (jitter buffer give to audio decoder)
     */
    bool got_buffer;

    /**
     * @brief decode operation (jitter buffer give to audio decoder)
     */
    int decode_operation;

    /**
     * @brief whether inbandfec (jitter buffer give to audio decoder)
     */
    bool is_inbandfec;

    /**
     * @brief in dtx mode (decoder give to jitter buffer)
     */
    bool in_dtx_mode;

    /**
     * @brief sync buffer size (decoder give to jitter buffer)
     */
    unsigned int sync_buffer_size;

    /**
     * @brief use nico opt (decoder give to jitter buffer)
     */
    bool use_nico_opt;

    /**
     * @brief end timestamp (decoder give to jitter buffer)
     */
    unsigned int end_timestamp;

    /**
     * @brief stretched samples (decoder give to jitter buffer)
     */
    int stretched_samples;

    /**
     * @brief last decode length (decoder give to jitter buffer)
     */
    unsigned int last_decode_length;

    /**
     * @brief generate noise sample (decoder give to jitter buffer)
     */
    unsigned int generate_noise_sample;

    /**
     * @brief aac transport type
     */
    ByteAudioAACTransType aac_trans_type;

    /**
     * @brief aot
     */
    int aac_aot;

    bool is_screen = false;
};

/**
 * @brief audio minimum and maxmum stream number only for RealX
 */
enum ByteAudioStreamNum {
    /**
     * @brief minimum number of streams
     */
    kByteAudioMinAudioStreamNum = 1,

    /**
     * @brief maxmum number of streams
     */
    kByteAudioMaxAudioStreamNum = 4
};

/**
 * @brief audio buffer for stream and filter
 * @note  affected only for realx jitter buffer
 */
struct ByteAudioStreamBuffer {
    /**
     * @brief point to audio data
     */
    int8_t* data = nullptr;

    /**
     * @brief size of data with bytes
     */
    int length = 0;

    /**
     * @brief see @ByteAudioStreamFormat
     */
    ByteAudioStreamFormat format;

    /**
     * @brief sequence number
     */
    uint16_t sequence_number = 0;

    /**
     * @brief timestamp
     */
    unsigned int timestamp = 0;

    /**
     * @brief audio level dbov, only for RealX
     */
    unsigned short audio_level_dbov = 0;

    /**
     * @brief is voice active, only for RealX
     */
    bool voice_active = true;

    /**
     * @brief new audio codec payload offset, only for Realx
     */
    int nBytes[2 * kByteAudioMaxAudioStreamNum] = {0};

    /**
     * @brief new audio codec stream num, only for Realx
     */
    int num_stream = 0;

    /**
     * @brief nico frame type, figured by jitter buffer
     */
    ByteAudioNicoFrameType frame_type = kByteAudioFrameTypeCurrent;

    /**
     * @brief unique id for publish event
     */
    uint16_t publish_event_session_id = 0;

    /**
     * @brief unique id for subscribe event
     */
    uint16_t subscribe_event_session_id = 0;

    /**
     * @brief render time costs
     */
    int64_t render_time_ms = 0;

    /**
     * @brief encode time costs
     */
    int64_t encode_time_ns = 0;

    /**
     * @brief input time costs
     */
    int64_t input_time_ns = 0;

    /**
     * @brief extra timestamp
     * example: some aux timestamp to sync mix with output stream
     */
    int64_t accompany_timestamp = -1;
};

/**
 * @brief audio dump configure
 */
struct AudioSampleConfigure {
    /**
     * @brief aec near in data dump enable
     */
    bool aec_near_in_enable = false;

    /**
     * @brief aec far in data dump enable
     */
    bool aec_far_in_enable = false;

    /**
     * @brief aec far in reference data dump enable
     */
    bool aec_far_in_ref_enable = false;

    /**
     * @brief aec out data dump enable
     */
    bool aec_out_enable = false;

    /**
     * @brief agc out data dump enable
     */
    bool agc_out_enable = false;

    /**
     * @brief ns out data dump enable
     */
    bool ns_out_enable = false;

    /**
     * @brief ainr out data dump enable
     */
    bool ainr_out_enable = false;

    /**
     * @brief mix out data dump enable
     */
    bool mix_out_enable = false;

    /**
     * @brief encode in data dump enable
     */
    bool send2encoder_enable = false;

    /**
     * @brief share in data dump enable
     */
    bool audio_share_in_enable = false;

    /**
     * @brief share reference data dump enable
     */
    bool audio_share_win_ref_enable = false;

    /**
     * @brief share out data dump enable
     */
    bool audio_share_out_enable = false;

    /**
     * @brief external in data dump enable
     */
    bool external_audio_in_enable = false;

    /**
     * @brief pitch filter data dump enable
     */
    bool pitchfilter_out_enable = false;

    /**
     * @brief decode out data dump enable
     */
    bool decoder_out_enable = false;

    /**
     * @brief front aec ref data dump enable
     */
    bool front_aec_near_ref_enable = false;

    /**
     * @brief post process out data dump enable
     */
    bool postprocess_out_enable = false;

    /**
     * @brief remote filter out data dump enable
     */
    bool remotefilter_out_enable = false;

    /**
     * @brief push audio frame in data dump enable
     */
    bool push_audio_frame_in_enable = false;

    /**
     * @brief Audio loopback device in data dump enable
     */
    bool loopback_device_in_enable = false;
};

/**
 * @brief Mobile audio mode strategy table.
 */
struct BYTEAUDIO_API ByteAudioModeStrategyTable {
    /**
     * @brief Audio session mode.
     */
    enum Mode {
        
        
        Media = 0,

        
        
        Communication = 1,
    };

    /**
     * @brief Audio option in the state of microphone
     */
    struct BYTEAUDIO_API Option {
        
        Mode mic_on;

        
        Mode mic_off;

        Option() = default;

        explicit Option(Mode all);

        Option(Mode mic_on, Mode mic_off);

        Option(const Option& other) = default;

        Option& operator=(const Option& other) = default;

        bool operator!=(const Option& other) const;

        bool operator==(const Option& other) const;
    };

    /**
     * @brief indicates audio mode strategy when using speakerphone and microphone <br>
     *        default is mic_on: Communication, mic_off: Media
     */
    Option speakerphone;
    /**
     * @brief indicates audio mode strategy when using earpiece and microphone <br>
     *        default is mic_on: Communication, mic_off: Communication(Android), Media(iOS)
     */
    Option earpiece;
    /**
     * @brief indicates audio mode strategy when using wired headset <br>
     *        default is mic_on: Media, mic_off: Media
     */
    Option wired_headset;

    /**
     * @brief indicates audio mode strategy when using bluetooth headset <br>
     *        default is mic_on: Media, mic_off: Media
     */
    Option bt_headset;

    ByteAudioModeStrategyTable();

    explicit ByteAudioModeStrategyTable(ByteAudioModeStrategyTable::Mode all);

    ByteAudioModeStrategyTable(const ByteAudioModeStrategyTable& other) = default;

    ByteAudioModeStrategyTable& operator=(const ByteAudioModeStrategyTable& other) = default;

    bool operator!=(const ByteAudioModeStrategyTable& other) const;

    bool operator==(const ByteAudioModeStrategyTable& other) const;
};

/**
 * @brief Option key of input/output/aux stream, determin property of stream.
 */
enum ByteAudioStreamOptionKey {
    /**
     * @brief Enable mix with aux (for input stream) <br>
     *        value_type: bool <br>
     *        default false
     */
    kInputOptMixWithAux = 10001,
    /**
     * @brief Enable mix with playout (for input stream) <br>
     *        value_type: bool <br>
     *        default false
     */
    kInputOptMixWithPlayout = 10002,
    /**
     * @brief Enable mix with record (for input stream) <br>
     *        value_type: bool <br>
     *        default true
     */
    kInputOptMixWithRecord = 10003,

    /**
     * @brief Enable mix with screen audio (for input stream) <br>
     *        value_type: bool <br>
     *        default false
     */
    kInputOptMixWithScreen = 10004,

    /**
     * @brief Enable smart mix ducking the music (for input stream) <br>
     *        value_type: bool <br>
     *        default false
     */
    kInputOptEnableSmartMix = 10005,

    /**
     * @brief Enable speech loudnorm only when smart mix is enabled  (for input stream) <br>
     *        value_type: bool
     *        default false
     */
    kInputOptEnableLoudnorm = 10006,

    /**
     * @brief Enable opus dtx encode, used for RealX (for input stream) <br>
     *        value_type: bool
     *        default false
     */
    kInputOptOpusUseDTX = 10007,

    /**
     * @brief Enable opus in-band fec, used for RealX (for input stream) <br>
     *        value_type: bool
     *        default false
     */
    kInputOptOpusUseInBandFEC = 10008,

    /**
     * @brief Set encode loss rate, used for RealX (for input stream) <br>
     *        value_type: int32_t <br>
     *        default 0
     */
    kInputOptEncLossRate = 10009,

    /**
     * @brief get capture audio level, used for RealX (for input stream) <br>
     *        value_type: int32_t <br>
     *        range: [0~32767]
     */
    kInputOptRecordLevel = 10010,

    /**
     * @brief get encode audio level, used for RealX (for input stream) <br>
     *        value_type: int32_t <br>
     *        range: [0~32767]
     */
    kInputOptEncodeLevel = 10011,

    /**
     * @brief Whether lead to a start of audio device (for input stream) <br>
     *        value_type: bool <br>
     *        default true
     */
    kInputOptImpactDevice = 10012,

    /**
     * @brief get prep smooth audio level, used for RealX (for input stream) <br>
     *        value_type: int32_t <br>
     *        range: [0~32767]
     */
    kInputOptSmoothPrepLevel = 10013,

    /**
     * @brief Enable audio low bandwdith encoder (for input stream) <br>
     *        value_type: bool <br>
     *        default false
     */
    kInputOptAudioLowBandwidth = 10014,

    /**
     * @brief Opus alloc bandwidth max.
     * value_type: int32_t, [23200~137600]
     */
    kInputAllocBandwidthBpsMax = 10015,

    /**
     * @brief input publish event session id (for input stream) <br>
     *        value_type: uint32_t <br>
     */
    kInputOptPublishEventSessionId = 10016,

    /**
     * @brief is input screen <br>
     *        value_type: bool <br>
     *        default false
     */
    kInputOptAudioIsScreen = 10017,

    /**
     * @brief is client mix stream <br>
     *        value_type: bool <br>
     *        default false
     */
    kInputOptAudioIsClientMix = 10018,

    /**
     * @brief Aux stream type (for aux stream) <br>
     *        value_type: int32_t
     *        scope: 0: audio_file (default) <br>
     *               1: pcm_stream(pull) <br>
     *               2: pcm_stream(push)
     */
    kAuxOptStreamType = 20000,

    /**
     * @brief Enable mix to input (for aux stream) <br>
     *        value_type: bool <br>
     *        default false
     */
    kAuxOptMix2Input = 20001,

    /**
     * @brief Enable mix to output (for aux stream) <br>
     *        value_type: bool <br>
     *        default false
     */
    kAuxOptMix2Output = 20002,

    /**
     * @brief Volume gain of mix to input (for aux stream) <br>
     *        value_type: int32_t <br>
     *        default 100
     *        range: [0~400]
     */
    kAuxOptMix2InputGain = 20003,

    /**
     * @brief Volume gain of mix to output (for aux stream) <br>
     *        value_type: int32_t <br>
     *        default 100
     *        range: [0~400]
     */
    kAuxOptMix2OutputGain = 20004,

    /**
     * @brief position of file aux (for aux stream) <br>
     *        value_type: int32_t <br>
     */
    kAuxOptPosition = 20005,

    /**
     * @brief duration of file aux (for aux stream) <br>
     *        value_type: int32_t
     */
    kAuxOptDuration = 20006,

    /**
     * @brief whether to mute of file aux (for aux stream) <br>
     *        value_type: bool <br>
     *        default false
     */
    kAuxOptMute = 20007,

    /**
     * @brief loop time for file aux (for aux stream) <br>
     *        value_type: int32_t
     */
    kAuxOptLoopCount = 20008,

    /**
     * @brief select audio track (for aux stream) <br>
     *        value_type: int32_t, (read/write)
     */
    kAuxOptAudioTrack = 20009,

    /**
     * @brief wether aux stream is preloaded (for aux stream) <br>
     *        value_type: bool, (read only)
     */
    kAuxOptPreloaded = 20010,

    /**
     * @brief set force to use media mode (for aux stream) <br>
     *        if all aux streams force to media mode <br>
     *        switch device mode to media when the aux stream is ready to playing out <br>
     *        if a output stream started once, ignore this option <br>
     *        value_type: bool <br>
     *        default false
     */
    kAuxOptForceMediaMode = 20011,

    /**
     * @brief loudness for each aux stream (for aux stream) <br>
     *        value_type: float
     *        default 1.0f
     */
    kAuxOptIntegratedLoudness = 20012,

    /**
     * @brief playout delay in ms of the aux stream (for aux stream) <br>
     *        value_type: int32_t, read only
     */
    kAuxOptPlayoutDelayMs = 20013,

    /**
     * @brief publish delay in ms of the aux stream (for aux stream) <br>
     *        value_type: int32_t, read only
     */
    kAuxOptPublishDelayMs = 20014,

    /**
     * @brief whether aux stream has started (for aux stream) <br>
     *        value_type: bool, (read only)
     */
    kAuxOptStreamStarted = 20015,

    /**
     * @brief set aux channel mode (for aux stream) <br>
     *        value_type: enum ByteAudioAuxChannelMode, (write only)
     */
    kAuxOptChannelMode = 20016,

    /**
     * @brief get audio file track (for aux stream) <br>
     *        value_type: enum kAuxOptTrackCount, (read only)
     */
    kAuxOptTrackCount = 20017,

    /**
     * @brief set aux on_audio_mixing_progress interval (for aux stream) <br>
     *        value_type: int64_t, (write only)
     */
    kAuxOptProgressInterval = 20018,

    /**
     * @brief set aux stream pitch shift semitone (for aux stream) <br>
     *        value_type: integer
     *        range: [-12, 12]
     */
    kAuxOptPitchShiftSemitone = 20019,

    /**
     * @brief set aux stream speed rate, valid in pre-load mode (for aux stream) <br>
     *        value_type: integer
     *        value: [50, 200] for speed rate in percentage (speed rate * 100)
     */
    kAuxOptSpeedRatePercentage = 20020,

    /**
     * @brief aux stream is effct audio (for aux stream) <br>
     *        value_type: bool,
     *        default false
     */
    kAuxOptEffect = 20021,

    /**
     * @brief stream id (for aux stream) <br>
     *        value_type: int32_t
     */
    kAuxOptSoundId = 20022,

    /**
     * @brief input stream sync with input <br>
     *        value_type: int32_t
     */
    kAuxOptSyncToInput = 20023,

    /**
    * @brief clear internal aux buffer on time
    * value_type: bool, default false
    */
    kAuxOptOneShotClearBuffer = 20024,

    /**
    * @brief get playout realtime delay
    * value_type: int64_t, read only
    */
    kAuxOptPlayoutRealTimeDelayMs = 20025,

    /**
    * @brief get publish realtime delay
    * value_type: int64_t, read only
    */
    kAuxOptPublishRealTimeDelayMs = 20026,

    /**
     * @brief Enable accompaniment sync with vocal <br>
     * value_type: bool, default false
     */
    kAuxOptEnbaleSyncWithVocal = 20028,

    /**
     * @brief get plaback audio level, used for RealX (for input stream) <br>
     *        value_type: int32_t
     *        range: [0~32767]
     */
    kOutputOptPlaybackLevel = 30000,

    /**
     * @brief get decode audio level, used for RealX (for input stream) <br>
     *        value_type: int32_t
     *        range: [0~32767]
     */
    kOutputOptDecodeLevel = 30001,

    /**
     * @brief get receive smooth audio level, used for RealX (for input stream) <br>
     *        value_type: int32_t
     *        range: [0~32767]
     */
    kOutputOptSmoothRecvLevel = 30002,

    /**
     * @brief active stream for mix node pull buffer (for output stream) <br>
     *        value_type: bool
     *        default true
     */
    kOutputOptActiveStream = 30003,

    /**
     * @brief User customized Option Key (for all stream) <br>
     * scope: [40000, 100000)
     */

    /**
     * @brief invalid stream option key
     */
    kByteAudioStreamOptionInvalidKey = 1000000,
};

/**
 * @brief option key of byteaudio engine <br>
 *        scope: [0 ~ 1000)
 */
enum ByteAudioEngineOptionKey {
    /**
     * @brief Adjust capture vocal volume in KTV (for engine) <br>
     *        value_type: integer <br>
     *        range: [0~400]
     */
    kEngineOptVocalVolume = 0,

    /**
     * @brief enable local audio with higher priority <br>
     *        value_type: integer <br>
     *        default -1
     */
    kEngineOptEnableLocalAudio = 1,

    /**
     * @brief used to get the current audio route (only for ios & android) <br>
     *        value_type: integer
     */
    kEngineOptCurrentAudioRoute = 2,

    /**
     * @brief enable/disable hands-free ear monitor. This option does't control headset ear monitor <br>
     *        value_type: bool <br>
     *        default false
     */
    kEngineOptEnableHandsFreeEarMonitor = 3,

    /**
     * @brief whether enable audiosession deactive to avoid the low voice problem in ios14 device, default false <br>
     *        enable this option will interrupt the audio playback of other processes, such as game audio <br>
     *        value_type: bool <br>
     *        default false
     */
    kEngineOptEnableAudioSessionDeactive = 5,

    /**
     * @brief ainr option <br>
     *        value_type: int
     */
    kEngineOptUIAinrOption = 7,

    /**
     * @brief enable microphone aagc <br>
     *        value_type: bool
     */
    kEngineOptEnableMicAagc = 8,

    /**
     * @brief enable aec option from ui <br>
     *        value_type: bool
     */
    kEngineOptUIAecOption = 9,

    /**
     * @brief enable ns option from ui <br>
     *        value_type: bool
     */
    kEngineOptUINsOption = 10,

    /**
     * @brief enable ios music mode option from ui <br>
     *        value_type: bool
     */
    kEngineOptUIIOSMusicModeOption = 11,

    /**
     * @brief enable aecH when using some specific displayAudio device <br>
     *        value_type: bool
     */
    kEngineOptEnableAECH = 12,

    /**
     * @brief change aecH delay mode <br>
     *        value_type: bool
     */
    kEngineOptEnableAECHExtralDelay = 13,

    /**
     * @brief used to get the capacity of devices, whether devices support ear-monitor <br>
     *        value_type: bool
     */
    kEngineOptEarBackSupport = 14,

    /**
     * @brief used to set the ear back enable <br>
     *        value_type: bool
     */
    kEngineOptEnableHeadSetEarBack = 15,

    /**
     * @brief key-value to set ear monitor reverb mode <br>
     *        value_type: bool
     */
    kEngineOptSetEarBackEffect = 16,

    /**
     * @brief key-value to set ear monitor equalizer mode <br>
     *        value_type: bool
     */
    kEngineOptSetEarBackEqualizer = 17,

    /**
     * @brief howl detect enable from ui <br>
     *        value_type: bool
     */
    kEngineOptEnableHowlDetect = 18,

    /**
     * @brief return the model download path value <br>
     *        value_type: cstring
     */
    kEngineOptModelDownloadedPath = 19,

    /**
     * @brief key-value to set config level <br>
     *        value_type: integer
     */
    kEngineOptSetConfigLevel = 20,

    /**
     * @brief enable echo detect from ui <br>
     *        value_type: bool
     */
    kEngineOptEnablePreMeetingEchoDetect = 21,

    /**
     * @brief echo detect file length ms <br>
     *        value_type: integer
     */
    kEngineOptTestFileLength = 22,

    /**
     * @brief Mobile built-in microphone select strategy type when using media mode and mono record <br>
     *        value_type: integer <br>
     *        value: 0 - No client mic select strategy by default <br>
     *               1 - Optimize for software aec and avoid use bottom mic for landscape such as game <br>
     * @note Only for iOS for now.
     */
    kEngineOptMobileMicStrategy = 23,

    /**
     * @brief key-value to set ear monitor volume <br>
     *        value_type: integer <br>
     *        range: [0~400]
     */
    kEngineOptSetEarBackVolume = 24,

    /**
     * @brief Set Android record audio preferred source type when using media mode <br>
     *        value_type: integer <br>
     *        value: 0 - default <br>
     *               1 - voice_recognition <br>
     * @note Only for Android for now.
     */
    kEngineOptAndroidRecordMediaModeMicSource = 25,

    /**
     * @brief query if this engine instance has real device <br>
     *        value_type: bool (only for read)
     */
    kEngineOptSupportRealDevice = 26,

    /**
     * @brief enable spectrum indication <br>
     *        value_type: bool
     */
    kEngineOptEnableSpectrumIndication = 27,

    /**
     * @brief enable vad indication <br>
     *        value_type: bool
     */
    kEngineOptEnableVadIndication = 28,

    /**
     * @brief smooth factor for spectrum & vad indication <br>
     *        value_type: float
     */
    kEngineOptIndicationSmoothFactor = 29,

    /**
     * @brief vocal pitch shift semitone <br>
     *        value_type: integer <br>
     *        range: [-12, 12] <br>
     *        default: 0
     */
    kEngineOptVocalPitchShiftSemitone = 30,

    /**
     * @brief set/get record software volume <br>
     *        value_type: integer <br>
     *        range: [0, 400] <br>
     *        default: 100
     */
    kEngineOptRecordVolume = 31,

    /**
     * @brief set playback software volume <br>
     *        value_type: integer <br>
     *        range: [0, 400] <br>
     *        default: 100
     */
    kEngineOptPlaybackVolume = 32,

    /**
     * @brief set screen software volume <br>
     *        value_type: integer <br>
     *        range: [0, 400] <br>
     *        default: 100
     */
    kEngineOptScreenVolume = 33,

    /**
     * @brief Set headset monitor software volume <br>
     *        value_type: integer <br>
     *        range: [0, 400] <br>
     *        default: 100
     */
    kEngineOptHeadsetMonitorVolume = 34,

    /**
     * @brief enable Spatializer or not <br>
     *        value_type: bool <br>
     *        default: false
     */
    kEngineOptSpatializerEnable = 35,

    /**
     * @brief set voice type <br>
     *        value_type: integer <br>
     *        range: see @ByteAudioVoiceType <br>
     *        default: 0
     */
    kEngineOptVoiceType = 36,

    /**
     * @brief set sound effect <br>
     *        value_type: integer <br>
     *        range: see @ByteAudioSoundEffect <br>
     *        default: 0
     */
    kEngineOptSoundEffect = 37,

    /**
     * @brief set loudnorm enable value to engine (for vocal input and aux_stream in KTV scene) <br>
     *        value_type: bool <br>
     *        default: 0
     */
    kEngineOptLoundnormEnable = 38,

    /**
     * @brief set palyback ducking enable value to engine <br>
     *        value_type: bool <br>
     *        default: 0
     */
    kEngineOptPlaybackDuckingEnable = 39,

    /**
     * @brief set cpu overload times <br>
     *        value_type: integer <br>
     *        default: 0
     *
     */
    kEngineOptCPUOverLoadTimes = 40,

    /**
     * @brief enable software ear monitor <br>
     *        value_type: bool <br>
     *        default: false
     */
    kEngineOptEarMonitorEnable = 41,

    /**
     * @brief enable soft mute <br>
     *        value_type: bool <br>
     *        default: false
     */
    kEngineOptSoftMute = 42,

    /**
     * @brief enable external soundcard mode <br>
     *        value_type: bool <br>
     *        default: false
     */
    kEngineOptEnableExternalSoundCard = 43,

    /**
     * @brief PreprocessSubthread <br>
     *        value_type: bool <br>
     *        default: false
     */
    kEngineOptPreprocessSubthread = 44,

    /**
     * @brief return the mos model download path value <br>
     *        value_type: cstring
     */
    kEngineOptMosModelDownloadedPath = 45,

    /**
     * @brief return the mobile ainr model download path value <br>
     *        value_type: cstring
     */
    kEngineOptMobileCRNModelDownloadedPath = 46,

    /**
     * @brief return the aec ainr model download path value <br>
     *        value_type: cstring
     */
    kEngineOptAECAINRModelDownloadedPath = 47,

    /*
     * @brief  enable play aux <br>
     *        value_type: bool <br>
     *        default: true
     */
    kEngineOptPlayAux = 48,

    /**
     * @brief key-value to set max shrink change scale to stretch (adaptive playout for audio)
     *        value_type: bool <br>
     *        default: true
     */
    kEngineOptMaxShrinkChangeScale = 49,

    /**
     * @brief key-value to set max expand change scale to stretch (adaptive playout for audio)
     *        value_type: int32 <br>
     *        default: 50
     */
    kEngineOptMaxExpandChangeScale = 50,

    /**
     * @brief enable sync buffer auto adjust timestamp(rts pull mode with pull audio buffer timestamp modification)
     *        value_type: int32 <br>
     *        default: 75
     */
    kEngineOptEnableSyncBufferTimestampAdjust = 51,

    /**
     * @brief return the nnres model download path value <br>
     *        value_type: cstring
     */
    kEngineOptNNRESModelDownloadedPath = 52,

    /**
     * @brief set bluetooth mode in media scenario
     *        value_type: integer <br>
     *        default: 0
     */
    kEngineOptBluetoothMode = 53,

    /**
     * @brief enable vad indication when mixing <br>
     *        value_type: bool
     */
    kEngineOptEnableVadIndicationMixing = 54,

    /**
     * @brief enable spectrum indication when mixing <br>
     *        value_type: bool
     */
    kEngineOptEnableSpectrumIndicationMixing = 55,

    /**
     * @brief the pipeline to set vad or spectrum when mixing  <br>
     *        value_type: uint32_t
     */
    kEngineOptMixingAudioIndicationPipelineId = 56,

    /**
     * @brief return current audio layer <br>
     *        value_type: int
     */
    kEngineOptCurrentAudioLayer = 60,

    /**
     * @brief return hrtf model download path for spatial audio renderer
     */
    kEngineOptSpatialRendererModelDownloadedPath = 63,

    /**
     * @brief return the sami app key  <br>
     *        value_type: cstring
     */
    kEngineOptSamiAppkey = 64,

    /**
     * @brief return the sami token  <br>
     *        value_type: cstring
     */
    kEngineOptSamiToken = 65,

    /**
     * @brief return the sami resource path  <br>
     *        value_type: cstring
     */
    kEngineOptSamiResourcePath = 66,

    /**
     *        value_type: cstring
     */
    kEngineOptAEDEmbeddingModelDownloadedPath = 70,

    /**
     * @brief return the aed music model download path value <br>
     *        value_type: cstring
     */

    kEngineOptAEDMusicModelDownloadedPath = 71,

    /**
     * @brief return the hq_ainr model download path value <br>
     *        value_type: cstring
     */
    kEngineOptHQAinrModelDownloadedPath = 72,

    /**
     * @brief get all support Encode formats <br>
     *        value_type: void* <br>
     * @note  user should call get_value_size() first to get and alloc memory <br>
     *        byteaudio will copy the formats to memeory <br>
     * @return array of ByteAudioStreamFormat
     */
    kEngineOptSuppprtEncodeFormats = 100,

    /**
     * @brief get support Encode formats int rtc <br>
     *        value_type: void* <br>
     * @note  user should call get_value_size() first to get and alloc memory <br>
     *        byteaudio will copy the formats to memeory <br>
     * @return array of ByteAudioStreamFormat
     */
    kEngineOptRtcSuppprtEncodeFormats = 101,

    /**
     * @brief get support decode formats <br>
     *        value_type: void* <br>
     * @note  user should call get_value_size() first to get and alloc memory <br>
     *        byteaudio will copy the formats to memeory <br>
     * @return array of ByteAudioStreamFormat
     */
    kEngineOptSuppprtDecodeFormats = 102,

    /** @brief external audio enable or disable apm  <br>
     *         affected on all platform <br>
     *         affected device type: kByteAudioCaptureDevice
     */
    kEngineOptAudioExternalAudioApmEnable = 103,
    /** @brief force to use hardware aac codec  <br>
     *         affected on all platform <br>
     *         default: false
     */
    kEngineOptUseHardWareAAC = 104,
    /**
     * @brief use front_input_filter processed data instead of device node for ear_monitor_node <br>
     *        affected on all platform <br>
     *        default: false
     */
    kEngineOptFrontInputFilterToEarMonitor = 105,

    /**
     * @brief query current device loop and algrithm delay in milliseconds <br>
     *        affected on all platform <br>
     *        value_type: int (only for read)
     */
    kEngineOptDeviceLoopAndAlgDelay = 108,

    /**
     * @brief invalid engine option
     */
    kEngineOptInvalid = 1000000,
};

/**
 * @brief ByteAudio filter process position
 */
enum ByteAudioFilterPosition {
    /**
     * @brief front input, before voice pre process
     */
    kByteAudioFilterFrontInput = 1,

    /**
     * @brief input, aftter voice pre process
     */
    kByteAudioFilterInput = 2,

    /**
     * @brief output, after voice post process
     */
    kByteAudioFilterOutput = 3,
    /**
     * @brief output, before user voice mix
     */
    kByteAudioFilterRemoteUser = 4,
    /**
     * @brief ear monitor, before voice pre process
     */
    kByteAudioFilterEarMonitor = 5,
    /**
     * @brief input, screen audio
     */
    kByteAudioFilterScreen = 6,
};

enum ByteAudioSampleRate : int {
    /**
     * @brief Audio sample rate is 8000
     */
    kAudioSampleRate8000 = 8000,

    /**
     * @brief Audio sample rate is 16000
     */
    kAudioSampleRate16000 = 16000,

    /**
     * @brief Audio sample rate is 22050
     */
    kAudioSampleRate22050 = 22050,

    /**
     * @brief Audio sample rate is 24000
     */
    kAudioSampleRate24000 = 24000,

    /**
     * @brief Audio sample rate is 32000
     */
    kAudioSampleRate32000 = 32000,

    /**
     * @brief Audio sample rate is 44100
     */
    kAudioSampleRate44100 = 44100,

    /**
     * @brief Audio sample rate is 48000
     */
    kAudioSampleRate48000 = 48000,

    /**
     * @brief Audio sample rate is 96000
     */
    kAudioSampleRate96000 = 96000,

    /**
     * @brief Audio sample rate is 192000
     */
    kAudioSampleRate192000 = 192000
};

enum ByteAudioChannelNumber : int {
    /**
     * @brief Audio channel is mono
     */
    kAudioChannelMono = 1,
    /**
     * @brief Audio channel is stereo
     */
    kAudioChannelStereo = 2,
    /**
     * @brief Audio channel is 3.1 surround
     */
    kAudioChannelThreePointOne = 4,
    /**
     * @brief Audio channel is 5.1 surround
     */
    kAudioChannelFivePointOne = 6,
    /**
     * @brief Audio channel is 7.1 surround
     */
    kAudioChannelSevenPointOne = 8
};

/**
 * @brief ByteAudio spatial info of output stream
 */
struct ByteAudioSpatialRenderInfo {
    /**
     * @brief distance between remote audio and myself
     */
    float position_r;
    /**
     * @brief Azimuth angle of the stream viewed from myself
     */
    float position_theta;
    /**
     * @brief polar angle of the stream viewed from myself
     */
    float position_phi;
    /**
     * @brief angle between the stream orientation and the connect line with myself
     */
    float direction_theta;
};

}  
