//
//  LiveStreamConfiguration.h
//  TTLiveSDK
//
//  Created by zhaokai on 17/1/16.
//  Copyright © 2017 zhaokai. All rights reserved.
//
#import "CommonMacros.h"
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

/**
 *  推流采用的声音源
 */
typedef NS_ENUM(NSUInteger, LiveStreamAudioSource) {
    LiveStreamAudioSourceMic = 0, // mic音源
    LiveStreamAudioSourceMix = 1, // 混音处理的声音源，推荐使用
};

typedef NS_ENUM(NSInteger, LiveStreamMode)
{
    LiveStreamModeAudioAndVideo  = 0, // 音频 + 视频
    LiveStreamModeAudioOnly          = 1, // 纯音频推流
    LiveStreamModeVideoOnly          = 2, // 纯视频推流(静音)
    LiveStreamModeAudioANDDarkFrame = 3, //音频 + dark frame （用于音频直播）
};

typedef NS_ENUM(NSUInteger, LiveStreamVideoCodec) {
    LiveStreamVideoCodec_VT_264         = 0, // 硬编 h264
    LiveStreamVideoCodec_VT_ByteVC1     = 1, // 硬编 h26five
    LiveStreamVideoCodec_ByteVC0        = 2, // 软编 ByteVC0 - 暂时没接入，预留字段
    LiveStreamVideoCodec_ByteVC1        = 3, // 软编 ByteVC1 - 软编目前只支持 vc1
};

typedef NS_ENUM(NSInteger, LiveStreamAudioCodec) {
	LiveStreamAudioCodec_AT_AAC_LC	    = 0,
    LiveStreamAudioCodec_AT_AAC_HE      = 1,
	LiveStreamAudioCodec_FAAC_LC        = 2,
	LiveStreamAudioCodec_FAAC_HE        = 3,
	LiveStreamAudioCodec_FAAC_HE_V2     = 4,
};

typedef NS_ENUM(NSInteger, LiveProfileLevelType)
{
    // H264 & ByteVC0
    LiveEnCodecBaseline30       = 130,
    LiveEnCodecBaseline31       = 131,
    LiveEnCodecBaseline32       = 132,
    LiveEnCodecBaseAutoLevel    = 159,
    LiveEnCodecMainProfile30    = 230,
    LiveEnCodecMainProfile31    = 231,
    LiveEnCodecMainProfile32    = 232,
    LiveEnCodecMainAutoLevel    = 259,
    LiveEnCodecHighProfile30    = 330,
    LiveEnCodecHighProfile31    = 331,
    LiveEnCodecHighProfile32    = 332,
    LiveEnCodecHighAutoLevel    = 359,
    
    // ByteVC1
    LiveEnCodecByteVC1MainAutoLevel    = 901,
    LiveEnCodecByteVC1Main10AutoLevel  = 902,
};

/* Bitrate Adaptation Strategy */
typedef NS_ENUM(NSInteger, LiveStreamBitrateAdaptationStrategy) {
    LiveStreamBitrateAdaptationStrategy_NORMAL = 0,
    LiveStreamBitrateAdaptationStrategy_SENSITIVE,
    LiveStreamBitrateAdaptationStrategy_MORE_SENSITIVE,
    LiveStreamBitrateAdaptationStrategy_BASE_BWE,
};

typedef NS_OPTIONS(NSInteger, LiveStreamLogFlag) {
    LiveStreamLogFlagNone                = 0,
    LiveStreamLogFlagPrint               = 1 << 0, /// Print LiveStreaming log
    LiveStreamLogFlagAlog                = 1 << 1, /// Write LiveStreaming log to alog
    
    LiveStreamLogFlagAll                 = (LiveStreamLogFlagPrint |
                                            LiveStreamLogFlagAlog),
};

@interface SITIConfig : NSObject

@property (nonatomic, assign) int sitiStrategyVer;      // 策略版本

@property (nonatomic, assign) BOOL usingGPU;            //  是否使用GPU加速
@property (nonatomic, assign) BOOL usingARM;            //  是否使用arm 优化
@property (nonatomic, assign) int threadCount;          // 多线程设置
@property (nonatomic, assign) int periodMS;             //  如“时域采样”设计部分
@property (nonatomic, assign) int extractDuration;      //  如“时域采样”设计部分
@property (nonatomic, assign) int framesCountsCalcSiti; //  如“时域采样”设计部分
@property (nonatomic, assign) int qulityMode;           // 质量模式
@property (nonatomic, assign) BOOL interactDisableSiti; // 连麦期间是否关闭SITI
@property (nonatomic, assign) BOOL dropEncodeFps;       // SITI丢帧放到编码前而不是特效前

// 2022/03 add
@property (nonatomic, assign) int strategyAdjustMode;    // 调整模式
@property (nonatomic, copy)   NSString * categoryParams; // 内部模型参数
@property (nonatomic, copy)   NSString * bitrateRatios;
@property (nonatomic, copy)   NSString * fpsRatios;

@end

///业务层app的一些信息，目前仅噪声估计算法的模型下发需要
@interface LiveStreamAppInfo : NSObject
@property (nonatomic, copy) NSString* appID;
@property (nonatomic, copy) NSString* appVersion; //例如"22.6.0"
@property (nonatomic, copy) NSString* deviceId; //例如"3729998943617345"
@end

@interface LiveStreamConfiguration : NSObject

/**
 创建默认参数模型

 @return 参数模型
 */
+ (instancetype)defaultConfiguration;

/**
 推流地址
 */
@property (nonatomic, copy) NSString *rtmpURL;

/**
 多推流地址，按默认内部策略进行调度
 */
@property (nonatomic, copy) NSArray<NSString *> *URLs;

/**
 调度参数
 */
@property (nonatomic, copy) NSDictionary *sdkParams;
/**
 sdkParams["PushBase"]
 */
@property (nonatomic, copy) NSDictionary *pushBase;

/**
 app 标志符，用于区分推流日志
 */
@property (nonatomic, copy) NSString *project_key;

/**
 业务层app的一些信息，目前仅噪声估计算法的模型下发需要
 */
@property (nonatomic, strong) LiveStreamAppInfo *appInfo;

/**
 推流模式 （纯音频推流、音视频推流、静音推流）,默认音视频
 */
@property (nonatomic, assign) LiveStreamMode streamMode;

/**
 音源选择，默认使用LiveAudioSourceMix
 */
@property (nonatomic, assign) LiveStreamAudioSource audioSource;


/**
 采集分辨率，仅对内置camera 生效，外置请单独配置。
 默认值为 AVCaptureSessionPreset1280x720
 */
@property (nonatomic, copy) NSString *capturePreset;

/**
 输出分辨率，默认会根据屏幕提供一个适配默认值
 */
@property (nonatomic, assign) CGSize outputSize;

/**
 视频初始码率 默认为 800 * 1000
 */
@property (nonatomic, assign) NSUInteger bitrate;

/**
 视频最大上调码率 默认为 1024 * 1000
 */
@property (nonatomic, assign) NSUInteger maxBitrate;

/**
 视频最小下调码率 默认为 512 * 1000
 */
@property (nonatomic, assign) NSUInteger minBitrate;

/**
 音频编码码率 默认为 64 * 1000
 */
@property (nonatomic, assign) NSUInteger audioBitrate;

/**
 动态码率策略调整的频率，-1(默认) 表示随时可以调整，0表示不允许调整，大于0 表示限制调整间隔/秒
 */
@property (nonatomic, assign) NSInteger videoBitrateAdjustFreq;

/**
 视频帧率, 默认18，会随LiveStreamSession._fps一起更新
 */
@property (nonatomic, assign) NSUInteger videoFPS;

/**
 关键帧间隔, 默认2s
 */
@property (nonatomic, assign) NSInteger gopSec;

/// 关键帧最大间隔，默认0
@property (nonatomic, assign) CGFloat gopSecMax;

/// 决定硬编limit 系数，默认0
@property (nonatomic, assign) CGFloat videoBitrateLimitRate;

/**
 是否设置硬编的期望帧率，默认NO
 */
@property (nonatomic, assign) BOOL disableSetEncodeExpectFps;

/**
 发生编码问题时，是否内部自行重启一次
 */
@property (nonatomic, assign) int needRestartEncoderInternal;
/**
 开启B帧的情况下，是否不设置kVTCompressionPropertyKey_DataRateLimits，默认NO
 */
@property (nonatomic, assign) BOOL disableDataRateLimitsWithBFrame;

/**
 是否开启B帧，默认为 NO
 */
@property (nonatomic, assign) BOOL enableBFrame;

/**
 不开启节点优选的情况下是否缓存本地LocalIP
 */
@property (nonatomic, assign) BOOL isEnableLocalTransfer;

/**
 bFrameBitrateRatio：开启B帧的前提下，视频码率下降比例，默认-1表示不下降
 */
@property (nonatomic, assign) float bFrameBitrateRatio;

/**
 开启B帧的情况下，编码器给的原始dts会大于pts，dtsAdjustParam表示给dts固定减少多少个帧间隔，用来避免dts > pts
 */
@property (nonatomic, assign) NSInteger dtsAdjustParam;

/**
 有二层B帧的情况下，将NALU header中nuh_temporal_id_plus1设置为2
 */
@property (nonatomic, assign) BOOL markLayeredBFrame;

/**
 视频编码插入颜色信息
 */
@property (nonatomic, assign) BOOL videoEncodeWriteColorInfo;

/**
 视频编码策略参数，可以针对不同编码器设置不同策略，PushBase中的结构如下：
{
    "videoEncoderStrategy": {
        "bytevc1": {...},
        "hardBytevc1":{...}
        ...
    }
} */
@property (nonatomic, strong) NSDictionary* videoEncoderStrategy;
- (NSDictionary*)strategyOfCurrentVideoEncoder;

/**
 感兴趣编码区域参数，可以针对不同编码器设置不同策略，PushBase中的结构如下：
{
    "roi": {
        "bytevc1": {...},
        "hardBytevc1":{...}
        ...
    }
} */
@property (nonatomic, strong) NSDictionary* videoEncoderRoi;
- (NSDictionary*)roiOfCurrentVideoEncoder;

/**
 节点优选是否需要轮询遍历ip, 默认为YES
 */
@property (nonatomic, assign) BOOL nodeProbePoll;

/**
 节点优选超时接口耗时
 */
@property (nonatomic, assign) NSUInteger optimumTimeoutMs;

/**
 节点优选超时接口开关，默认为开启，走新接口
 */
@property (nonatomic, assign) BOOL enableNewOptimumInterface;
/**
 是否开启NTP，默认为 NO
 实际应该没有业务在用，并且实测启用还有问题
 */
@property (nonatomic, assign) BOOL enableNTP;

/**
 NTP服务器
 实际应该没有业务在用，并且实测启用还有问题 
 */
@property (nonatomic, strong) NSArray<NSString *> *NTPServers;

/**
 码率自适应策略类型(default is Normal)
 */
@property (nonatomic, assign) LiveStreamBitrateAdaptationStrategy bitrateAdaptStrategy;

/**
 是否开启OpenGop，默认为 NO
 */
@property (nonatomic, assign) BOOL enableOpenGOP;

/**
 音频声道数，默认为 2
 */
@property (nonatomic, assign) NSUInteger audioChannelCount;
/**
 音频采样, 默认为 44100
 */
@property (nonatomic, assign) NSUInteger audioSampleRate;

/**
 日志上报间隔, 默认为0
   > 0 周期性上报
  <= 0 不上报
 */
@property (nonatomic, assign) NSInteger streamLogTimeInterval;

/**
 发布成功回调间隔。默认为3S
 */
@property (nonatomic, assign) NSInteger streamPublishSuccessInterval;

/**
 实时获取音频音强控制,默认NO
 */
@property (nonatomic, assign) BOOL allowsRealTimeAudioPowerLevel;
/**
 新的卡顿上报方式,默认NO
 */
@property (nonatomic, assign) BOOL enableNewNetWorkQuality;

/**
 音频编码类型
 默认为 LiveStreamAudioCodec_AT_AAC_LC
 */
@property (nonatomic, assign) LiveStreamAudioCodec aCodec;

/**
 图像编码类型
 默认为 LiveStreamVideoCodec_VT_264
 */
@property (nonatomic, assign) LiveStreamVideoCodec vCodec;

/**
 图像编码硬软编标识
 默认为YES
 */
@property (nonatomic, assign) BOOL vIsHardware;

/**
 编码性能等级
 264 默认为 LiveEnCodecMainAutoLevel
 ByteVC0 默认为 LiveEnCodecMainAudiLevel
 ByteVC1 默认为 LiveEnCodecByteVC1MainAutoLevel
 */
@property (nonatomic, assign) LiveProfileLevelType profileLevel;

/**
 是否开启Extension模式, 默认为关闭
 */
@property (nonatomic, assign) BOOL enableExtenionMode;

/**
 是否开启后台模式, 默认为关闭
 */
@property (nonatomic, assign) BOOL enableBackgroundMode;

/**
 后台推流图像数据
 */
@property (nonatomic, strong) UIImage *backgroundImage;

/**
 是否开启自定义 SEI
 */
@property (nonatomic, assign) BOOL useCustomizedSEI DEPRECATED_MSG_ATTRIBUTE("will be delete");

/**
 add sei source in non-i frame
 */
@property (nonatomic, assign) BOOL SEINeedSource;

@property (nonatomic, assign) BOOL enableCompleteFrames;

@property (nonatomic, copy) NSString *authorizationString;

/**
 是否开启W SEI发送
*/
@property (nonatomic, assign) BOOL enableWSEI;

@property (nonatomic, assign) BOOL enableDownPKResolution;
// liveCore析构stopAudioCapture方法是否允许异步执行
@property (nonatomic, assign) BOOL enableAudioCaptureStopAsync;
// liveCore连麦模块是否允许强制改推流布局
@property (nonatomic, assign) BOOL enableForceCompositingLayout;
// liveCore是否使用多级渐进纹理来平滑纹理下采样:
// <=0 不使用mipmap；>=1 使用mipmap；0<r<1 宽高下降比例都<=r才使用mipmap
@property (nonatomic, assign) float enableMipmapRatio;
/// Whether to enable RTC time consuming statistics
@property (nonatomic, assign) BOOL enableRTCElapseStatistics;

//expectFps为0：不走shouldAdaptFpsWithPts丢帧逻辑，非0则走shouldAdaptFpsWithPts丢帧逻辑。
//丢到的目标帧率为LiveStreamConfiguration.videoFPS。目前未见其他用途。
@property (nonatomic, assign) int expectFps;
//shouldAdaptFpsWithPts丢帧后，平滑视频帧pts
@property (nonatomic, assign) BOOL videoAdapterEnableSmooth;

//是否允许SEI中带上算法信息
@property (nonatomic, assign) BOOL enableSeiProcessor;
//发送算法SEI的时间间隔，单位为s
@property (nonatomic, assign) NSInteger seiProcessorInterval;

@property (nonatomic, assign) BOOL psnrEnable;
@property (nonatomic, assign) int psnrPeriodSeconds;
@property (nonatomic, assign) int psnrPeriodGops;
@property (nonatomic, assign) int psnrCalcFrames;
@property (nonatomic, assign) BOOL psnrUseByteVC1;
@property (nonatomic, assign) BOOL psnrUseByteVC0;
@property (nonatomic, assign) BOOL uploadLogFromInternal;
@property (nonatomic, assign) BOOL psnrReportList;

/**
 为NO时，可以支持多路mix
 */
@property (nonatomic, assign) BOOL reduceMode;

@property (nonatomic, assign) LiveStreamLogFlag liveStreamLogFlag;

@property (nonatomic, assign) int64_t seiCurrentShiftDiffTime;
@property (nonatomic, assign) BOOL enableSeiCurrentShiftDiffTime;

/**
 是否开启手工拼 HEAAC config packet，默认为 NO
 */
@property (nonatomic, assign) BOOL enableManualHEAACConfigPacket;

/**
 是否允许设置 open gop，默认为 YES，目前只控制 H264 编码
 */
@property (nonatomic, assign) BOOL enableSetOpenGOP;
/**
 是否允许设置 MaxKeyFrameIntervalDuration，默认为 NO
 */
@property (nonatomic, assign) BOOL enableSetGopSec;
@property (nonatomic, assign) BOOL enableNewSetOutputSizeMode;

/**
 在仅有camera时，并且设置camera的布局不是铺满时，是否要加mixnode，
 默认是yes，用于vpass 做开关
 */
@property (nonatomic, assign) BOOL addMixerNodeWhenCameraNotFull;

/// 控制是否走新的更新SendCache config 逻辑
@property (nonatomic, assign) BOOL enableNewUpdateSendCacheConfig;

/// 控制是否用新的alpha支持逻辑
@property (nonatomic, assign) BOOL enableNewAlphaSupport;

/**
 * 视频编码类实现版本，默认 2（V2）。
 */
@property (nonatomic, assign) int vEncImpl;

/**
 是否启用黑帧内存泄漏修复，默认 YES
 */
@property (nonatomic, assign) BOOL enableBlackFrameLeakFix;

/**
 是否允许外界设置自动重连开关，默认为YES
 */
@property (nonatomic, assign) BOOL enableSetAutoReconnect;

/**
 是否启用黑帧优化，默认 NO
 */
@property (nonatomic, assign) BOOL enableBlackFrameOptimization;

/**
 rtc延迟合流，默认为NO （推给观众的rtc合流布局更新时机，延后至对端rtc视频首帧接收时刻）
 */
@property (nonatomic, assign) BOOL enableDeferredCompositingLayout;

/**
 端上合流模块，同一路流 get 到相同的帧对象不做处理，解决闪屏问题
 */
@property (nonatomic, assign) BOOL unableMixerWithSameFrameBuffer;

/**
 是否启用分辨率控制优化，默认 YES
 */
@property (nonatomic, assign) BOOL enableVideoResOpt;

/**
 是否启用 add mix 的check逻辑，默认 NO
 */
@property (nonatomic, assign) BOOL enableAddMixCheck;

/**
 是否启用推流端的卡顿信息统计功能，启用后会将推流端的卡顿信息在发I帧时加到SEI，默认 YES
 */
@property (nonatomic, assign) BOOL enableRenderStallStats;

/**
 是否在 LSGLPictureInput 读到 GLError 时 purge frame buffer，默认 NO
 */
@property (nonatomic, assign) BOOL purgeFBOnInputGLError;

/**
 是否启用视频编码器输入时间戳限制（规避系统 265 编码码率 bug），默认 YES
 */
@property (nonatomic, assign) BOOL enableVEncInputPtsLimit;

/**
 是否针对编码前的数据开启时间戳校验同步逻辑，默认 NO
 */
@property (nonatomic, assign) BOOL enableVSyncModule;

/**
 是否只在 view 被添加到 view tree 里才渲染连麦远端视频，默认 YES
 */
@property (nonatomic, assign) BOOL onlyRenderOnViewReady;

/**
 客户端定时地通过siti算法，计算获取实际需要的码率，并更新直播中的实际帧率/码率。初期用于录屏直播场景。
 是否启用SITI，默认 NO
 */
@property (nonatomic, assign) BOOL enableSITI;
@property (nonatomic, strong) SITIConfig* sitiConfig;

@property (nonatomic, assign) BOOL fixStopInternalStuck;

/// 开启降级监听，默认 YES
@property (nonatomic, assign) BOOL enablePerformanceObserve;

/// 多少帧算一次 人像切割轮廓信息 ,默认为1
@property (nonatomic, assign) NSInteger contourCalculateThreshold;
/// 是否允许人像切割轮廓信息计算，默认为YES
@property (nonatomic, assign) NSInteger enableContourCalculate;
/// 是否允许给rtc发送的contour info 合并入之前的sei中
@property (nonatomic, assign) BOOL enableMergeContourInfoSEI;

//// 是否允许计算音频响读值并通过sei上报
@property (nonatomic, assign) BOOL enableAudioLoudnessToSei;

//// 是否允许计算音频响读值并通过sei上报(新的计算方式，考虑连麦对端主播声音)
@property (nonatomic, assign) BOOL enableCalculateAudioLoudness;

//// 是否允许底层上报日志时带上common log
@property (nonatomic, assign) BOOL enableNativeReportCommonLog;

/**
 是否开启两帧耗时卡顿检测，默认 YES
 */
@property (nonatomic, assign) bool enableVideoPipelineLagDetection;

/**
 推给两帧耗时卡顿检测标准间隔，单位ms，默认为100ms
 */
@property (nonatomic, assign) int videoPipelineLagDetectionTimeGap;

/**
 视频编码器补帧目标帧率，默认 -1，表示不启用补帧逻辑
 */
@property (nonatomic, assign) int feedFrameTargetFps;

/**
 视频降噪算法初始化参数，默认nil
 */
@property (nonatomic, copy) NSDictionary *videoDenoiseParams;

/**
 推流视频帧率降级开关和查询表，用于开启连麦时推流帧率降级，防止出现性能问题，默认nil
 */
@property (nonatomic, assign) BOOL interactFallbackFps;
@property (nonatomic, copy) NSDictionary *fallbackFpsMap;

/// 用于视频优化开关，默认是YES
@property (nonatomic, assign) BOOL videoOptSwitch;

/// 用于内存优化开关，默认是NO
@property (nonatomic, assign) BOOL memoryOptSwitch;

/// 用于稳定性优化的mixer开关，默认值是NO
@property (nonatomic, assign) BOOL stableReliabilityOptimizationMixer;


/// 用于监控preview_fps与meta_video_framerate的差距来表示当前性能状态，
/// 动态控制视频链路上的一些耗时功能的开关，默认是NO
@property (nonatomic, assign) BOOL perfAwareSwitch;

///用于增加session stop状态控制开关，默认是YES
@property (nonatomic, assign) BOOL addStopStatus;
/**
 RTS 推流实现版本，默认 2
 */
@property (nonatomic, assign) int rtsEngineVersion;

/**
 RTS 推流是否启用 DTLS，默认 NO
 */
@property (nonatomic, assign) BOOL rtsEnableDtls;

/**
 RTS 推流 http 信令端口号，默认 0（表示不设置）
 */
@property (nonatomic, assign) int rtsHttpPort;

/**
 RTS 推流 网络质量报告，默认 NO（表示不启用）
 */
@property (nonatomic, assign) BOOL rtmNetReport;

/**
 RTS 推流 网络质量报告控制参数，黄灯丢包率 默认 0.1
 */
@property (nonatomic, assign) float rtmNetPoorLos;

/**
 RTS 推流 网络质量报告控制参数，红灯丢包率 默认 0.3
 */
@property (nonatomic, assign) float rtmNetBadLos;

/**
 RTS 推流 网络质量报告控制参数，黄灯延迟 默认 300
 */
@property (nonatomic, assign) int rtmNetPoorRtt;

/**
 RTS 推流 网络质量报告控制参数，红灯延迟 默认 600
 */
@property (nonatomic, assign) int rtmNetBadRtt;

/**
 RTS 推流 网络质量报告控制参数，用于触发黄灯报告 默认 2
 */
@property (nonatomic, assign) int rtmNetPoorInterval;

/**
 RTS 推流 网络质量报告控制参数，用于触发红灯报告 默认 5
 */
@property (nonatomic, assign) int rtmNetBadInterval;

/**
 RTS 推流内部使用的下发参数合集，json 串，默认 @""
*/
@property (nonatomic, copy) NSString* rtsConfig;

/**
 LiveIO 推流内部使用的下发参数合集，json 串，默认 @""
*/
@property (nonatomic, copy) NSString* liveioSettings;

/**
 LiveIO rtmp lock opt，默认为 NO
 */
@property (nonatomic, assign) BOOL rtmpLockOpt;

/**
 Effect出帧后bypass_output不做渲染直接送入rtc 开关，默认为NO，
 主播通过sdkParams控制，嘉宾侧为NO.
*/
@property (nonatomic, assign) BOOL bypassSkipRender;

/**
 是否开启提升成功率优化
*/
@property (nonatomic, assign) BOOL openSuccessRateOpt;

/**
 是否开启 transport SetupUri 多次调用保护
*/
@property (nonatomic, assign) BOOL guardTransportSetupUri;

/**
 是否开启网络切换重连策略优化
*/
@property (nonatomic, assign) BOOL networkStrategyOpt;

/**
 是否开启quic interrupt
*/
@property (nonatomic, assign) BOOL abortRequestOpt;

@property (nonatomic, assign) BOOL enableAppNotification;


@property (nonatomic, assign) NSUInteger hardwareAACControlMode;

@property (nonatomic, assign) NSUInteger hardwareAACQuality;
@end
