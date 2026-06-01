/*
 * Copyright (c) 2022 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher Defines
*/

#import <Foundation/Foundation.h>
#import <CoreMedia/CoreMedia.h>
#import <ReplayKit/ReplayKit.h>
#import "CommonMacros.h"

#pragma mark - 推流相关枚举
/**
 * @locale zh
 * @type keytype
 * @brief 推流视频分辨率档位枚举值。
 */
/**
 * @locale en
 * @type keytype
 * @brief The video resolution with a set of predefined configurations.
 */
typedef NS_ENUM(NSInteger, VeLiveVideoResolution) {
    /**
     * @locale zh
     * @brief 360P 分辨率。档位详细配置如下所示。
     *        - 横屏分辨率：640x360
     *        - 竖屏分辨率：360x640
     *        - 帧率：15fps
     *        - 目标码率：500kbps
     *        - 最小码率：250kbps
     *        - 最大码率：800kbps
     */
    /**
     * @locale en
     * @brief 360P. The predefined configurations are as follows:
     *         - Resolution in landscape mode: 640x360
     *         - Resolution in portrait mode: 360x640
     *         - Frame rate: 15 fps
     *         - Target bitrate: 500 kbps
     *         - Minimum bitrate: 250 kbps
     *         - Maximum bitrate: 800 kbps
     */
    VeLiveVideoResolution360P = 0,

    /**
     * @locale zh
     * @brief 480P 分辨率。档位详细配置如下所示。
     *        - 横屏分辨率：864x480
     *        - 竖屏分辨率：480x864
     *        - 帧率：15fps
     *        - 目标码率：800kbps
     *        - 最小码率：320kbps
     *        - 最大码率：1266kbps
     */
    /**
     * @locale en
     * @brief 480P. The predefined configurations are as follows:
     *         - Resolution in landscape mode: 864x480
     *         - Resolution in portrait mode: 480x864
     *         - Frame rate: 15 fps
     *         - Target bitrate: 800 kbps
     *         - Minimum bitrate: 320 kbps
     *         - Maximum bitrate: 1266 kbps
     */
    VeLiveVideoResolution480P = 1,

    /**
     * @locale zh
     * @brief 540P 分辨率。档位详细配置如下所示。
     *        - 横屏 960x540
     *        - 竖屏 540x960
     *        - 帧率：15fps
     *        - 目标码率：1000kbps
     *        - 最小码率：500kbps
     *        - 最大码率：1520kbps
     */
    /**
     * @locale en
     * @brief 540P. The predefined configurations are as follows:
     *         - Resolution in landscape mode: 960x540
     *         - Resolution in portrait mode: 540x960
     *         - Frame rate: 15 fps
     *         - Target bitrate: 1000 kbps
     *         - Minimum bitrate: 500 kbps
     *         - Maximum bitrate: 1520 kbps
     */
    VeLiveVideoResolution540P = 2,

    /**
     * @locale zh
     * @brief 720P 分辨率。档位详细配置如下所示。
     *        - 横屏 1280x720
     *        - 竖屏 720x1280
     *        - 帧率：15fps
     *        - 目标码率：1200kbps
     *        - 最小码率：800kbps
     *        - 最大码率：1900kbps
     */
    /**
     * @locale en
     * @brief 720P. The predefined configurations are as follows:
     *         - Resolution in landscape mode: 1280x720
     *         - Resolution in portrait mode: 720x1280
     *         - Frame rate: 15 fps
     *         - Target bitrate: 1200 kbps
     *         - Minimum bitrate: 800 kbps
     *         - Maximum bitrate: 1900 kbps
     */
    VeLiveVideoResolution720P = 3,

    /**
     * @locale zh
     * @brief 1080P 分辨率。档位详细配置如下所示。
     *        - 横屏 1920x1080
     *        - 竖屏 1080x1920
     *        - 帧率：20 fps
     *        - 目标码率：2500kbps
     *        - 最小码率：1000kbps
     *        - 最大码率：3800kbps
     */
    /**
     * @locale en
     * @brief 1080P. The predefined configurations are as follows:
     *         - Resolution in landscape mode: 1920x1080
     *         - Resolution in portrait mode: 1080x1920
     *         - Frame rate: 20 fps
     *         - Target bitrate: 2500 kbps
     *         - Minimum bitrate: 1000 kbps
     *         - Maximum bitrate: 3800 kbps
     */
    VeLiveVideoResolution1080P = 4,
    
    /**
     * @locale zh
     * @brief 屏幕推流分辨率。档位详细配置如下所示。
     *        - 帧率：15fps
     *        - 目标码率：2500kbps
     *        - 最小码率：1000kbps
     *        - 最大码率：3800kbps
     */
    /**
     * @locale en
     * @brief The resolution of the streamed screen. The predefined configurations are as follows:
     *         - Frame rate: 15 fps
     *         - Target bitrate: 2500 kbps
     *         - Minimum bitrate: 1000 kbps
     *         - Maximum bitrate: 3800 kbps
     */
    VeLiveVideoResolutionScreen = 10
};

/**
 * @locale zh
 * @type keytype
 * @brief 推流器与服务器的连接状态。
 */
/**
 * @locale en
 * @type keytype
 * @brief The connection state between the live pusher and the server.
 */
typedef NS_ENUM(NSInteger, VeLivePushStatus) {
    /**
     * @locale zh
     * @brief 初始状态。
     */
    /**
     * @locale en
     * @brief The initial state.
     */
    VeLivePushStatusNone = 0,

    /**
     * @locale zh
     * @brief 正在连接服务器。
     */
    /**
     * @locale en
     * @brief Connecting to the server.
     */
    VeLivePushStatusConnecting = 1,

    /**
     * @locale zh
     * @brief 连接服务器成功。
     */
    /**
     * @locale en
     * @brief The connection with the server is established.
     */
    VeLivePushStatusConnectSuccess = 2,

    /**
     * @locale zh
     * @brief 重连服务器中。
     */
    /**
     * @locale en
     * @brief Reconnecting to the server.
     */
    VeLivePushStatusReconnecting = 3,
    
    /**
     * @locale zh
     * @brief 推流连接被终止。
     */
    /**
     * @locale en
     * @brief Stops connecting to the server.
     */
    VeLivePushStatusConnectStop = 4,
    
    /**
     * @locale zh
     * @brief 推流连接失败。
     */
    /**
     * @locale en
     * @brief Fails to connect to the server.
     */
    VeLivePushStatusConnectError = 5,
    
    /**
     * @locale zh
     * @brief 与服务器断开连接。
     */
    /**
     * @locale en
     * @brief The connection with the server is lost.
     */
    VeLivePushStatusDisconnected = 6
};

/**
 * @locale zh
 * @type keytype
 * @brief 定义了推流中首帧的类型，包括音视频的采集首帧、渲染首帧、编码完成首帧和发送首帧。
 */
/**
 * @locale en
 * @type keytype
 * @brief The type of the first frame.
 */
typedef NS_ENUM(NSInteger, VeLiveFirstFrameType) {
    /**
     * @locale zh
     * @brief 视频/音频采集首帧，采集首帧是从音频设备或视频设备（如麦克风、摄像头）获取的第一帧数据。
     */
    /**
     * @locale en
     * @brief The first audio or video frame captured by the microphone or the camera.
     */
    VeLiveFirstCaptureFrame = 0,

    /**
     * @locale zh
     * @brief 视频渲染首帧，渲染首帧是在渲染过程中在屏幕上显示的第一帧视频数据。
     */
    /**
     * @locale en
     * @brief The first video frame rendered, which is the first frame displayed on the screen.
     */
    VeLiveFirstRenderFrame = 1,

    /**
     * @locale zh
     * @brief 视频/音频编码完成首帧，编码完成首帧是编码为某种特定格式的第一帧数据。
     */
    /**
     * @locale en
     * @brief The first audio or video frame encoded.
     */
    VeLiveFirstEncodedFrame = 2,

    /**
     * @locale zh
     * @brief 视频/音频发送首帧，发送首帧是在发送过程中，通过网络传输的第一帧数据。
     */
    /**
     * @locale en
     * @brief The first audio or video frame transmitted through the network.
     */
    VeLiveFirstSendFrame = 3,
    
    /**
     * @locale en
     * @brief The first audio frame captured from the app after screen streaming starts.
     */
    /**
     * @locale zh
     * @brief 录屏采集开始后，获得的第一个 app 音频帧。
     */
    VeLiveFirstAppAudioCaptureFrame = 4,
};

/**
 * @locale zh
 * @type keytype
 * @brief 网络质量/状态。
 */
/**
 * @locale en
 * @type keytype
 * @brief The network quality.
 */
typedef NS_ENUM(NSInteger, VeLiveNetworkQuality) {
    /**
     * @locale zh
     * @brief 未查询到网络状态。
     */
    /**
     * @locale en
     * @brief Network status not found.
     */
    VeLiveNetworkQualityUnknown = -1,

    /**
     * @locale zh
     * @brief 网络差。
     */
    /**
     * @locale en
     * @brief Bad network condition.
     */
    VeLiveNetworkQualityBad = 0,

    /**
     * @locale zh
     * @brief 网络一般。
     */
    /**
     * @locale en
     * @brief Poor network condition.
     */
    VeLiveNetworkQualityPoor = 1,

    /**
     * @locale zh
     * @brief 网络状态佳。
     */
    /**
     * @locale en
     * @brief Good network condition.
     */
    VeLiveNetworkQualityGood = 2
};

/**
 * @locale zh
 * @type keytype
 * @brief 视频编码格式。
 */
/**
 * @locale en
 * @type keytype
 * @brief The video encoding format.
 */
typedef NS_ENUM(NSInteger, VeLiveVideoCodec) {
    /**
     * @locale zh
     * @brief 使用 H.264 视频编码。
     */
    /**
     * @locale en
     * @brief H.264.
     */
    VeLiveVideoCodecH264 = 0,
    /**
     * @locale zh
     * @brief 使用火山引擎自研 ByteVC1 视频编码。
     */
    /**
     * @locale en
     * @brief ByteVC1, an encoding format developed by BytePlus.
     */
    VeLiveVideoCodecByteVC1 = 1
};

/**
 * @locale zh
 * @type keytype
 * @brief AAC 音频编码档位。
 */
/**
 * @locale en
 * @type keytype
 * @brief AAC encoding format.
 */
typedef NS_ENUM(NSInteger, VeLiveAudioProfile) {
    /**
     * @locale zh
     * @brief LC-AAC 编码方式。
     */
    /**
     * @locale en
     * @brief LC-AAC.
     */
    VeLiveAudioAACProfileLC = 0,

    /**
     * @locale zh
     * @brief HEv1-AAC 编码方式。
     */
    /**
     * @locale en
     * @brief HEv1-AAC.
     */
    VeLiveAudioAACProfileHEv1 = 1,
    
    /**
     * @locale zh
     * @brief HEv2-AAC 编码方式。
     */
    /**
     * @locale en
     * @brief HEv2-AAC.
     */
    VeLiveAudioAACProfileHEv2
};

/**
 * @locale zh
 * @type keytype
 * @brief 输出的日志级别。
 */
/**
 * @locale en
 * @type keytype
 * @brief The output log level.
 */
typedef NS_ENUM(NSInteger, VeLivePusherLogLevel) {
    /**
     * @locale zh
     * @brief 输出 VERBOSE、DEBUG、INFO、WARNING 和 ERROR 级别的日志。
     */
    /**
     * @locale en
     * @brief Output VERBOSE, DEBUG, INFO, WARNING and ERROR.
     */
    VeLivePusherLogLevelVerbose = 0,

    /**
     * @locale zh
     * @brief 输出 DEBUG、INFO、WARNING 和 ERROR 级别的日志。
     */
    /**
     * @locale en
     * @brief Output DEBUG, INFO, WARNING and ERROR.
     */
    VeLivePusherLogLevelDebug = 1,

    /**
     * @locale zh
     * @brief 输出 INFO、WARNING 和 ERROR 级别的日志。
     */
    /**
     * @locale en
     * @brief Output INFO, WARNING and ERROR.
     */
    VeLivePusherLogLevelInfo = 2,

    /**
     * @locale zh
     * @brief 输出 WARNING 和 ERROR 级别的日志。
     */
    /**
     * @locale en
     * @brief Output WARNING and ERROR.
     */
    VeLivePusherLogLevelWarn = 3,

    /**
     * @locale zh
     * @brief 输出 ERROR 级别的日志。
     */
    /**
     * @locale en
     * @brief Output ERROR.
     */
    VeLivePusherLogLevelError = 4,

    /**
     * @locale zh
     * @brief 关闭日志。
     */
    /**
     * @locale en
     * @brief Disable logging.
     */
    VeLivePusherLogLevelNone = 5
};

/**
 * @locale zh
 * @type keytype
 * @brief 视频特效的许可证认证方式。
 */
/**
 * @locale en
 * @type keytype
 * @brief The authentication method for the special effects license.
 */
typedef NS_ENUM(NSInteger, VeLiveVideoEffectLicenseType) {
    /**
     * @locale zh
     * @brief 离线认证视频特效许可证。
     */
    /**
     * @locale en
     * @brief Authenticate offline.
     */
    VeLiveVideoEffectLicenseTypeOffLine = 0,

    /**
     * @locale zh
     * @brief 在线认证视频特效许可证。
     */
    /**
     * @locale en
     * @brief Authenticate online.
     */
    VeLiveVideoEffectLicenseTypeOnLine = 1,
};

/**
 * @locale zh
 * @type errorcode
 * @brief 推流回调错误码。SDK 内部遇到不可恢复的错误时，会通过 [onError:subcode:message:](155319#VeLivePusherObserver-onerror-subcode-message) 发送回调通知。
 */
/**
 * @locale en
 * @type errorcode
 * @brief The error code. When the SDK encounters an unrecoverable error, it will send a notification through the [onError:subcode:message:](docs-broadcast-sdk-for-ios-callback#VeLivePusherObserver-onerror-subcode-message) callback.
 */
typedef NS_ENUM(NSInteger, VeLivePusherCode) {
    /**
     * @locale zh
     * @brief 无错误。
     */
    /**
     * @locale en
     * @brief No error.
     */
    VeLivePusherSuccess = 0,
    
    /**
     * @locale zh
     * @brief License 错误，可能 License 集成错误或 License 过期，请检查 License 集成方式和有效性。
     */
    /**
     * @locale en
     * @brief SDK license error.
     */
    VeLivePusherInvalidLicense = -1,
    
    /**
     * @locale zh
     * @brief 参数错误，请检查入参，并重新调用。
     */
    /**
     * @locale en
     * @brief Parameter error.
     */
    VeLivePusherInvalidParameter = -2,

    /**
     * @locale zh
     * @brief 视频采集错误，可能未开启设备视频采集权限，请检查权限是否获取。
     */
    /**
     * @locale en
     * @brief Video capture error.
     */
    VeLivePusherVideoCaptureError = -3,

    /**
     * @locale zh
     * @brief 音频采集错误，可能未开启设备麦克风采集权限，请检查权限是否获取。
     */
    /**
     * @locale en
     * @brief Audio capture error.
     */
    VeLivePusherAudioCaptureError  = -4,

    /**
     * @locale zh
     * @brief 视频编码错误，可能配置了当前设备不支持的视频编码方式，请检查编码参数，并重新调用。如果故障未排除，请联系火山引擎[技术支持](https://console.volcengine.com/workorder/create?step=3&SubProductID=P00000076&FlowKey=iNcpuNlwBHbovcjeWlKP)。
     */
    /**
     * @locale en
     * @brief Video encoding error.
     */
    VeLivePusherVideoEncoderError  = -5,

    /**
     * @locale zh
     * @brief 音频编码错误，可能配置了当前设备不支持的音频编码方式，请检查编码参数，并重新调用。如果故障未排除，请联系火山引擎[技术支持](https://console.volcengine.com/workorder/create?step=3&SubProductID=P00000076&FlowKey=iNcpuNlwBHbovcjeWlKP)。
     */
    /**
     * @locale en
     * @brief Audio encoding error.
     */
    VeLivePusherAudioEncoderError  = -6,

    /**
     * @locale zh
     * @brief 网络发送错误，可能当前网络链路不通，或者开启了代理和关闭了网络权限，请检查网络后重新调用。如果故障未排除，请联系火山引擎[技术支持](https://console.volcengine.com/workorder/create?step=3&SubProductID=P00000076&FlowKey=iNcpuNlwBHbovcjeWlKP)。
     */
    /**
     * @locale en
     * @brief Network transmission error.
     */
    VeLivePusherTransportError  = -7,

    /**
     * @locale zh
     * @brief 视频特效错误，请检查视频特效 SDK 是否已经集成并且初试化成功。检查特效资源路径是否配置正确。如果故障未排除，请联系火山引擎[技术支持](https://console.volcengine.com/workorder/create?step=3&SubProductID=P00000076&FlowKey=iNcpuNlwBHbovcjeWlKP)。
     */
    /**
     * @locale en
     * @brief Special effects error.
     */
    VeLivePusherVideoEffectError  = -8,

    /**
     * @locale zh
     * @brief 音频模块错误，请联系火山引擎[技术支持](https://console.volcengine.com/workorder/create?step=3&SubProductID=P00000076&FlowKey=iNcpuNlwBHbovcjeWlKP)。
     */
    /**
     * @locale en
     * @brief Audio error.
     */
    VeLivePusherAudioDeviceError  = -9,
    
    /**
     * @locale zh
     * @brief 调用 switchVideoCapture:{@link #VeLivePusher#switchVideoCapture:} 切换视频采集类型失败。请确保视频采集已通过 startVideoCapture:{@link #VeLivePusher#startVideoCapture:} 成功开启，且应用已获得目标采集设备（如摄像头）的使用权限。
     */
    /**
     * @locale en
     * @brief Failed to switch video capture type when calling switchVideoCapture:{@link #VeLivePusher#switchVideoCapture:}. Ensure that video capture has been started via startVideoCapture:{@link #VeLivePusher#startVideoCapture:} and the app has been granted permission to use the target capture device such as camera.
     */
    VeLivePusherSwitchVideoCaptureError = -10,
    
    /**
     * @locale zh
     * @brief 调用 switchAudioCapture:{@link #VeLivePusher#switchAudioCapture:} 切换音频采集类型失败。请确保音频采集已通过 startAudioCapture:{@link #VeLivePusher#startAudioCapture:} 成功开启，且应用已获得目标采集设备（如麦克风）的使用权限。
     */
    /**
     * @locale en
     * @brief Failed to switch audio capture type when calling switchAudioCapture:{@link #VeLivePusher#switchAudioCapture:}. Ensure that audio capture has been started via startAudioCapture:{@link #VeLivePusher#startAudioCapture:} and the app has been granted permission to use the target capture device such as microphone.
     */
    VeLivePusherSwitchAudioCaptureError = -11,

    /**
     * @locale zh
     * @brief 其他错误类型，请联系火山引擎[技术支持](https://console.volcengine.com/workorder/create?step=3&SubProductID=P00000076&FlowKey=iNcpuNlwBHbovcjeWlKP)。
     */
    /**
     * @locale en
     * @brief Other error.
     */
    VeLivePusherError  = -100,
};

/**
 * @locale zh
 * @type errorcode
 * @brief 推流过程错误细分。
 */
/**
 * @locale en
 * @type errorcode
 * @brief Push-stream error.
 */
typedef NS_ENUM(NSInteger, VeLivePusherErrorCode) {
    /**
     * @locale zh
     * @brief License 验证错误，可能是由于 License 无效或过期。
     */
    /**
     * @locale en
     * @brief SDK license error, possibly caused by an invalid or expired certificate.
     */
    VeLivePusherInvalidLicenseSubErrorCode = -100,
    
    /**
     * @locale zh
     * @brief 您使用的基础版 License 暂不支持 H.265 硬件编码，请登录火山引擎控制台获取高级版 License。
     */
    /**
     * @locale en
     * @brief The current SDK license does not support H.265.
     */
    VeLivePusherInvalidLicenseUnsupportH265 = -101,
    /**
     * @locale zh
     * @brief 参数错误，可能是由于传入的参数类型或值不符合预期。
     */
    /**
     * @locale en
     * @brief Parameter error, possibly caused by an invalid parameter value or parameter type.
     */
    VeLivePusherInvalidParameterSubErrorCode = -200,
    /**
     * @locale zh
     * @brief 参数错误，屏幕推流传入的 AppGroupIdentifier 错误。
     */
    /**
     * @locale en
     * @brief Parameter error, screen capture AppGroupIdentifier parameter error.
     */
    VeLivePusherInvalidParameterScreenCaptureAppGroupIdentifierSubErrorCode = -201,
    
    /**
     * @locale zh
     * @brief 视频采集类型错误，可能是由于不支持的视频采集类型或者设备不兼容。
     */
    /**
     * @locale en
     * @brief Video capture type error, possibly caused by an unsupported video capture type or capture device.
     */
    VeLivePusherVideoCaptureTypeError = -301,
    /**
     * @locale zh
     * @brief 视频采集权限错误，可能是由于应用没有获取到视频设备的访问权限。
     */
    /**
     * @locale en
     * @brief Video capture permission error, possibly caused by the lack of access to the video device.
     */
    VeLivePusherVideoCapturePermissionError = -302,
    /**
      * @locale zh
      * @brief 将视频采集类型设置为 `VeLiveVideoCaptureCustomImage`（静态图片）后，未调用 updateCustomImage:{@link #VeLivePusher#updateCustomImage:} 方法设置静态图片，导致采集失败。
      */
     /**
      * @locale en
      * @brief After setting the video capture type to `VeLiveVideoCaptureCustomImage` (static image), the updateCustomImage:{@link #VeLivePusher#updateCustomImage:} method was not called to set the static image, resulting in capture failure.
      */
    VeLivePusherVideoCaptureNoCustomImage = -303,
   /**
      * @locale zh
      * @brief 将视频采集类型设置为 `VeLiveVideoCaptureLastFrame`（尾帧）后，未采集到尾帧导致采集失败。请至少调用一次 startVideoCapture:{@link #VeLivePusher#startVideoCapture:} 方法，切换至其他视频采集类型。
      */
     /**
      * @locale en
      * @brief After setting the video capture type to `VeLiveVideoCaptureLastFrame` (last frame), capture failed because the last frame was not captured. Call the startVideoCapture:{@link #VeLivePusher#startVideoCapture:} method at least once to switch to another video capture type.
      */
    VeLivePusherVideoCaptureNoLastFrame = -304,
    /**
     * @locale zh
     * @brief 音频采集类型错误，可能是由于不支持的音频采集类型或者设备不兼容。
     */
    /**
     * @locale en
     * @brief Audio capture type error, possibly caused by an unsupported audio capture type or capture device.
     */
    VeLivePusherAudioCaptureTypeError = -401,
    /**
     * @locale zh
     * @brief 音频采集权限错误，可能是由于应用没有获取到音频设备的访问权限。
     */
    /**
     * @locale en
     * @brief Audio capture permission error, possibly caused by the lack of access to the audio device.
     */
    VeLivePusherAudioCapturePermissionError = -402,
    /**
     * @locale zh
     * @brief 视频编码错误，可能是由于视频编码器的配置问题或者编码过程中出现错误。
     */
    /**
     * @locale en
     * @brief Video encoding error, possibly caused by a configuration issue with the video encoder or an error during encoding.
     */
    VeLivePusherVideoEncoderSubErrorCode = -500,
    
    /**
     * @locale zh
     * @brief 开启外部视频采集后，长时间未调用 pushExternalVideoFrame:{@link #VeLivePusher#pushExternalVideoFrame:} 方法推送视频帧，导致视频编码失败。
     */
    /**
     * @locale en
     * @brief Video encoding failed because the pushExternalVideoFrame:{@link #VeLivePusher#pushExternalVideoFrame:} method was not called for a long time to push video frames after enabling external video capture.
     */
    VeLivePusherVideoEncoderNoDataErrorCode = -501,
    /**
     * @locale zh
     * @brief 音频编码错误，可能是由于音频编码器的配置问题或者编码过程中出现错误。
     */
    /**
     * @locale en
     * @brief Audio encoding error, possibly caused by a configuration issue with the audio encoder or an error during encoding.
     */
    VeLivePusherAudioEncoderSubErrorCode = -600,
     /**
      * @locale zh
      * @brief 开启外部音频采集后，长时间未调用 pushExternalAudioFrame:{@link #VeLivePusher#pushExternalAudioFrame:} 方法推送音频帧，导致音频编码失败。
      */
     /**
      * @locale en
      * @brief Audio encoding failed because the pushExternalAudioFrame:{@link #VeLivePusher#pushExternalAudioFrame:} method was not called for a long time to push audio frames after enabling external audio capture.
      */
    VeLivePusherAudioEncoderNoDataCode = -601,
    /**
     * @locale zh
     * @brief 网络错误，可能是由于网络连接的问题，如网络不稳定、网络延迟过高等。
     */
    /**
     * @locale en
     * @brief Network error, which might be caused by network connection issues such as network instability or high latency.
     */
    VeLivePusherTransportSubErrorCode = -700,
    /**
     * @locale zh
     * @brief 视频特效错误，可能是由于视频特效处理中出现的问题。
     */
    /**
     * @locale en
     * @brief Special effects error, possibly caused by issues with video processing.
     */
    VeLivePusherVideoEffectSubErrorCode = -800,
    /**
     * @locale zh
     * @brief 音频模块错误，可能是由于音频模块处理过程中出现的问题。
     */
    /**
     * @locale en
     * @brief Audio device error.
     */
    VeLivePusherAudioDeviceSubErrorCode = -900,
    /**
     * @locale zh
     * @brief 内部错误，请通过提交工单联系[技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076)，获取帮助。
     */
    /**
     * @locale en
     * @brief Internal error. You can [create a ticket](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) to contact the BytePlus technical support for help.
     */
    VeLivePusherInternalError = -10001,
};

#pragma mark - 采集相关枚举
/**
 * @locale zh
 * @type keytype
 * @brief 视频采集类型。
 */
/**
 * @locale en
 * @type keytype
 * @brief Video capture type.
 */
typedef NS_ENUM(NSInteger, VeLiveVideoCaptureType) {
    /**
     * @locale zh
     * @brief 使用前置摄像头进行视频采集。
     */
    /**
     * @locale en
     * @brief Capture the video with the front-facing camera.
     */
    VeLiveVideoCaptureFrontCamera = 0,

    /**
     * @locale zh
     * @brief 使用后置摄像头进行视频采集。
     */
    /**
     * @locale en
     * @brief Capture the video with the rear camera.
     */
    VeLiveVideoCaptureBackCamera = 1,

    /**
     * @locale zh
     * @hidden (iOS)
     * @brief 使用设备的双摄进行视频采集。
     */
    /**
     * @locale en
     * @hidden (iOS)
     * @brief Capture the video with dual cameras.
     */
    VeLiveVideoCaptureDualCamera = 2,
    
    /**
     * @locale zh
     * @brief 使用外部设备或源进行视频采集。
     */
    /**
     * @locale en
     * @brief Capture the video with an external device or source.
     */
    VeLiveVideoCaptureExternal = 4,
    
    /**
     * @locale zh
     * @brief 使用指定的静态图片作为视频源。
     */
    /**
     * @locale en
     * @brief Use a static image as the video source.
     */
    VeLiveVideoCaptureCustomImage = 5,
    
    /**
     * @locale zh
     * @brief 使用最近采集的一帧图像重复作为视频源。
     */
    /**
     * @locale en
     * @brief Use the last frame as the video source.
     */
    VeLiveVideoCaptureLastFrame = 6,
    
    /**
     * @locale zh
     * @brief 使用黑色帧作为视频源，一般用于调试或特殊需求。
     */
    /**
     * @locale en
     * @brief Use a black frame as the video source. This is usually used for debugging purposes or in special circumstances.
     */
    VeLiveVideoCaptureDummyFrame = 7,
};

/**
 * @locale zh
 * @type keytype
 * @brief 音频采集类型。
 */
/**
 * @locale en
 * @type keytype
 * @brief Audio capture type.
 */
typedef NS_ENUM(NSInteger, VeLiveAudioCaptureType) {
    /**
     * @locale zh
     * @brief 使用默认麦克风设备进行音频采集。
     */
    /**
     * @locale en
     * @brief Capture the audio with the default microphone.
     */
    VeLiveAudioCaptureMicrophone = 0,

    /**
     * @locale zh
     * @brief 使用语音通话模式进行音频采集，此模式下会启动硬件的 3A 功能，即自动增益控制、自动频率控制和自动噪声抑制。
     */
    /**
     * @locale en
     * @brief Capture the audio in voice call mode, which will activate the 3A features of the hardware, including automatic gain control, automatic frequency control, and automatic noise suppression.
     */
    VeLiveAudioCaptureVoiceCommunication = 1,

    /**
     * @locale zh
     * @brief 使用外部设备或源进行音频采集。
     */
    /**
     * @locale en
     * @brief Capture the audio with an external device or source.
     */
    VeLiveAudioCaptureExternal = 2,
    
    /**
     * @locale zh
     * @brief 使用静音帧作为音频源。
     */
    /**
     * @locale en
     * @brief Use muted frames as the audio source.
     */
    VeLiveAudioCaptureMuteFrame = 3,
};

#pragma mark - 视频相关枚举
/**
 * @locale zh
 * @type keytype
 * @brief 推流视频数据类型。
 */
/**
 * @locale en
 * @type keytype
 * @brief The data type of the video.
 */
typedef NS_ENUM(NSInteger, VeLiveVideoBufferType) {
    /**
     * @locale zh
     * @brief 未知视频数据类型，当未指定输入视频数据的格式时，会默认为此类型。
     */
    /**
     * @locale en
     * @brief Unknown data type, which is the default type if you do not specify any type.
     */
    VeLiveVideoBufferTypeUnKnown = -1,

    /**
     * @locale zh
     * @brief 视频数据类型为 CVPixelBuffer。
     */
    /**
     * @locale en
     * @brief CVPixelBuffer.
     */
    VeLiveVideoBufferTypePixelBuffer = 0,

    /**
     * @locale zh
     * @brief 视频数据类型为 CMSampleBufferRef。
     */
    /**
     * @locale en
     * @brief CMSampleBufferRef.
     */
    VeLiveVideoBufferTypeSampleBuffer = 1,

    /**
     * @locale zh
     * @brief 视频数据类型为 NSData。
     */
    /**
     * @locale en
     * @brief NSData.
     */
    VeLiveVideoBufferTypeNSData = 2,

    /**
     * @locale zh
     * @brief 视频数据类型为 OpenGL 纹理。
     */
    /**
     * @locale en
     * @brief OpenGL texture.
     */
    VeLiveVideoBufferTypeTexture = 3
};

/**
 * @locale zh
 * @type keytype
 * @brief 视频编码帧类型，指定视频编码后的帧类型。
 */
/**
 * @locale en
 * @type keytype
 * @brief The type of the encoded video frame.
 */
typedef NS_ENUM(NSInteger, VeLiveVideoEncodeFrameType) {
    /**
     * @locale zh
     * @brief IDR 帧类型，关键帧，帧序列中的第一帧或者在视频切换点的帧。
     */
    /**
     * @locale en
     * @brief IDR frame.
     */
    VeLiveVideoEncodeFrameTypeIDR = 1,

    /**
     * @locale zh
     * @brief SPS/PPS 帧类型，序列参数集 SPS 和图像参数集 PPS 帧，通常与 IDR 帧一起发送。
     */
    /**
     * @locale en
     * @brief SPS/PPS frame.
     */
    VeLiveVideoEncodeFrameTypeSPSPPS = 2,

    /**
     * @locale zh
     * @brief B 帧类型，双向预测内插帧，根据前后帧来预测当前帧的内容。
     */
    /**
     * @locale en
     * @brief B frame.
     */
    VeLiveVideoEncodeFrameTypeB = 3,

    /**
     * @locale zh
     * @brief P 帧类型，向前预测帧，只根据前一帧来预测当前帧的内容。
     */
    /**
     * @locale en
     * @brief P frame.
     */
    VeLiveVideoEncodeFrameTypeP = 4,
};

/**
 * @locale zh
 * @type keytype
 * @brief 视频帧的数据格式。
 */
/**
 * @locale en
 * @type keytype
 * @brief The data format of the video frame.
 */
typedef NS_ENUM(NSInteger, VeLivePixelFormat) {
    /**
     * @locale zh
     * @brief 未知格式。
     */
    /**
     * @locale en
     * @brief Unknown format.
     */
    VeLivePixelFormatUnknown = -1,
    
    /**
     * @locale zh
     * @brief I420 格式。
     */
    /**
     * @locale en
     * @brief I420.
     */
    VeLivePixelFormatI420 = 0,

    /**
     * @locale zh
     * @brief NV12 格式。
     */
    /**
     * @locale en
     * @brief NV12.
     */
    VeLivePixelFormatNV12 = 1,

    /**
     * @locale zh
     * @brief NV21 格式。
     */
    /**
     * @locale en
     * @brief NV21 format.
     */
    VeLivePixelFormatNV21 = 2,

    /**
     * @locale zh
     * @brief RAGBA 格式。
     */
    /**
     * @locale en
     * @brief RAGBA.
     */
    VeLivePixelFormatBGRA32 = 3,

    /**
     * @locale zh
     * @brief OpenGL 2D 纹理。
     */
    /**
     * @locale en
     * @brief OpenGL 2D texture.
     */
    VeLivePixelFormat2DTexture = 4
};

/**
 * @locale zh
 * @type keytype
 * @brief 视频帧旋转角度。以 App 方向为旋转参考系。
 */
/**
 * @locale en
 * @type keytype
 * @brief The rotation angle of the video frame relative to the app.
 */
typedef NS_ENUM(NSInteger, VeLiveVideoRotation) {
    /**
     * @locale zh
     * @brief 不旋转。
     */
    /**
     * @locale en
     * @brief Do not rotate.
     */
    VeLiveVideoRotation0 = 0,

    /**
     * @locale zh
     * @brief 顺时针旋转 90 度。
     */
    /**
     * @locale en
     * @brief Rotate by 90 degrees clockwise.
     */
    VeLiveVideoRotation90 = 1,

    /**
     * @locale zh
     * @brief 顺时针旋转 180 度。
     */
    /**
     * @locale en
     * @brief Rotate by 180 degrees clockwise.
     */
    VeLiveVideoRotation180 = 2,

    /**
     * @locale zh
     * @brief 顺时针旋转 270 度。
     */
    /**
     * @locale en
     * @brief Rotate by 270 degrees clockwise.
     */
    VeLiveVideoRotation270 = 3
};
/**
 * @locale zh
 * @type keytype
 * @brief 视频流畅度等级，用于评估和描述视频播放的流畅程度。
 */
/**
 * @locale en
 * @type keytype
 * @brief The fluency level of the video.
 */
typedef NS_ENUM(NSInteger, VeLiveVideoFluencyLevel) {
    /**
     * @locale zh
     * @brief 流畅，帧率能达到预设的目标帧率。
     */
    /**
     * @locale en
     * @brief Smooth. The frame rate reaches the expected rate.
     */
    VeLiveVideoFluencyLevelSmooth = 0,

    /**
     * @locale zh
     * @brief 一般卡顿，帧率比预设的目标帧率低 1fps～3fps。
     */
    /**
     * @locale en
     * @brief Minor freeze. The frame rate is 1 to 3 fps lower than the expected rate.
     */
    VeLiveVideoFluencyLevelSluggish = 1,
    
    /**
     * @locale zh
     * @brief 严重卡顿，帧率比预设的目标帧率低 4fps 以上。
     */
    /**
     * @locale en
     * @brief Severe freeze. The frame rate is 4 fps lower than the expected rate.
     */
    VeLiveVideoFluencyLevelBlocked = 2,
    
    /**
     * @locale zh
     * @brief 完全卡住，帧率低于 2fps。
     */
    /**
     * @locale en
     * @brief Completely frozen. The frame rate is below 2 fps.
     */
    VeLiveVideoFluencyLevelStuck = 3,
};


/**
 * @locale zh
 * @type keytype
 * @brief 视频镜像类型。
 */
/**
 * @locale en
 * @type keytype
 * @brief The mirror type.
 */
typedef NS_ENUM(NSInteger, VeLiveVideoMirrorType) {
    /**
     * @locale zh
     * @brief 对采集画面的镜像控制。开启时，预览和推流画面都会呈现为镜像状态。
     */
    /**
     * @locale en
     * @brief Mirror the captured video. When turned on, both the preview and the pushed video are mirrored.
     */
    VeLiveVideoMirrorCapture = 0,

    /**
     * @locale zh
     * @brief 对预览画面的镜像控制。开启时，只有主播预览画面呈现镜像状态。
     */
    /**
     * @locale en
     * @brief Mirror the preview. When turned on, only the preview is mirrored.
     */
    VeLiveVideoMirrorPreview = 1,
    
    /**
     * @locale zh
     * @brief 对编码前画面的镜像控制。开启时，主播推流画面呈现镜像状态。
     */
    /**
     * @locale en
     * @brief Mirror the video before encoding. When turned on, only the pushed video is mirrored.
     */
    VeLiveVideoMirrorPushStream = 2,
};

#pragma mark - 音频相关枚举
/**
 * @locale zh
 * @type keytype
 * @brief 推流音频数据类型。
 */
/**
 * @locale en
 * @type keytype
 * @brief The data type of the pushed audio.
 */
typedef NS_ENUM(NSInteger, VeLiveAudioBufferType) {
    /**
     * @locale zh
     * @brief 未知的音频数据类型。
     */
    /**
     * @locale en
     * @brief Unknown data type.
     */
    VeLiveAudioBufferTypeUnknown = -1,

    /**
     * @locale zh
     * @brief 音频数据类型为 CMSampleBufferRef。
     */
    /**
     * @locale en
     * @brief CMSampleBufferRef.
     */
    VeLiveAudioBufferTypeSampleBuffer = 0,

    /**
     * @locale zh
     * @brief 音频数据类型为 NSData。
     */
    /**
     * @locale en
     * @brief NSData.
     */
    VeLiveAudioBufferTypeNSData = 1,
};

/**
 * @locale zh
 * @type keytype
 * @brief 推流音频采样率。
 */
/**
 * @locale en
 * @type keytype
 * @brief The sample rate of the pushed audio.
 */
typedef NS_ENUM(NSInteger, VeLiveAudioSampleRate) {
    /**
     * @locale zh
     * @brief 44.1k 采样，适用于大多数音频处理场景，是音乐 CD 的标准采样率。
     */
    /**
     * @locale en
     * @brief 44.1K. This sample rate is suitable for most audio processing scenarios, and is the standard sampling rate for music CDs.
     */
    VeLiveAudioSampleRate44100 = 44100,
};

/**
 * @locale zh
 * @type keytype
 * @brief 推流音频声道数，决定音频的立体感。
 */
/**
 * @locale en
 * @type keytype
 * @brief The number of audio channels for streaming.
 */
typedef NS_ENUM(NSInteger, VeLiveAudioChannel) {
    /**
     * @locale zh
     * @brief 立体声，适用于音乐播放，提供更丰富的音频体验。
     */
    /**
     * @locale en
     * @brief Stereo, which provides a richer audio experience and is suitable for music playback.
     */
    VeLiveAudioChannelStereo = 2,
};

/**
 * @locale zh
 * @type keytype
 * @brief 音量等级，用于评估和控制音频的响度。
 */
/**
 * @locale en
 * @type keytype
 * @brief The volume level.
 */
typedef NS_ENUM(NSInteger, VeLiveAudioPowerLevel) {
    /**
     * @locale zh
     * @brief 无声，音量 ≤ 1dB。
     */
    /**
     * @locale en
     * @brief Muted. The volume is 1 dB or less.
     */
    VeLiveAudioPowerLevelSilent = 0,

    /**
     * @locale zh
     * @brief 安静，音量 15dB 以下。
     */
    /**
     * @locale en
     * @brief Quiet. The volume is below 15 dB.
     */
    VeLiveAudioPowerLevelQuiet = 1,
    
    /**
     * @locale zh
     * @brief 轻声，接近耳语音量，音量为 16dB～30dB 之间。
     */
    /**
     * @locale en
     * @brief Soft, close to whisper. The volume is between 16 dB and 30 dB.
     */
    VeLiveAudioPowerLevelLight = 2,
    
    /**
     * @locale zh
     * @brief 正常，音量适宜，类似正常对话的音量，音量为 30dB～60dB 之间。
     */
    /**
     * @locale en
     * @brief Normal, similar to the volume in a daily conversation. The volume is between 30 dB and 60 dB.
     */
    VeLiveAudioPowerLevelNormal = 3,
    
    /**
     * @locale zh
     * @brief 较大，音量较高，类似咖啡馆、餐厅的环境噪音，音量为 61dB～85dB 之间。
     */
    /**
     * @locale en
     * @brief Loud, similar to the volume of the noise at cafes. The volume is between 61 dB and 85 dB.
     */
    VeLiveAudioPowerLevelLoud = 4,
    
    /**
     * @locale zh
     * @brief 吵闹，音量极高，类似于繁忙的街道或者是音乐会现场，音量超过 85dB。
     */
    /**
     * @locale en
     * @brief Noisy, similar to the volume of the noise on a busy street or at a concert. The volume is higher than 85 dB.
     */
    VeLiveAudioPowerLevelNoisy = 5,
};
/**
 * @locale zh
 * @type keytype
 * @brief 视频帧来源。
 */
/**
 * @locale en
 * @type keytype
 * @brief The source of the video frame.
 */
typedef NS_ENUM(NSInteger, VeLiveVideoFrameSource) {
    /**
     * @locale zh
     * @brief 采集到的原始视频帧。这是从设备的摄像头或其他视频输入源获取的视频帧。
     */
    /**
     * @locale en
     * @brief The original video frame captured by the camera or other video sources.
     */
    VeLiveVideoFrameSourceCapture = 1<<0,
    
    /**
     * @locale zh
     * @brief 编码前的视频帧。这是通过各种处理（例如滤镜、旋转等）后，准备进行编码的视频帧。
     */
    /**
     * @locale en
     * @brief The video frame prior to encoding after undergoing various processes, such as filtering and rotation.
     */
    VeLiveVideoFrameSourcePreEncode = 1<<1,
};
/**
 * @locale zh
 * @type keytype
 * @brief 音频帧来源。
 */
/**
 * @locale en
 * @type keytype
 * @brief The source of the audio frame.
 */
typedef NS_ENUM(NSInteger, VeLiveAudioFrameSource) {
    /**
     * @locale zh
     * @brief 采集到的原始音频帧。这是从设备的麦克风或其他音频输入源获取的音频帧。
     */
    /**
     * @locale en
     * @brief The original audio frame captured by the microphone or other audio sources.
     */
    VeLiveAudioFrameSourceCapture = 1<<0,
    
    /**
     * @locale zh
     * @brief 编码前的音频帧。这是通过各种处理（例如噪音消除、回声消除等）后，准备进行编码的音频帧。
     */
    /**
     * @locale en
     * @brief The audio frame prior to encoding after undergoing various processes, such as noise cancellation and echo cancellation.
     */
    VeLiveAudioFrameSourcePreEncode = 1<<1,
};

/**
 * @locale zh
 * @type keytype
 * @brief 推流渲染模式。
 */
/**
 * @locale en
 * @type keytype
 * @brief The render mode.
 */
typedef NS_ENUM(NSInteger, VeLivePusherRenderMode) {
    /**
     * @locale zh
     * @brief 视窗填满优先。视频帧等比缩放，直至视窗被视频填满。如果视频帧长宽比例与视窗不同，视频帧的多出部分将无法显示。
     */
    /**
     * @locale en
     * @brief Uniformly scale the video until the screen is completely filled. Part of the video may be cropped.
     */
    VeLivePusherRenderModeHidden = 0,
    
    /**
     * @locale zh
     * @brief 视频帧内容全部显示优先。视频尺寸等比缩放，优先保证视频内容全部显示。当视频尺寸与显示窗口尺寸不一致时，会把窗口未被填满的区域填充成背景颜色。
     */
    /**
     * @locale en
     * @brief Display the full video. The video is uniformly scaled until one dimension of the video hits the boundary of the screen. Any remaining space on the screen will be filled with background color.
     */
    VeLivePusherRenderModeFit = 1,
    
    /**
     * @locale zh
     * @brief 视频帧自适应画布。视频帧非等比缩放，直至画布被填满。在此过程中，视频帧的长宽比例可能会发生变化。
     */
    /**
     * @locale en
     * @brief Stretch the video to fill the screen. The aspect ratio of the video might change.
     */
    VeLivePusherRenderModeFill = 2,
};

NS_ASSUME_NONNULL_BEGIN

/**
 * @locale zh
 * @type keytype
 * @brief 推流视频编码参数。
 */
/**
 * @locale en
 * @type keytype
 * @brief The video encoding configurations.
 */
@interface VeLiveVideoEncoderConfiguration : NSObject

- (instancetype)init NS_UNAVAILABLE;

+ (instancetype)new NS_UNAVAILABLE;

/**
 * @locale zh
 * @brief 初始化方法，用于创建一个 VeLiveVideoEncoderConfiguration{@link #VeLiveVideoEncoderConfiguration} 对象，并指定视频的分辨率。
 * @param resolution 视频的分辨率，详情请参见 VeLiveVideoResolution{@link #VeLiveVideoResolution}。
 * @return <br>
 *       创建的 VeLiveVideoEncoderConfiguration{@link #VeLiveVideoEncoderConfiguration} 对象。
 */
/**
 * @locale en
 * @brief Creates a VeLiveVideoEncoderConfiguration{@link #VeLiveVideoEncoderConfiguration} object and specifies the video resolution.
 * @param resolution The video resolution. See VeLiveVideoResolution{@link #VeLiveVideoResolution} for details.
 * @return  <br>
 *        The VeLiveVideoEncoderConfiguration{@link #VeLiveVideoEncoderConfiguration} object.
 */
- (instancetype)initWithResolution:(VeLiveVideoResolution)resolution NS_DESIGNATED_INITIALIZER;

/**
 * @locale zh
 * @brief 推流视频分辨率，默认值为 `VeLiveVideoResolution720P`，详情请参见 [VeLiveVideoResolution](#VeLiveVideoResolution)。
 */
/**
 * @locale en
 * @brief The video resolution. See [VeLiveVideoResolution](#VeLiveVideoResolution) for details. The default value is `VeLiveVideoResolution720P`.
 */
@property (nonatomic, assign, readonly) VeLiveVideoResolution resolution;

/**
 * @locale zh
 * @brief 推流视频编码格式，默认值为 `VeLiveVideoCodecH264`，详情请参见 [VeLiveVideoCodec](#VeLiveVideoCodec)。
 */
/**
 * @locale en
 * @brief The video codec. The default value is `VeLiveVideoCodecH264`. See [VeLiveVideoCodec](#VeLiveVideoCodec) for details.
 */
@property (nonatomic, assign) VeLiveVideoCodec codec;

/**
 * @locale zh
 * @brief 视频目标编码码率，单位为 kbps，默认值由 `resolution` 参数值决定。
 */
/**
 * @locale en
 * @brief The target video encoding bitrate, in Kbps. The default value depends on the value of the `resolution` parameter.
 */
@property (nonatomic, assign) int bitrate;

/**
 * @locale zh
 * @brief 视频最小编码码率，单位为 kbps，默认值由 `resolution` 参数值决定；如果开启自适应码率，推流 SDK 根据网络情况进行编码码率自适应调整的最小码率。
 */
/**
 * @locale en
 * @brief The minimum video encoding bitrate, in Kbps, when the adaptive bitrate (ABR) feature is enabled. The default value depends on the value of the `resolution` parameter.
 */
@property (nonatomic, assign) int minBitrate;

/**
 * @locale zh
 * @brief 视频最大编码码率，单位为 kbps，默认值由 `resolution` 参数值决定；如果开启自适应码率，推流 SDK 根据网络情况进行编码码率自适应调整的最大码率。
 */
/**
 * @locale en
 * @brief The maximum video encoding bitrate, in Kbps, when the adaptive bitrate (ABR) feature is enabled. The default value depends on the value of the `resolution` parameter.
 */
@property (nonatomic, assign) int maxBitrate;

/**
 * @locale zh
 * @brief 视频 GOP 大小，单位为 s，默认值为 `2`。
 */
/**
 * @locale en
 * @brief The video GOP size, in seconds. The default value is `2`.
 */
@property (nonatomic, assign) int gopSize;

/**
 * @locale zh
 * @brief 视频编码帧率，单位为 fps，默认值为 `15`。
 */
/**
 * @locale en
 * @brief The encoded frame rate, in fps. The default value is `15`.
 */
@property (nonatomic, assign) int fps;

/**
 * @locale zh
 * @brief 是否启用 B 帧，默认值为 `NO`，支持的取值包括：<br>
 *    - `YES`：开启；
 *    - `NO`：关闭。
 */
/**
 * @locale en
 * @brief Whether to enable B frames. <br>
 *     - `YES`: Enable.
 *     - `NO`: (Default) Disable.
 */
@property (nonatomic, assign) BOOL enableBFrame;

/**
 * @locale zh
 * @brief 是否开启硬件编码，默认值为 `YES`，支持的取值包括：<br>
 *        - `YES`：开启。
 *        - `NO`：关闭。
 */
/**
 * @locale en
 * @brief Whether to enable hardware encoding.<br>
 *        - `YES`: Enable.
 *        - `NO`: Disable.
 */
@property (nonatomic, assign) BOOL enableAccelerate;
@end

/**
 * @locale zh
 * @type keytype
 * @brief 推流音频编码参数。
 */
/**
 * @locale en
 * @type keytype
 * @brief The audio encoding configurations.
 */
@interface VeLiveAudioEncoderConfiguration : NSObject
/**
 * @locale zh
 * @brief 音频编码码率，单位为 kbps，默认值为 `64`。
 */
/**
 * @locale en
 * @brief The audio encoding bitrate, in Kbps. The default value is `64`.
 */
@property (nonatomic, assign) int bitrate;

/**
 * @locale zh
 * @brief 音频编码采样率，默认值为 `VeLiveAudioSampleRate44100`，详情请参见 [VeLiveAudioSampleRate](#VeLiveAudioSampleRate)。
 */
/**
 * @locale en
 * @brief The encoding sample rate. The default value is `VeLiveAudioSampleRate44100`. See [VeLiveAudioSampleRate](#VeLiveAudioSampleRate) for details.
 */
@property (nonatomic, assign) VeLiveAudioSampleRate sampleRate;

/**
 * @locale zh
 * @brief 音频声道数，默认值为 `VeLiveAudioChannelStereo`，详情请参见 [VeLiveAudioChannel](#VeLiveAudioChannel)。
 */
/**
 * @locale en
 * @brief The number of audio channels. The default value is `VeLiveAudioChannelStereo`. See [VeLiveAudioChannel](#VeLiveAudioChannel) for details.
 */
@property (nonatomic, assign) VeLiveAudioChannel channel;

/**
 * @locale zh
 * @brief AAC 编码类型，默认值为 `VeLiveAudioAACProfileLC`。详情请参见 [VeLiveAudioProfile](#VeLiveAudioProfile)。
 */
/**
 * @locale en
 * @brief The AAC encoding format. The default value is `VeLiveAudioAACProfileLC`. See [VeLiveAudioProfile](#VeLiveAudioProfile) for details.
 */
@property (nonatomic, assign) VeLiveAudioProfile profile;

@end

/**
 * @locale zh
 * @type keytype
 * @brief 推流端本地文件录制配置。
 */
/**
 * @locale en
 * @type keytype
 * @brief The local recording configurations.
 */
@interface VeLiveFileRecorderConfiguration : NSObject

/**
 * @locale zh
 * @brief 录制的视频宽度，单位为 px，默认值为 `360`。
 */
/**
 * @locale en
 * @brief The width of the recorded video, in pixels. The default value is `360`.
 */
@property (nonatomic, assign) int width;

/**
 * @locale zh
 * @brief 录制的视频高度，单位为 px，默认值为 `640`。
 */
/**
 * @locale en
 * @brief The height of the recorded video, in pixels. The default value is `640`.
 */
@property (nonatomic, assign) int height;

/**
 * @locale zh
 * @deprecated
 * @brief 录制的视频帧率，默认值为 `15`，取值范围为 [1,15]。
 */
/**
 * @locale en
 * @deprecated
 * @brief The frame rate of the recorded video. The default value is `15`. The value range is [1,15].
 */
@property (nonatomic, assign) int fps;

/**
 * @locale zh
 * @brief 录制的视频编码码率，单位为 kbps，默认值为 `2000`。
 */
/**
 * @locale en
 * @brief The encoding bitrate of the recorded video, in Kbps. The default value is `2000`.
 */
@property (nonatomic, assign) int bitrate;
@end

/**
 * @locale zh
 * @hidden
 * @type keytype
 * @brief 推流日志配置。
 */
/**
 * @locale en
 * @hidden
 * @type keytype
 * @brief The log settings.
 */
@interface VeLivePusherLogConfig : NSObject
@property (nonatomic, copy) NSString *deviceID;
/**
 * @locale zh
 * @brief 日志文件保存路径。缺省情况下，使用默认路径 `/Library/Volclog`。
 */
/**  en}
 * @brief The log file path. The default value is `/Library/Volclog`.
 */
@property (nonatomic, copy) NSString *logPath;

/**
 * @locale zh
 * @brief 日志文件整体最大尺寸，单位为 M，默认值为 100。
 */
/**
 * @locale en
 * @brief The maximum size of the log, in MB. The default value is `100`.
 */
@property (nonatomic, assign) NSUInteger maxLogSizeM;

/**
 * @locale zh
 * @brief 单个日志文件最大尺寸，单位为 M，默认值为 2。
 */
/**
 * @locale en
 * @brief The size of a single log file, in MB. The default value is `2`.
 */
@property (nonatomic, assign) NSUInteger singleLogSizeM;

/**
 * @locale zh
 * @brief 日志文件有效期，过期后下次创建日志文件时会删除之前的文件。单位为 s，默认值为 604,800，即 7 天。
 */
/**
 * @locale en
 * @brief The expiration time of the log file, in seconds. Once a log file expires, it will be deleted when a new log file is created. The default value is `604800`, or seven days.
 */
@property (nonatomic, assign) NSUInteger logExpireTimeS;

/**
 * @locale zh
 * @brief 日志是否打印到控制台输出，默认值为 YES。<br>
 *                   - `YES`：打印；
 *                   - `NO`：不打印。
 */
/**
 * @locale en
 * @brief Whether to output logs to the console.
 *    - `YES`: (Default) Output.
 *    - `NO`: Do not output.
 */
@property (nonatomic, assign) BOOL enableConsole;

/**
 * @locale zh
 * @brief 日志是否打印到文件，默认值为 YES。<br>
 *                   - `YES`：打印；
 *                   - `NO`：不打印。
 */
/**
 * @locale en
 * @brief Whether to enable saving logs to log files.
 *    - `YES`: (Default) Enable.
 *    - `NO`: Disable.
 */
@property (nonatomic, assign) BOOL enableLogFile;

/**
 * @locale zh
 * @brief 允许写入的日志等级，默认值为 `TTSDKLogLevelDebug`。详细请参见 [VeLivePusherLogLevel](#VeLivePusherLogLevel)。
 */
/**
 * @locale en
 * @brief The log output level. The default value is `TTSDKLogLevelDebug`. See [VeLivePusherLogLevel](#VeLivePusherLogLevel) for details.
 */
@property (nonatomic, assign) VeLivePusherLogLevel logLevel;
/**
 * @locale zh
 * @brief 日志上报路径。
 */
/**
 * @locale en
 * @brief The upload URL of the log file.
 */
@property (nonatomic, copy) NSString *queryUrl;
/**
 * @locale zh
 * @brief 是否开启线程轮询，默认值为 `1`。 <br>
 *      - `0`：关闭；
 *      - `1`：开启。
 */
/**
 * @locale en
 * @brief Whether to enable thread polling. The default value is `1`. <br>
 *      - `0`: Disable
 *      - `1`：Enable
 */
@property (nonatomic, assign) int enableThreadLoop;
/**
 * @locale zh
 * @brief 轮询间隔，单位为 ms，默认值为 120,000，即 2 分钟。
 */
/**
 * @locale en
 * @brief The polling interval. The default value is `2 * 60 * 1000`.
 */
@property (nonatomic, assign) long intervalMs;

/**
 * @locale zh
 * @brief http请求超时时间，单位ms。设置小于等于0时，会使用默认值
 */
@property (nonatomic, assign) int httpTimeout;

/**
 * @locale zh
 * @brief http 上传文件请求超时时间，单位ms。设置小于等于0时，会使用默认值
 */
@property (nonatomic, assign) int uploadFileHttpTimeout;

@property (nonatomic, assign) BOOL enableLogOptimize;
@end


/**
 * @locale zh
 * @type keytype
 * @brief 推流周期性统计信息。
 */
/**
 * @locale en
 * @type keytype
 * @brief Push-stream statistics.
 */
@interface VeLivePusherStatistics : NSObject
/**
 * @locale zh
 * @brief 视频采集宽度，单位为 px。
 */
/**
 * @locale en
 * @brief The width of the captured video, in pixels.
 */
@property (nonatomic, assign) int captureWidth;

/**
 * @locale zh
 * @brief 视频采集高度，单位为 px。
 */
/**
 * @locale en
 * @brief The height of the captured video, in pixels.
 */
@property (nonatomic, assign) int captureHeight;

/**
 * @locale zh
 * @brief 视频采集帧率，单位为 fps。
 */
/**
 * @locale en
 * @brief The captured frame rate, in fps.
 */
@property (nonatomic, assign) int captureFps;

/**
 * @locale zh
 * @brief 视频编码宽度，单位为 px。
 */
/**
 * @locale en
 * @brief The width of the encoded video, in pixels.
 */
@property (nonatomic, assign) int encodeWidth;

/**
 * @locale zh
 * @brief 视频编码高度，单位为 px。
 */
/**
 * @locale en
 * @brief The height of the encoded video, in pixels.
 */
@property (nonatomic, assign) int encodeHeight;

/**
 * @locale zh
 * @brief 视频编码帧率，单位为 fps。
 */
/**
 * @locale en
 * @brief The encoded frame rate, in fps.
 */
@property (nonatomic, assign) int encodeFps;

/**
 * @locale zh
 * @brief 视频编码码率，单位为 kbps。
 */
/**
 * @locale en
 * @brief The encoded video bitrate, in Kbps.
 */
@property (nonatomic, assign) int encodeVideoBitrate;

/**
 * @locale zh
 * @brief 音频编码码率，单位为 kbps。
 */
/**
 * @locale en
 * @brief The encoded audio bitrate, in Kbps.
 */
@property (nonatomic, assign) int encodeAudioBitrate;

/**
 * @locale zh
 * @brief 视频发送帧率，可用展示实时帧率，单位为 fps。
 */
/**
 * @locale en
 * @brief The transmission frame rate, in fps. You can use this parameter to showcase the real-time frame rate on the user interface.
 */
@property (nonatomic, assign) int transportFps;

/**
 * @locale zh
 * @brief 视频发送码率，可用于展示实时码率，单位为 kbps。
 */
/**
 * @locale en
 * @brief The transmission bitrate, in Kbps. You can use this parameter to showcase the real-time bitrate on the user interface.
 */
@property (nonatomic, assign) int transportVideoBitrate;

/**
 * @locale zh
 * @brief 视频推流帧率，即您通过 [setVideoEncoderConfiguration:](155318#VeLivePusher-setvideoencoderconfiguration) 方法设置的帧率，单位为 fps。
 */
/**
 * @locale en
 * @brief The encoded frame rate you specify in the [setVideoEncoderConfiguration:](docs-broadcast-sdk-for-ios-api#VeLivePusher-setvideoencoderconfiguration) method, in fps.
 */
@property (nonatomic, assign) int fps;

/**
 * @locale zh
 * @brief 视频推流码率，即您通过 [setVideoEncoderConfiguration](155318#VeLivePusher-setvideoencoderconfiguration) 方法设置的码率，单位为 kbps。
 */
/**
 * @locale en
 * @brief The encoded bitrate you specify in the [setVideoEncoderConfiguration](docs-broadcast-sdk-for-ios-api#VeLivePusher-setvideoencoderconfiguration) method, in Kbps.
 */
@property (nonatomic, assign) int videoBitrate;

/**
 * @locale zh
 * @brief 视频推流最小码率，即您通过 [setVideoEncoderConfiguration:](155318#VeLivePusher-setvideoencoderconfiguration) 方法设置的最小码率，单位为 kbps。
 */
/**
 * @locale en
 * @brief The minimum encoded bitrate you specify in the [setVideoEncoderConfiguration:](docs-broadcast-sdk-for-ios-api#VeLivePusher-setvideoencoderconfiguration) method, in Kbps.
 */
@property (nonatomic, assign) int minVideoBitrate;

/**
 * @locale zh
 * @brief 视频推流最大码率，即您通过 [setVideoEncoderConfiguration:](155318#VeLivePusher-setvideoencoderconfiguration) 方法设置的最大码率，单位为 kbps。
 */
/**
 * @locale en
 * @brief The maximum encoded bitrate you specify in the [setVideoEncoderConfiguration:](docs-broadcast-sdk-for-ios-api#VeLivePusher-setvideoencoderconfiguration) method, in Kbps.
 */
@property (nonatomic, assign) int maxVideoBitrate;

/**
 * @locale zh
 * @brief 推流地址。
 */
/**
 * @locale en
 * @brief The push stream address.
 */
@property (nonatomic, copy, nullable) NSString *url;

/**
 * @locale zh
 * @brief 视频编码格式。
 */
/**
 * @locale en
 * @brief The video codec.
 */
@property (nonatomic, copy, nullable) NSString *codec;
@end

/**
 * @locale zh
 * @type keytype
 * @brief 视频特效许可证配置。
 */
/**
 * @locale en
 * @type keytype
 * @brief The special effects configurations.
 */
@interface VeLiveVideoEffectLicenseConfiguration : NSObject

/**
 * @locale zh
 * @brief 获取视频特效许可证类型。许可证类型请参见 [VeLiveVideoEffectLicenseType](#VeLiveVideoEffectLicenseType)。
 */
/**
 * @locale en
 * @brief The special effects license type. See [VeLiveVideoEffectLicenseType](#VeLiveVideoEffectLicenseType) for details.
 */
@property (nonatomic, assign, readonly) VeLiveVideoEffectLicenseType type;

/**
 * @locale zh
 * @brief 获取视频特效许可证的本地路径。当 [VeLiveVideoEffectLicenseType](#VeLiveVideoEffectLicenseType) 为 `VeLiveVideoEffectLicenseTypeOffLine` 时，该属性返回许可证文件的本地路径。
 */
/**
 * @locale en
 * @brief The local path to the video effects license, when [VeLiveVideoEffectLicenseType](#VeLiveVideoEffectLicenseType) is `VeLiveVideoEffectLicenseTypeOffLine`.
 */
@property (nonatomic, copy, readonly, nullable) NSString *path;

/**
 * @locale zh
 * @brief 获取视频特效许可证的在线认证 key。当 [VeLiveVideoEffectLicenseType](#VeLiveVideoEffectLicenseType) 为 `VeLiveVideoEffectLicenseTypeOnLine` 时，该属性返回在线认证的 key。
 */
/**
 * @locale en
 * @brief The online authentication key for the video effects license, when [VeLiveVideoEffectLicenseType](#VeLiveVideoEffectLicenseType) is `VeLiveVideoEffectLicenseTypeOnLine`.
 */
@property (nonatomic, copy, readonly, nullable) NSString *key;

/**
 * @locale zh
 * @brief 获取视频特效许可证的在线认证 secret。当 [VeLiveVideoEffectLicenseType](#VeLiveVideoEffectLicenseType) 为 `VeLiveVideoEffectLicenseTypeOnLine` 时，该属性返回在线认证的 secret。
 */
/**
 * @locale en
 * @brief The online authentication secret for the video effects license, when [VeLiveVideoEffectLicenseType](#VeLiveVideoEffectLicenseType) is `VeLiveVideoEffectLicenseTypeOnLine`.
 */
@property (nonatomic, copy, readonly, nullable) NSString *secret;

/**
 * @locale zh
 * @brief 获取视频特效许可证的在线认证地址。当 [VeLiveVideoEffectLicenseType](#VeLiveVideoEffectLicenseType) 为 `VeLiveVideoEffectLicenseTypeOnLine` 时，该属性返回在线认证地址。
 */
/**
 * @locale en
 * @brief The online authentication address for the video effects license, when [VeLiveVideoEffectLicenseType](#VeLiveVideoEffectLicenseType) is `VeLiveVideoEffectLicenseTypeOnLine`.
 */
@property (nonatomic, copy, readonly, nullable) NSString *url;

/**
 * @locale zh
 * @type api
 * @brief 初始化配置为本地验证模式。
 * @param path 视频特效许可证的本地缓存路径。可通过 [path](#VeLiveVideoEffectLicenseConfiguration-path) 获取
 * @return 返回 [VeLiveVideoEffectLicenseConfiguration](#VeLiveVideoEffectLicenseConfiguration) 类的实例，该实例使用指定的本地路径进行许可证验证。
 */
/**
 * @locale en
 * @type api
 * @brief Initializes the license configurations in local authentication mode.
 * @param path The local cache path for the video effects license. You can get the path through the [path](#VeLiveVideoEffectLicenseConfiguration-path) property.
 * @return A [VeLiveVideoEffectLicenseConfiguration](#VeLiveVideoEffectLicenseConfiguration) object that uses the specified local path for license authentication.
 */
- (instancetype)initWithPath:(NSString *)path NS_DESIGNATED_INITIALIZER;
/**
 * @locale zh
 * @type api
 * @brief 初始化配置为在线验证模式。
 * @param key 视频特效许可证的在线认证 `key`，可通过 [key](#VeLiveVideoEffectLicenseConfiguration-key) 获取。
 * @param secret 视频特效许可证的在线认证 `secret`，可通过 [secret](#VeLiveVideoEffectLicenseConfiguration-secret) 获取。
 * @param url 视频特效许可证的在线认证地址，如果传入 `nil`，会使用默认 url，可通过 [url](#VeLiveVideoEffectLicenseConfiguration-url) 获取在线认证地址。
 * @return 返回 [VeLiveVideoEffectLicenseConfiguration](#VeLiveVideoEffectLicenseConfiguration) 类的实例，该实例使用指定的 `key`、`secret` 和 `url` 进行在线许可证验证。
 */
/**
 * @locale en
 * @type api
 * @brief Initializes the license configurations in online authentication mode.
 * @param key The online authentication `key` for the video effects license. You can get it through the [key](#VeLiveVideoEffectLicenseConfiguration-key) property.
 * @param secret The online authentication `secret` for the video effects license. You can get it through the [secret](#VeLiveVideoEffectLicenseConfiguration-secret) property.
 * @param url The online authentication address for the video effects license. You can get it through the [url](#VeLiveVideoEffectLicenseConfiguration-url) property. If you set it to `nil`, the SDK will use the default URL.
 * @return A [VeLiveVideoEffectLicenseConfiguration](#VeLiveVideoEffectLicenseConfiguration) object that uses the specified `key`, `secret` and `url` for online license authentication.
 */
- (instancetype)initWithKey:(NSString *)key secret:(NSString *)secret url:(nullable NSString *)url NS_DESIGNATED_INITIALIZER;
@end

/**
 * @locale zh
 * @type keytype
 * @brief 视频帧的数据信息。
 */
/**
 * @locale en
 * @type keytype
 * @brief The information of a video frame.
 */
@interface VeLiveVideoFrame : NSObject <NSCopying>

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief 视频数据包装格式。默认值为 `VeLiveVideoBufferTypeUnknown`，详情请参见 [VeLiveVideoBufferType](#VeLiveVideoBufferType)。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief The video buffer type. The default value is `VeLiveVideoBufferTypeUnknown`. See [VeLiveVideoBufferType](#VeLiveVideoBufferType) for details.
 */
@property (nonatomic, assign) VeLiveVideoBufferType bufferType;

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief 视频帧像素格式。`bufferType` 为 `VeLiveVideoBufferTypeNSData` 时，需要指定数据格式。详情请参见 [VeLivePixelFormat](#VeLivePixelFormat)。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief The pixel format. When `bufferType` is `VeLiveVideoBufferTypeNSData`, you must specify `pixelFormat`. See [VeLivePixelFormat](#VeLivePixelFormat) for details.
 */
@property (nonatomic, assign) VeLivePixelFormat pixelFormat;

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief 视频帧顺时针旋转角度。详情请参见 [VeLiveVideoRotation](#VeLiveVideoRotation)。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief The rotation angle in a clockwise direction. See [VeLiveVideoRotation](#VeLiveVideoRotation) for details.
 */
@property (nonatomic, assign) VeLiveVideoRotation rotation;

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief 视频宽度，单位为 px。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief The width of the video, in pixels.
 */
@property (nonatomic, assign) int width;

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief 视频高度，单位为 px。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief The height of the video, in pixels.
 */
@property (nonatomic, assign) int height;

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief 视频帧时间戳，单位为 μs。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief The timestamp of the video frame, in μs.
 */
@property (nonatomic, assign) CMTime pts;

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief `bufferType` 为 `VeLiveVideoBufferTypeTexture` 时的视频数据。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief The video data, when `bufferType` is `VeLiveVideoBufferTypeTexture`.
 */
@property (nonatomic, assign) GLuint textureId;

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief `bufferType` 为 `VeLiveVideoBufferTypePixelBuffer` 时的视频数据。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief The video data, when `bufferType` is `VeLiveVideoBufferTypePixelBuffer`.
 */
@property (nonatomic, assign, nullable) CVPixelBufferRef pixelBuffer;

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief `bufferType` 为 `VeLiveVideoBufferTypeSampleBuffer` 时的视频数据。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief The video data, when `bufferType` is `VeLiveVideoBufferTypeSampleBuffer`.
 */
@property (nonatomic, assign, nullable) CMSampleBufferRef sampleBuffer;

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief `bufferType` 为 `VeLiveVideoBufferTypeNSData` 时的视频数据。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief The video data, when `bufferType` is `VeLiveVideoBufferTypeNSData`.
 */
@property (nonatomic, strong, nullable) NSData *data;

/**
 * @locale zh
 * @list VeLiveVideoFrame
 * @brief 释放回调函数，用于在 SDK 内部处理完 VideoFrame 后通知外部释放相关资源。此回调主要用于 SDK 外部为 VideoFrame 申请内存，以便 SDK 内部使用。但无法预知内部何时使用完毕。
 */
/**
 * @locale en
 * @list VeLiveVideoFrame
 * @brief Triggered when the SDK has completed processing the video frame and no longer needs the memory. You can release the memory for the video frame after receiving this callback.
 */
@property (nonatomic, copy) void (^releaseCallback)(void);

@end
/**
 * @locale zh
 * @type keytype
 * @brief 视频编码帧，此类用于描述一个编码后的视频帧，包含时间戳、帧类型和编码数据。
 */
/**
 * @locale en
 * @type keytype
 * @brief The encoded video frame, including the timestamp, frame type, and the encoded data.
 */
@interface VeLiveVideoEncodeFrame : NSObject

/**
 * @locale zh
 * @list VeLiveVideoEncodeFrame
 * @brief 编码帧展示时间戳，单位为 μs。
 */
/**
 * @locale en
 * @list VeLiveVideoEncodeFrame
 * @brief The display timestamp, in μs. The display timestamp indicates when the frame should be rendered.
 */
@property (nonatomic, assign) CMTime pts;

/**
 * @locale zh
 * @list VeLiveVideoEncodeFrame
 * @brief 编码帧 dts 时间，即解码时间戳，单位为 μs。
 */
/**
 * @locale en
 * @list VeLiveVideoEncodeFrame
 * @brief The dts time, or the decoding timestamp, in μs. The decoding timestamp indicates when the frame should be decoded.
 */
@property (nonatomic, assign) CMTime dts;

/**
 * @locale zh
 * @list VeLiveVideoEncodeFrame
 * @brief 编码帧的类型，详细请参见 [VeLiveVideoEncodeFrameType:](#VeLiveVideoEncodeFrameType)。
 */
/**
 * @locale en
 * @list VeLiveVideoEncodeFrame
 * @brief The type of the encoded frame. See [VeLiveVideoEncodeFrameType:](#VeLiveVideoEncodeFrameType) for details.
 */
@property (nonatomic, assign) VeLiveVideoEncodeFrameType videoEcodeFrameType;

/**
 * @locale zh
 * @list VeLiveVideoEncodeFrame
 * @brief 编码帧的数据，使用 NSData 表示。
 */
/**
 * @locale en
 * @list VeLiveVideoEncodeFrame
 * @brief The encoded data of the video frame. The encoded data is represented by an object of type NSData.
 */
@property (nonatomic, strong, nullable) NSData *data;

@end

/**
 * @locale zh
 * @type keytype
 * @brief 音频帧的数据信息。
 */
/**
 * @locale en
 * @type keytype
 * @brief The information of an audio frame.
 */
@interface VeLiveAudioFrame : NSObject

/**
 * @locale zh
 * @list VeLiveAudioFrame
 * @brief 音频数据类型，默认值为 `VeLiveAudioBufferTypeUnknown`，详情请参见 [VeLiveAudioBufferType](#VeLiveAudioBufferType)。
 */
/**
 * @locale en
 * @list VeLiveAudioFrame
 * @brief The audio data type. The default value is `VeLiveAudioBufferTypeUnknown`. See [VeLiveAudioBufferType](#VeLiveAudioBufferType) for details.
 */
@property (nonatomic, assign) VeLiveAudioBufferType bufferType;

/**
 * @locale zh
 * @list VeLiveAudioFrame
 * @brief 音频采样率。详情请参见 [VeLiveAudioSampleRate](#VeLiveAudioSampleRate)。
 */
/**
 * @locale en
 * @list VeLiveAudioFrame
 * @brief The audio sample rate. See [VeLiveAudioSampleRate](#VeLiveAudioSampleRate) for details.
 */
@property (nonatomic, assign) VeLiveAudioSampleRate sampleRate;

/**
 * @locale zh
 * @list VeLiveAudioFrame
 * @brief 音频声道数。详情请参见 [VeLiveAudioChannel](#VeLiveAudioChannel)。
 */
/**
 * @locale en
 * @list VeLiveAudioFrame
 * @brief The number of audio channels. See [VeLiveAudioChannel](#VeLiveAudioChannel) for details.
 */
@property (nonatomic, assign) VeLiveAudioChannel channels;

/**
 * @locale zh
 * @list VeLiveAudioFrame
 * @brief 当 bufferType 取值为 `VeLiveAudioBufferNSData` 时的音频帧时间戳，单位为 μs。
 */
/**
 * @locale en
 * @list VeLiveAudioFrame
 * @brief The audio frame timestamp, in μs, when `bufferType` is `VeLiveAudioBufferNSData`.
 */
@property (nonatomic, assign) CMTime pts;

/**
 * @locale zh
 * @list VeLiveAudioFrame
 * @brief 当 bufferType 取值为 `VeLiveAudioBufferTypeSampleBuffer` 时的音频数据。
 */
/**
 * @locale en
 * @list VeLiveAudioFrame
 * @brief The audio data, when `bufferType` is `VeLiveAudioBufferTypeSampleBuffer`.
 */
@property (nonatomic, assign, nullable) CMSampleBufferRef sampleBuffer;

/**
 * @locale zh
 * @list VeLiveAudioFrame
 * @hidden
 * @brief 当使用录屏采集，并且 bufferType 取值为 `VeLiveAudioBufferTypeSampleBuffer` 时需要设置，其他情况下使用默认值即可。
 */
/**
 * @locale en
 * @list VeLiveAudioFrame
 * @hidden
 * @brief Set this property only when you are using screen recording and when `bufferType` is set to `VeLiveAudioBufferTypeSampleBuffer`. Use the default value in all other cases.
 */
@property (nonatomic, assign) RPSampleBufferType sampleBufferType API_AVAILABLE(ios(10.0), tvos(10.0), macos(11.0));

/**
 * @locale zh
 * @list VeLiveAudioFrame
 * @brief 当 bufferType 取值为 `VeLiveAudioBufferTypeNSData` 时的音频数据。音频帧数据为 float32 格式小端字节序存储。
 */
/**
 * @locale en
 * @list VeLiveAudioFrame
 * @brief The audio data, when `bufferType` is `VeLiveAudioBufferTypeNSData`. The audio data is of type float32 and is stored in little-endian byte order.
 */
@property (nonatomic, strong, nullable) NSData *data;

@end

NS_ASSUME_NONNULL_END
