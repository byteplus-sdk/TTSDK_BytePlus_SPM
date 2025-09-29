//
//  LiveCore.h
//  LiveStreamSdkDemo
//
//  Created by 赵凯 on 2019/6/17.
//  Copyright © 2019 live-sdk. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <CoreMedia/CoreMedia.h>
#import "LiveStreamLibrary.h"
#import "LiveStreamCapture.h"

typedef NS_ENUM(NSInteger,LiveCoreRunState)
{
    LiveCoreRunStateNone = 0,
    LiveCoreRunStateStartStreaming ,//开始普通推流
    LiveCoreRunStateStopStreaming,
    LiveCoreRunStateWillStartInteractStreaming,//准备开始连麦推流
    LiveCoreRunStateStartInteractStreaming ,//开始连麦推流
    LiveCoreRunStateStopInteractStreaming,
    LiveCoreRunStateEndLiveCore,
};
typedef NS_ENUM(NSUInteger, LiveCoreNetworkQuality) {
    LiveCoreNetworkQualityUnknown = 0,
    LiveCoreNetworkQualityExcellent,
    LiveCoreNetworkQualityPoor,
    LiveCoreNetworkQualityBad,
};


typedef NS_ENUM(NSInteger, LiveCoreAudioPlayerMode)
{
    eLiveCoreAudioPlayerOnlyPlay = 0,   //just play audio, do not mix to cdn and rtc
    eLiveCoreAudioPlayerOnlyCDN = 1,    //just play audio, mix to cdn, not mix to rtc
    eLiveCoreAudioPlayerOnlyRTC = 2,    //just play audio, mix to rtc, not mix to cdn
    eLiveCoreAudioPlayerCDNAndRTC = 3,  //play audio, mix to rtc and cdn
};

typedef NS_ENUM(NSInteger, LiveCoreBusinessScene)
{
    LiveCoreBusinessSceneCommonCast = 0,   // business scene of common real time av broadcast
    LiveCoreBusinessSceneScreenCast = 1,    // business scene of record screen broadcast
};

typedef NS_ENUM(NSInteger, LiveCoreGetHostInfoType) {
    LiveCoreGetHostInfoTypeCommon = 0,
    LiveCoreGetHostInfoTypePerformance = 1,
};

#ifndef LIVE_STREAM_DECLARE_TC_CODE_BLOCK
typedef NS_OPTIONS(NSInteger, LiveCoreLogFlag) {
    LiveCoreLogFlagNone                = 0,
    LiveCoreLogFlagLiveStreaming       = 1 << 0, /// Print LiveStreaming log
    LiveCoreLogFlagInteract            = 1 << 1, /// Print Interact log
    LiveCoreLogFlagTimorGame           = 1 << 2, /// Print TimorGame log
    LiveCoreLogFlagKTV                 = 1 << 3, /// Print KTV log
    LiveCoreLogFlagCapture             = 1 << 4, /// Print Capture log
    LiveCoreLogFlagAlogLiveStreaming   = 1 << 5, /// Write LiveStreaming log to alog
    LiveCoreLogFlagAlogInteract        = 1 << 6, /// Write Interact log to alog
    LiveCoreLogFlagAlogTimorGame       = 1 << 7, /// Write TimorGame log to alog
    LiveCoreLogFlagAlogKTV             = 1 << 8, /// Write KTV log to alog
    LiveCoreLogFlagAlogCapture         = 1 << 9, /// Write Capture log to alog
    
    LiveCoreLogFlagPrint          = (LiveCoreLogFlagLiveStreaming |
                                     LiveCoreLogFlagInteract |
                                     LiveCoreLogFlagTimorGame |
                                     LiveCoreLogFlagKTV |
                                     LiveCoreLogFlagCapture),   /// Print all log.
    LiveCoreLogFlagAlog           = (LiveCoreLogFlagAlogLiveStreaming |
                                     LiveCoreLogFlagAlogInteract |
                                     LiveCoreLogFlagAlogTimorGame |
                                     LiveCoreLogFlagAlogKTV |
                                     LiveCoreLogFlagAlogCapture),/// Write all log to alog.
    LiveCoreLogFlagAll            = (LiveCoreLogFlagLiveStreaming |
                                     LiveCoreLogFlagInteract |
                                     LiveCoreLogFlagTimorGame |
                                     LiveCoreLogFlagKTV |
                                     LiveCoreLogFlagCapture |
                                     LiveCoreLogFlagAlogLiveStreaming |
                                     LiveCoreLogFlagAlogInteract |
                                     LiveCoreLogFlagAlogTimorGame |
                                     LiveCoreLogFlagAlogKTV |
                                     LiveCoreLogFlagAlogCapture),
};
#endif //LIVE_STREAM_DECLARE_TC_CODE_BLOCK

@class LiveStreamSession;
@class LiveStreamConfiguration;

#pragma mark - LiveCoreRunInfo

@interface LiveCoreRunInfo : NSObject
@property (nonatomic, copy) NSString *project_key;
@end

typedef NS_OPTIONS(NSUInteger, LiveCoreModule) {
    LiveCoreModuleCapture        = 1 << 0,      // 内部采集，不开启需要外部输入视频数据
    LiveCoreModuleLiveStreaming  = 1 << 1,      // 推流
    LiveCoreModuleInteract       = 1 << 2,      // 连麦
    LiveCoreModuleTimorGame       = 1 << 3,      // 小游戏
};

typedef NS_OPTIONS(NSInteger, LCPipelineMode) {
    LCPipelineMode_LiveStreaming    = 1 << 0,
    LCPipelineMode_Interact         = 1 << 1,
    LCPipelineMode_TimorGame        = 1 << 2,
    LCPipelineMode_KTV              = 1 << 3,
    LCPipelineMode_RTCGame          = 1 << 4,
};

typedef NS_ENUM(NSInteger, LCAudioCallbackType){
    LCAudioCallbackTypeMicrophone   = 0,
    LCAudioCallbackTypeInteract     = 1
};

typedef NS_ENUM(NSInteger, LCUpdateConfigResultType){
    LCUpdateConfigResultType_Success        = 0,
    LCUpdateConfigResultType_InvalidParam     = -1,
    LCUpdateConfigResultType_WrongRange     = -2,
    LCUpdateConfigResultType_ParamMergeFail = -3,
    LCUpdateConfigResultType_NoPermission   = -4,
};

typedef void (^LCUpdateConfigResultCallback)(LCUpdateConfigResultType result);

#pragma mark - LiveCore
@interface LiveCore : NSObject
//是否开启解耦模式, 默认 NO
@property (class, nonatomic, assign) BOOL interactDecouple;

#pragma mark - 推流
@property (nonatomic, strong, readonly) LiveStreamSession *liveSession;
/**
 推流状态/错误回调
 */
@property (nonatomic, copy) void(^statusChangedBlock)(LiveStreamSessionState state, LiveStreamErrorCode errCode);


/**
 回调采集数据和从远端收到的数据
 */
@property (nonatomic, copy) void(^didCapturedAudioFrame)(void *data, int numberOfFrames, int channels, int64_t pts, LCAudioCallbackType type);

@property (nonatomic, copy) void(^didCapturedAudioFrameWithSampleRate)(void *data, int numberOfFrames, double sampleRate, int channels, int64_t pts, LCAudioCallbackType type);

/**
回调ByteAudio透传上来的混完的音频数据给录屏
*/
@property (nonatomic, copy) void(^didRecordAudioFrame)(void *data, int numberOfFrames, int channels, int64_t pts, LCAudioCallbackType type);

/**
 推流视频帧率更改回调
 @param frameRate 最新的推流帧率
 @param recommandMinCaptureFps 推荐的最低采集帧率，大于0时有效，不大于0时请忽略
 */
@property (nonatomic, copy) void(^pushStreamVideoFrameRateChangedBlock)(NSInteger frameRate, NSInteger recommandMinCaptureFps);

/**
 推流失败重连次数，默认9次
*/
@property (nonatomic, assign, readwrite) NSInteger reconnectCount;

/**
    AppLog 相关的类和方法
 */
@property (nonatomic, assign) BOOL gotAppUploader;
@property (nonatomic, assign) Class appLogClass;
@property (nonatomic, assign) SEL appLogUploadMethod;

/**
 设置 log 等级
 */
@property (nonatomic, assign) LiveStreamLogLevel logLevel;
/**
 LiveCore 启用的模块
 */
@property (nonatomic, assign) LiveCoreModule enabledModule;

/**
    设置是否使用外部AU，默认NO使用rtc内部AU，YES使用LiveCore的AU
 */
@property (nonatomic, assign) BOOL enableExternalAU;

/**
    设置推黑帧时，内部是否一直推黑帧。默认为YES
    如果为yes, 那么一直是黑帧
    如果为no,那么使用外部的视频源
 */
@property (nonatomic, assign) BOOL enableKeepDarkFrame;


/*
  在推黑帧时是否允许pipeline，默认为NO
 在为YES时，推流可以合并远端视频，但是要注意自己的推流分辨率要求宽度是16的倍数
 具体是推摄像头时打开
 */
@property (nonatomic, assign) BOOL enablePipelineKTVCamera;

/*
 default is NO
 */
@property (nonatomic, assign) BOOL enableMergeRtcExtraDataToLiveStream;

/**
 设置是否将关闭直播间，如果设置为YES,那么在didleavechannel时，不会再切换到客户端合流
 */
@property (nonatomic, assign) BOOL willCloseLivingRoom;

@property (nonatomic, assign) BOOL changeToFullInteractOnlySelf;

/**
是否跳过向 rtc 传递数据的环节，部分业务场景下嘉宾已语音上麦，已经开启了推流，但再开启摄像头设置美颜等操作过程不希望被混合到流里推出去，可通过该状态进行数据拦截
`YES`: 跳过向 rtc 传递视频数据  `NO`：可以向 rtc 传递视频数据
 */
@property (nonatomic, assign) BOOL interactIgnoreCaptureVideoBuffer;

+ (NSString *)getSdkVersion;

- (instancetype)initWithMode:(LiveCoreModule)mode;

@property (nonatomic, copy) BOOL (^queryIsNeedStreamingCallback)(void);

/**
 lens智感高清算法LiveCore相关json参数，默认nil
 {
     "enable": true, //总开关
     "bitrateRatio": 0.9, //开启智感高清时，推流的码率系数
     "interactDisableBitrateRatio": true //连麦时是否恢复码率
 }
 */
@property (nonatomic, copy) NSDictionary *lensEnhancedAlgorithmParams;

/**
 创建推流模块

 @param config 详见 LiveStreamConfiguration.h
 */
- (void)setupLiveSessionWithConfig:(LiveStreamConfiguration *)config;

/**
 在删除livecore对象前调用，livecore释放内存对象
 */
- (void) cleanUp;

/**
 切换数据链路模式
 */
- (void)setEnablePipelineMode:(LCPipelineMode)mode;
- (void)setDisablePipelineMode:(LCPipelineMode)mode;

/**
 获取推流器
 */
- (LiveStreamSession *)getStreamSession DEPRECATED_MSG_ATTRIBUTE("Please use @property (nonatomic, strong, readonly) LiveStreamSession *liveSession;");

/**
 获取内部的 OpenGL Context
 */
- (EAGLContext *)getEAGLContext;

/**
 开启推流
 */
- (void)startStreaming;

/**
 关闭推流
 */
- (void)stopStreaming;

/**
 强制重新推流
*/
- (void)retryStreaming;

/**
 打开/关闭 自动重连
 */
- (void)setShouldAutoReconnect:(BOOL)enable;

/**
 获取推流状态

 @discussion
    非端上合流模式在连麦过程中为 false 状态
 @return 推流状态
 */
- (BOOL)isStreaming;

/**
set parameters of stream dynamically
*/
- (void)updateStreamingConfiguration:(NSDictionary *)sdkParams;

- (void)updateStreamingConfiguration:(NSDictionary *)sdkParams callback:(LCUpdateConfigResultCallback)callback;

/**
设置PSNR 相关参数
*/
- (void)updatePSNRStatisticsFrames:(NSInteger)statisticsFrames
                     periodSeconds:(NSInteger)periodSeconds
                            enable:(BOOL)enable;

/// 从sdkParams参数中获取控制相机采集的size
/// @param sdkParams 参数下发
- (CGSize)getCameraOutputSizeFromParams:(NSDictionary *)sdkParams;
/**
    效果处理后的数据直接push给推流、连麦
 */
- (void)pushEffectedVideoBuffer:(CVPixelBufferRef)pixelBufferRef
                        texture:(int32_t)textureId
                      andCMTime:(CMTime)pts;

/**
 在调用了startPushEffectedFrame后，调用此方法，会将直接推流和发送给rtc
 */
- (void)pushEffectedVideoBufferAfterStarted:(CVPixelBufferRef) pixelBufferRef
                        texture:(int32_t) textureId
                                  andCMTime:(CMTime) pts;

/**
    外部开始/停止推处理后的数据
 */
- (void)startPushEffectedFrame;
- (void)stopPushEffectedFrame;

/**
    效果处理后的数据直接push给推流、连麦
 */
- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
           andTimestamp:(CMTime)pts;

/**
 输入音频数据

 @param data 音频数据
 @param size 音频数据字节数
 @param inNumberFrames 音频帧数量
 @param pts 时间戳(CMTime)
 */
- (void)pushAudioBuffer:(uint8_t *)data
             andDataLen:(size_t)size
      andInNumberFrames:(int)inNumberFrames
              andCMTime:(CMTime)pts;

/**
 输入音频数据到对应的 track
 @param data 音频数据
 @param size 长度
 @param sampelRate 采样率
 @param channels 信道数
 @param bytesPerSample 每采样字节数
 @param pts 时间戳 us
 @param tid 用于标志音频track的唯一标志符
 */
- (void)pushAudioBuffer:(uint8_t *)data
             andDataLen:(size_t)size
             sampelRate:(int)sampelRate
               channels:(int)channels
      andBytesPerSample:(int)bytesPerSample
              timestamp:(int64_t)pts
                trackId:(int)tid;

/**
 设置推流静音
 */
- (void)setAudioMute:(BOOL)mute;

/**
 设置推流静音
 */
- (void)setAudioMute:(BOOL)mute event_from:(NSString *)eventfrom;

/**
 设置采集音量
 */
-(void)setMicVolume:(float)volume;

/**
 获取采集音量
 */
-(float)getMicVolume;

/*
 开始推黑帧
 */
- (void) startPushDarkFrame;

/*
 停止推黑帧
 */
- (void) stopPushDarkFrame;

/*
 连麦状态变化时，检查是否需要做一些降级参数降级或改变
 startInteract: true 连麦开始，false 连麦结束
 */
- (void)onInteractSatusChange:(BOOL)startInteract;

/*
 通过SEI发生app附加信息，调用后，跟随之后的sei发送，主要用于连麦混流布局信息的传递。仅在关键帧前发送。
 sei 载荷类型100，内容类似 {"ts":1502857493753,"source":"TTLiveSDK_iOS”,"app_data":XXX}，ts：为时间戳，毫秒；source：字符串，来源。app_data 存储appData
 @param key 添加的key
 @param value 添加的value：支持类型NSNumber（int、double、bool）、NSString、NSDictionary（json），有类型检查，按需设置； 如果value为 nil，则从sei信息中移出，之后不会再发送
 @param repeatTimes  <0 表示重复发送无限次，直到从sei信息中移出。>0时sendTimes值是多少就发送多少次。=0时，认为是不重复发送，因此只发送1次。
 @param keyFrameOnly 是否只在关键帧前发送
 @param allowsCovered 是否允许被覆盖
 */
- (int)sendSEIMsgWithKey:(NSString *)key value:(NSObject *)value repeatTimes:(NSInteger)sendTimes keyFrameOnly:(BOOL)keyFrameOnly allowsCovered:(BOOL)allowsCovered;

/*
 通过SEI发生app附加信息，调用后，跟随之后的sei发送，主要用于连麦混流布局信息的传递。仅在关键帧前发送。
 sei 载荷类型100，内容类似 {"ts":1502857493753,"source":"TTLiveSDK_iOS”,"app_data":XXX}，ts：为时间戳，毫秒；source：字符串，来源。app_data 存储appData
 @param key 添加的key
 @param value 添加的value：支持类型NSNumber（int、double、bool）、NSString、NSDictionary（json），有类型检查，按需设置； 如果value为 nil，则从sei信息中移出，之后不会再发送
 @param repeatTimes  <0 表示重复发送无限次，直到从sei信息中移出。>0时sendTimes值是多少就发送多少次。=0时，认为是不重复发送，因此只发送1次。
 @param keyFrameOnly 是否只在关键帧前发送
 @param allowsCovered 是否允许被覆盖
 @param timeGap sei 发送时间间隔 单位：ms
 */
- (int)sendSEIMsgWithKey:(NSString *)key value:(NSObject *)value repeatTimes:(NSInteger)sendTimes keyFrameOnly:(BOOL)keyFrameOnly allowsCovered:(BOOL)allowsCovered timeGap:(int)timeGap;

/*
 通过SEI发生app附加信息，调用后，跟随之后的sei发送，主要用于连麦混流布局信息的传递。仅在关键帧前发送。
 sei 载荷类型100，内容类似 {"ts":1502857493753,"source":"TTLiveSDK_iOS”,"app_data":XXX}，ts：为时间戳，毫秒；source：字符串，来源。app_data 存储appData
 @param key key 添加的key
 @param value 添加的value：支持类型NSNumber（int、double、bool）、NSString、NSDictionary（json），有类型检查，按需设置； 如果key为 nil，则从sei信息中移出，之后不会再发送
 @param repeatTimes <0 表示重复发送无限次，直到从sei信息中移出。>0时sendTimes值是多少就发送多少次。=0时，认为是不重复发送，因此只发送1次。
 @param keyFrameOnly 是否只在关键帧前发送
 @param allowsCovered 是否允许被覆盖
 @param timeGap sei 发送时间间隔 单位：ms
 @param seiFlag 0 代表正常的sei， 1 代表发送一个加密sei
 */
- (int)sendSEIMsgWithKey:(NSString *)key value:(NSObject *)value repeatTimes:(NSInteger)sendTimes keyFrameOnly:(BOOL)keyFrameOnly allowsCovered:(BOOL)allowsCovered timeGap:(int)timeGap seiFlag:(int)seiFlag;

/*
 通过SEI发生app附加信息，调用后，跟随之后的sei发送，主要用于连麦混流布局信息的传递。仅在关键帧前发送。
 sei 载荷类型100，内容类似 {"ts":1502857493753,"source":"TTLiveSDK_iOS”,"app_data":XXX}，ts：为时间戳，毫秒；source：字符串，来源。app_data 存储appData
 @param key key 添加的key
 @param value 添加的value：支持类型NSNumber（int、double、bool）、NSString、NSDictionary（json），有类型检查，按需设置； 如果key为 nil，则从sei信息中移出，之后不会再发送
 @param repeatTimes <0 表示重复发送无限次，直到从sei信息中移出。>0时sendTimes值是多少就发送多少次。=0时，认为是不重复发送，因此只发送1次。
 @param keyFrameOnly 是否只在关键帧前发送
 @param allowsCovered 是否允许被覆盖
 @param timeGap sei 发送时间间隔 单位：ms
 @param seiFlag 0 代表正常的sei， 1 代表发送一个加密sei
 @param pts sei 信息绑定的时间戳
 */
- (int)sendSEIMsgWithKey:(NSString *)key value:(NSObject *)value repeatTimes:(NSInteger)sendTimes keyFrameOnly:(BOOL)keyFrameOnly allowsCovered:(BOOL)allowsCovered timeGap:(int)timeGap seiFlag:(int)seiFlag pts:(CMTime)pts;

/*
 通过SEI发生app附加信息，调用后，跟随之后的sei发送，主要用于连麦混流布局信息的传递
 sei 载荷类型100，内容类似 {"ts":1502857493753,"source":"TTLiveSDK_iOS”,"app_data":XXX}，ts：为时间戳，毫秒；source：字符串，来源。app_data 存储appData
 @param key 添加的key
 @param value 添加的value：支持类型NSNumber（int、double、bool）、NSString、NSDictionary（json），有类型检查，按需设置； 如果key为 nil，则从sei信息中移出，之后不会再发送
 @param repeatTimes  <0 表示重复发送无限次，直到从sei信息中移出。>0时sendTimes值是多少就发送多少次。=0时，认为是不重复发送，因此只发送1次。
 */
- (int)sendSEIMsgWithKey:(NSString *)key value:(NSObject *)value repeatTimes:(NSInteger)sendTimes;

- (void)addUserMetaData:(NSString *)key value:(NSString *)value flag:(int)flag;


- (void)pushRestart:(NSData *)jsonInfo DEPRECATED_MSG_ATTRIBUTE("Please use onLiveSdkParamsIssue");

- (void)onLiveSdkParamsIssue:(NSData *)jsonInfo;

/**
 控制手势魔法的声音是否推流，目前业务方还没用到这个接口。
 */
- (void)setAudioPlayerMixMode:(LiveCoreAudioPlayerMode)mode;

- (void)setSeiCurrentShiftDiffTime:(int64_t)timeMs;

/**
设置业务直播场景，当前只有录屏直播设置
 */
- (void)setBusinessScene:(LiveCoreBusinessScene)busiScene;

#pragma - mark DNSNodeSort
/**
 需要更新优选节点列表
 */
@property (nonatomic, copy) NSDictionary *(^shouldUpdateOptimumIPAddress)(NSString *host);
/**
 策略SDK根据参数来执行命令
 */
@property (nonatomic, copy) NSDictionary *(^excuteWithCommandAndUserInfo)(NSString *command, NSDictionary *userinfo);

#pragma mark - AB

/// 更新参数逻辑开关接口
@property (nonatomic, assign) Boolean enableUpdateConfigCallAB;

#pragma mark - log
/**
 上报log 日志回调接口
 */
@property (nonatomic,copy) void(^streamLogCallback)(NSDictionary *log);
@property (nonatomic,copy) void(^networkQualityCallback)(LiveCoreNetworkQuality networkQuality);
@property (nonatomic,copy) NSDictionary *(^hostInfoProvider)(LiveCoreGetHostInfoType type);
/**
 查找对应的推流信息
 @param name 键的名字，参考 LiveStreamInfoKeys
 @return 对应键名的InfoValue, 具体返回值请参考 LiveStreamInfoKeys
 */
- (id)getStreamInfoForKey:(NSString *)name;

/**
 根据Key查询时间戳
 */
- (long)getTimestampForKey:(NSInteger) key;

// 当前直播累计发送成功的音频字节数（bytes），NSNumber 为 long long 类型
- (NSNumber *)getAudioBytesSent;

// 当前直播累计发送成功的视频字节数（bytes），NSNumber 为 long long 类型
- (NSNumber *)getVideoBytesSent;

/**
 获取设置的音频码率，单位 kb
 */
- (NSUInteger)getMetaAudioBitrate;

/**
 获取设置的码率自适应策略， 默认为0 - normal | 1 为中等激进策略 | 2为最激进策略| 3为基于探测带宽的策略
 */
- (NSInteger)getBitrateStrategy;

// set audio device monitor.
- (void)setEnableAudioDeviceMonitor:(BOOL)enable timefreq:(int)time_freq_in_ms;

- (void)setADMonitorDelegate:(id<LiveCoreAudioDeviceMonitorDelegate>) delegate;

/*
 是否开启livecorecamera状态检查,默认为YES.
 中途设置为YES会开启检查，设置为NO,会关闭检查
 */
@property (nonatomic, assign) BOOL enableCheckingCameraRunningStatus;
#pragma mark - Debug Log
@property (nonatomic,copy) void(^debugLogBlock)(NSString *log);
-(void)debugLog:(NSString *)msg;

@property (nonatomic, strong) NSNumber*                       performanceLevel;

#ifndef LIVE_STREAM_DECLARE_TC_CODE_BLOCK
#pragma mark - Alog
@property (nonatomic, assign) BOOL                            liveCoreLogEnabled;
@property (nonatomic, assign) LiveCoreLogFlag                 liveCoreLogFlag;

/// app version
/// @param appVersion app version
+ (void)setAppVersion:(NSString *)appVersion;

/// Version Code
/// @param versionCode Version Code 
+ (void)setUpdateVersionCode:(NSString *)versionCode;
#endif //LIVE_STREAM_DECLARE_TC_CODE_BLOCK
@end

