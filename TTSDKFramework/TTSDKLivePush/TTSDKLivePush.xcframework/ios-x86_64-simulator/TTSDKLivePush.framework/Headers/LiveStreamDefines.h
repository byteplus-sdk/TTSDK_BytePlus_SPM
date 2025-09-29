//
//  LiveStreamDefines.h
//  LiveStreamFramework
//
//  Created by 王可成 on 2018/8/24.
//  Copyright © 2018 wangkecheng. All rights reserved.
//
#import "CommonMacros.h"
#pragma - mark LiveStreamInfoKeys
/********************************************************************************/
/*                              LiveStreamInfoKeys                              */
/********************************************************************************/
/*------------------ Common Info ------------------*/
/// SDK版本 (NSString)
static NSString *const LiveStreamInfo_SDKVersion = @"sdk_version";
/// 推流类型 (NSString)
static NSString *const LiveStreamInfo_StreamType = @"push_type";
/// 推流时间 (NSNumber)
static NSString *const LiveStreamInfo_StreamDuration = @"duration";
/// 推流地址 (NSString)
static NSString *const LiveStreamInfo_PublishURL = @"url";
/// cdn ip address (NSString)
static NSString *const LiveStreamInfo_RemoteIpAddress = @"cdn_ip";
/// local ip address (NSString)
static NSString *const LiveStreamInfo_LocalIpAddress = @"local_ip";
/// dns ip address list (NSArray)
static NSString *const LiveStreamInfo_DnsIpAddressList = @"dns_ip_list";
/// 项目标识符 (务必配置唯一标识，用于日志区分) (NSString)
static NSString *const LiveStreamInfo_ProjectKey = @"project_key";

/*------------------ Codec ------------------*/
/// 视频编码类型 (NSString)
static NSString *const LiveStreamInfo_VideoCodec = @"video_codec";
/// 音频编码类型 (NSString)
static NSString *const LiveStreamInfo_AudioCodec = @"audio_codec";

/*------------------ Bitrate ------------------*/
/// 视频编码理论码率 (NSNumber)
static NSString *const LiveStreamInfo_VideoBitrate = @"meta_video_bitrate";
/// 视频码率自适应的最低码率 (NSNumber)
static NSString *const LiveStreamInfo_MinVideoBitrate = @"meta_min_video_bitrate";
/// 视频码率自适应的最高码率 (NSNumber)
static NSString *const LiveStreamInfo_MaxVideoBitrate = @"meta_max_video_bitrate";
/// 视频编码当前码率 (码率自适应调整后的值，初始值与默认码率一致) (NSNumber)
static NSString *const LiveStreamInfo_CurrentVideoBitrate = @"current_video_bitrate";
/// 视频实时编码码率 (最近单位时间的编码平均比特率) (NSNumber)
static NSString *const LiveStreamInfo_RealEncodeBitrate = @"encode_bitrate";

/// 音频编码理论码率 (NSNumber)
static NSString *const LiveStreamInfo_AudioBitrate = @"meta_audio_bitrate";
/// 实际发送码率 (NSNumber)
static NSString *const LiveStreamInfo_RealTransportBitrate = @"real_bitrate";

/*------------------ FPS ------------------*/
/// 设置的编码理论帧率 (NSNumber)
static NSString *const LiveStreamInfo_VideoFPS = @"meta_video_framerate";
/// 采集帧率 (NSNumber)
static NSString *const LiveStreamInfo_InCapFPS = @"in_cap_fps";
/// 特效输出帧率（NSNumber）
static NSString *const LiveStreamInfo_OutCapFPS = @"out_cap_fps";
/// 预览帧率 (NSNumber)
static NSString *const LiveStreamInfo_PreviewFPS = @"preview_fps";
/// 编码编码实时帧率 (NSNumber)
static NSString *const LiveStreamInfo_EncodeFPS = @"encode_fps";
/// 实际帧率 (NSNumber)
static NSString *const LiveStreamInfo_RealFPS = @"real_video_framerate";
///网络推流质量(NSNumber)
static NSString *const LiveStreamInfo_NetworkQuality = @"network_quality";
///切换网络状态开关(NSNumber)
static NSString *const LiveStreamInfo_NetInfoSwitch = @"net_info_switch";
/*------------------ Others Options ------------------*/
/// 视频输出分辨率 (NSValue<CGSize>)
static NSString *const LiveStreamInfo_VideoSize = @"video_size";
/// 音频声道数 (NSNumber)
static NSString *const LiveStreamInfo_AudioChannelCount = @"audio_channel";
/// 音频采样 (NSNumber)
static NSString *const LiveStreamInfo_AudioSampleRate = @"audio_sample_rate";

/*------------------ PSNR ------------------*/
static NSString *const LiveStreamInfo_PSNRStatisticsFrames = @"psnr_statistic_frames";
static NSString *const LiveStreamInfo_PSNRStatisticsPeriodSeconds = @"psnr_statistic_period_seconds";
static NSString *const LiveStreamInfo_PSNREnable = @"estream_psnr_enable";

#define LS_EXPORT extern __attribute__((visibility("default")))

#if defined(__cplusplus)
#define LS_EXTERN "C" LS_EXPORT
#else
#define LS_EXTERN LS_EXPORT
#endif

#pragma -
// MARK: LiveStreamSessionState
typedef NS_ENUM(NSInteger, LiveStreamSessionState)
{
    LiveStreamSessionStateNone,
    LiveStreamSessionStateStarting,
    LiveStreamSessionStateStarted,
    LiveStreamSessionStateReconnecting,
    LiveStreamSessionStateEnded,
    LiveStreamSessionStateError,
    LiveStreamSessionStateUrlerr,
    LiveStreamSessionStateStop,
    LiveStreamSessionStatePublishSuccess, //目前内部不消费，抛给业务消费
};

// MARK: LiveStreamMainErrorCode
typedef NS_ENUM(NSInteger, LiveStreamErrorType)
{
    LiveStreamErrorType_EXCEPTION            = 1,
    LiveStreamErrorType_VIDEO_ERROR          = 2,
    LiveStreamErrorType_AUDIO_ERROR          = 3,
    LiveStreamErrorType_RTMP_ERROR           = 4,
    LiveStreamErrorType_VIDEO_ENCODE_ERROR   = 5,
    LiveStreamErrorType_AUDIO_ENCODE_ERROR   = 6,
    
};

// MARK: LiveStreamErrorCode note: - (LiveStreamErrorType * 100) then decrease
typedef NS_ENUM(NSInteger, LiveStreamErrorCode)
{
    //Video
    LiveStreamErrorCode_VIDEO_CREATE_FAIL          = -200,
    
    //Audio
    LiveStreamErrorCode_AUDIO_CREATE_FAIL          = -300,
    
    //Video Encode
    LiveStreamErrorCode_VIDEO_ENCODE_CREATE_FAIL   = -500,
    
    //Audio Encode
    LiveStreamErrorCode_AUDIO_ENCODE_CREATE_FAIL   = -600,
    
    //rtmp
    LiveStreamErrorCode_UNKNOWN                    = -10000,
    LiveStreamErrorCode_RTMP_ConfiguraitonError    = -10001,
    LiveStreamErrorCode_RTMP_CONNECT_FAILED        = -10002,
    LiveStreamErrorCode_INTERLEAVE_ERROR           = -10003,
    LiveStreamErrorCode_RTMP_SEND_PACKET_FAIL      = -10004,
    LiveStreamErrorCode_AVSYNC_ERROR               = -10008,
    LiveStreamErrorCode_RTMP_SEND_AUDIO_DROP       = -10010,
    // Error Codes For LiveStreamExtension
    LiveStreamErrorCode_REQUEST_STREAM_INFO_ERROR  = -10210,  // request stream info fail (only use in LiveSessionExtension, unsed)
    LiveStreamErrorCode_NEED_UPDATE_STREAM_INFO    = -10211,  // neet to update stream info (only use in LiveSessionExtension)
    
    //for protocol downgrade
    LiveStreamErrorCode_QUIC_BASE                             = -30000,
    LiveStreamErrorCode_QUIC_0RTT_CONNECT_TIMEOUT             = -31002,
    LiveStreamErrorCode_QUIC_0RTT_HANDSHAKE_NOT_CONFIRMED     = -31007,
};

typedef NS_ENUM(NSInteger, LiveStreamCaptureEventType)
{
    LiveStreamCaptureEventType_VideoBrightenEvent  = 100
};

/*  rotate mode */
typedef NS_ENUM(NSUInteger, LiveStreamRotateMode) {
    LSRotateModeNoRotation,
    LSRotateModeRotateLeft,
    LSRotateModeRotateRight,
    LSRotateModeFlipVertical,
    LSRotateModeFlipHorizonal,
    LSRotateModeRotateRightFlipVertical,
    LSRotateModeRotateRightFlipHorizontal,
    LSRotateModeRotate180
};

/* ---------------------- LogLevel ---------------------- */
typedef NS_ENUM(NSUInteger, LiveStreamLogLevel) {
    LiveStreamLogLevelVerbose = 2,
    LiveStreamLogLevelDebug = 3,
    LiveStreamLogLevelInfo = 4,
    LiveStreamLogLevelWarning = 5,
    LiveStreamLogLevelError = 6,
};
/*  livecore network quality */
typedef NS_ENUM(NSUInteger, LiveCoreTransNetworkQuality) {
    LiveCoreTransNetworkQualityUnknown = 0,
    LiveCoreTransNetworkQualityBad,
    LiveCoreTransNetworkQualityPoor,
    LiveCoreTransNetworkQualityModerate,
    LiveCoreTransNetworkQualityGood,
};

/*  livecore protocol downgrade type */
typedef NS_ENUM(NSUInteger, LiveCoreProtoDownGradeType) {
    LiveCoreNoProtoDownGrade = 0, //没有发生降级
    LiveCoreNoProtoDownGradeInConnect, //连接错发生降级
    LiveCoreNoProtoDownGradeInSend,    //发送错发生降级
};

typedef NS_ENUM(NSUInteger, LSRenderMode) {
    LSRenderModeScaleToFill     = 0,
    LSRenderModeScaleAspectFit  = 1,
    LSRenderModeScaleAspectFill = 2
};

typedef NS_ENUM(NSUInteger, LSAdmType) {
    LSAdmTypeNormal,
    LSAdmTypeByteAudio,
};

/// MARK: - LSStreamingParameterKey
static NSString *const LSStreamingParameterKeyFrameRate = @"ls_streaming_key_fps";    // fps

/// MARK: - LiveStreamNotificationName

/*------------------ Notification ------------------*/
static NSString *const LiveStreamNotification_StartAudioCaptureFinished = @"LSNotification_StartAudioCaptureFinished";
static NSString *const LiveStreamNotification_StopAudioCaptureFinished = @"LSNotification_StopAudioCaptureFinished";
static NSString *const LiveStreamNotification_AudioInputBeInterrupted = @"LSNotification_AudioInputBeInterrupted";
static NSString *const LiveStreamNotification_AudioOutputBeInterrupted = @"LSNotification_AudioOutputBeInterrupted";
static NSString *const LiveStreamNotification_InputAURestarted = @"LSNotification_InputAURestarted";
static NSString *const LiveStreamNotification_OutputAURestarted = @"LSNotification_OutputAURestarted";

/// MARK: - LiveStreamNoiseSuppressionType
typedef NS_ENUM(NSUInteger, LSLiveAudioAlgorithmType) {
    LSLiveAudioAlgorithmType_Denoise_dsp = 1,  // 旧传统dsp降噪算法，参数param范围 0.0f ～ -100.0f (dB)，参数绝对值越小，降噪力度越大。默认参数 -15dB
    LSLiveAudioAlgorithmType_Denoise_v2 = 2,   // nn降噪算法Denoise v2，参数param范围 0.0f ~ 1.0f，参数越大，降噪力度越大。默认参数0.9f。需要额外传模型文件
    LSLiveAudioAlgorithmType_Denoise_v3 = 3    // sami v3降噪算法
};

/// MARK: - LiveStreamAudioCaptureEvent

/// 音频采集事件，使用位操作来判断
typedef NS_OPTIONS(NSInteger, LSLiveAudioCaptureEventType) {
    LSLiveAudioCaptureEventType_allAUNormal = 0,     // 输入输出AU均正常
    LSLiveAudioCaptureEventType_inputAUBeInterrupted = 1 << 0,    // 输入AU被中断
    LSLiveAudioCaptureEventType_outputAUBeInterrupted = 1 << 1,   // 输出AU被中断
    LSLiveAudioCaptureEventType_inputAURestartSucceeded = 1 << 2, // 重启输入AU成功 （CheckAudioIOPipeline）
    LSLiveAudioCaptureEventType_outputAURestartSucceeded = 1 << 3 // 重启输出AU成功
};

/// MARK: - LiveStreamAudioCatchFormat

/// dump音频格式
typedef NS_ENUM(NSUInteger, LiveStreamAudioCatchFormatType){
    LiveStreamAudioCatchFormatType_kFormatWAV = 1
};

#pragma mark - enable
static NSString *kPSNREnable = @"estream_psnr_enable";
static NSString *kSITIEnable = @"estream_siti_enable";
static NSString *kDelayStasEnable = @"estream_transport_delay_enable";

#pragma mark - timestamp
typedef NS_ENUM(NSInteger, LiveStreamTimeStampkey){
    LiveStreamTransportTimeStamp_RealAudioDts = 1,
    LiveStreamTransportTimeStamp_RealVideoDts = 2
};

