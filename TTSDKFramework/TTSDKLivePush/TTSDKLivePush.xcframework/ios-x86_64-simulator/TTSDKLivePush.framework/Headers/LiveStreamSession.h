//
//  iLiveStream.h
//  WebrtcCaptureDemo
//
//  Created by tangzhixin on 2018/6/29.
//  Copyright © 2018 tangzhixin. All rights reserved.
//
#import "CommonMacros.h"
#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <AVFoundation/AVFoundation.h>
#import "LiveStreamConfiguration.h"
#import "LiveAudioConfiguration.h"
#import "LiveStreamMediaSource.h"

@class LiveStreamSession;
@protocol LiveStreamSessionProtocol;
@class LiveStreamLinkInfo;
@class LiveStreamCapture;


@interface LiveStreamSession : NSObject

/**
 LiveStreamSession stream delegate
 */
@property (nonatomic, weak) id<LiveStreamSessionProtocol> delegate;

/**
 LiveStreamSession 状态
 */
@property (nonatomic, readonly) LiveStreamSessionState liveSessionState;

/// 同步调用队列
@property (nonatomic, strong) dispatch_queue_t graphManagementQueue;

/**
 设置/查询是否静音
 
 @discussion
     静音推流非纯视频推流，纯视频推流可通过推流模式设置，具体参考 LiveStreamConfiguration.h
     支持推流中改变 audioMute 状态
 */
@property (nonatomic, assign, getter=isAudioMute) BOOL audioMute;

/**
 获取当前推流参数
 */
@property (nonatomic, readonly) LiveStreamConfiguration *configuration;

#pragma mark - Report Log TODO 后续迁移到 LiveStreamSessionEventTracker 内
/**
 推流周期上报日志间隔，默认为5s
 */
@property (nonatomic, assign) NSInteger streamLogTimeInterval;

/**
 上报log 日志回调接口
 */
@property (nonatomic, copy) void(^streamLogCallback)(NSDictionary *log);

#pragma mark - Reconnect
/**
 是否开启自动重连，默认开启
 */
@property (nonatomic, assign) BOOL shouldAutoReconnect;

/**
 重连次数，默认 9 次
 */
@property (nonatomic, assign) NSInteger reconnectCount DEPRECATED_MSG_ATTRIBUTE("Use -maxReconnectCount instead");;

/**
 最大重连次数，默认 9 次
 */
@property (nonatomic, assign) NSInteger maxReconnectCount;

/**
 重连间隔，默认 1s
 */
@property (nonatomic, assign) NSInteger reconnectTimeInterval;

/**
 编码器重置次数，只读
 */
@property (nonatomic, assign, readonly) NSInteger videoEncoderCreateCount;

#pragma mark - Track
/**
 default is 0
 */
@property (nonatomic, assign) NSInteger mainVideoTrackId;

/**
 default is 0
 */
@property (nonatomic, assign) NSInteger mainAudioTrackId;

/**
 获取推流SDK版本
 
 @return SDK版本
 */
+ (NSString *)getSdkVersion;
+ (BOOL)checkH265EncoderListByDeviceType;

/**
 采集的音频数据回调，请避免耗时操作
 */
@property (nonatomic, copy) void(^didCapturedAudioBufferList)(void *mData, UInt32 inNumberFrames, void *processedData, void *headphonesMonitoringData);
@property (nonatomic, copy) void(^didCapturedAudioBufferList_withBGMPlayer)(void *ioData, UInt32 mDataSize, UInt32 inNumberFrames, void *processedData, void *headphonesMonitoringData);
/**
获取音频信息使用AudioDevcie播放
 */
- (void)setGetAudioCallback:(void (^)(void * _Nonnull buffer, int bufferSize, int frames, int bytesPerSample, int channels, int sampleRate))getAudioCallback;

/**
 实例化 LiveStreamSession 对象

 @param config 推流配置
 @return 推流实例
 */
- (instancetype)initWithConfig:(LiveStreamConfiguration *)config;

/**
重新推流，更新参数配置
*/
- (void)pushRestartUpdateParams;

/**
live_core_end 事件获取卡顿信息
*/
-(NSDictionary *)getLiveCoreEndLog;

/**
获取最后发送的视频时间戳(纳秒)
 */
- (int64_t) getLatestVideoPts;

/**
获取网络等级
*/
- (NSInteger)getLivecoreNetworkQuality;
- (NSInteger)getLivecoreNetworkQualityForNetInfo:(int)maxBitrate defaultBitrate:(int)defaultBitrate;
/**
 开始推流，会读取configuration中的rtmpUrl进行推流
 */
- (void)start;

/**
 根据设置的rtmpURL推流,并更新configuration中的rtmpUrl
 @param rtmpURL 推流地址
 */
- (void)startStreamWithURL:(NSString *)rtmpURL;

/**
 停止推流，并释放推流对象
 */
- (void)stop;

/*
 通过SEI发生app附加信息，调用后，跟随之后的sei发送，主要用于连麦混流布局信息的传递。
 sei 载荷类型100，内容类似 {"ts":1502857493753,"source":"TTLiveSDK_iOS”,"app_data":XXX}，ts：为时间戳，毫秒；source：字符串，来源。app_data 存储appData
 @param key 添加的key
 @param value 添加的value：支持类型NSNumber（int、double、bool）、NSString、NSDictionary（json），有类型检查，按需设置； 如果value为 nil，则从sei信息中移出，之后不会再发送
 @param repeatTimes  <0 表示重复发送无限次，直到从sei信息中移出。>0时sendTimes值是多少就发送多少次。=0时，认为是不重复发送，因此只发送1次。
 @param keyFrameOnly 是否只在关键帧前发送
 @param allowsCovered 是否允许被覆盖
 @param timeGap sei 发送时间间隔 单位：ms
 */
- (int)sendSEIMsgWithKey:(NSString *)key
                   value:(NSObject *)value
             repeatTimes:(NSInteger)sendTimes
            keyFrameOnly:(BOOL)keyFrameOnly
           allowsCovered:(BOOL)allowsCovered
                 timeGap:(int)timeGap;

/*
 通过SEI发生app附加信息，调用后，跟随之后的sei发送，主要用于连麦混流布局信息的传递。仅在关键帧前发送。
  sei 载荷类型100，内容类似 {"ts":1502857493753,"source":"TTLiveSDK_iOS”,"app_data":XXX}，ts：为时间戳，毫秒；source：字符串，来源。app_data 存储appData
 @param key 添加的key
 @param value 添加的value：支持类型NSNumber（int、double、bool）、NSString、NSDictionary（json），有类型检查，按需设置； 如果key为 nil，则从sei信息中移出，之后不会再发送
 @param repeatTimes  <0 表示重复发送无限次，直到从sei信息中移出。>0时sendTimes值是多少就发送多少次。=0时，认为是不重复发送，因此只发送1次。
 */
- (int)sendSEIMsgWithKey:(NSString *)key
                   value:(NSObject *)value
             repeatTimes:(NSInteger)sendTimes;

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
- (int)sendSEIMsgWithKey:(NSString *)key
                   value:(NSObject *)value
             repeatTimes:(NSInteger)sendTimes
            keyFrameOnly:(BOOL)keyFrameOnly
           allowsCovered:(BOOL)allowsCovered
                 timeGap:(int)timeGap
                 seiFlag:(int)seiFlag;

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
- (int)sendSEIMsgWithKey:(NSString *)key
                   value:(NSObject *)value
             repeatTimes:(NSInteger)sendTimes
            keyFrameOnly:(BOOL)keyFrameOnly
           allowsCovered:(BOOL)allowsCovered
                 timeGap:(int)timeGap
                 seiFlag:(int)seiFlag
                     pts:(CMTime)pts;

- (void)addUserMetaData:(NSString *)key value:(NSString *)value flag:(int)flag;

/**
 输入视频数据 (main track)

 @param pixelBufferRef 图像数据，默认无旋转
 @param pts 时间戳(CMTime)
 */
- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
              andCMTime:(CMTime)pts;
/**
 输入视频数据 (main track)

 @param pixelBufferRef 图像数据，默认无旋转
 @param pts 时间戳(CMTime)
 @note 与pushVideoBuffer相比，内部不会去判断前后台状态
 */
- (void)pushVideoBufferV2:(CVPixelBufferRef)pixelBufferRef andCMTime:(CMTime)pts;

/**
 输入视频数据 (main track)

 @param pixelBufferRef 图像数据，默认无旋转
 @param pts 时间戳(CMTime)
 @param rotation 旋转角度
 @note 与pushVideoBuffer相比，内部不会去判断前后台状态
 */
- (void)pushVideoBufferV2:(CVPixelBufferRef)pixelBufferRef andCMTime:(CMTime)pts rotation:(int)rotation;

/**
 输入视频数据 (main track)，可设置旋转角度
 
 @param pixelBufferRef 图像数据
 @param pts 时间戳(CMTime)
 @param rotation 角度(0、90、180 etc)
 */
- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
              andCMTime:(CMTime)pts
               rotation:(int)rotation;

/**
 输入视频数据及纹理id (main track)
 
 @param pixelBufferRef 图像数据
 @param pts 时间戳(CMTime)
 */
- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
                texture:(int32_t)textureId
              andCMTime:(CMTime)pts;

/**
 输入视频数据及纹理id (main track)，可设置旋转角度
 
 @param pixelBufferRef 图像数据
 @param pts 时间戳(CMTime)
 @param rotation 角度(0、90、180 etc)
 */
- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
                texture:(int32_t)textureId
              andCMTime:(CMTime)pts
               rotation:(int)rotation;

/**
 输入视频数据到对应 track
 
 @param tid 用于标志track的唯一标志符
 @param timestamp_ns （非 main track 可以输入0）
 @param rotation 角度(0、90、180 etc)
 */
- (void)pushVideoDataWithTrackId:(NSUInteger)tid
                       timestamp:(int64_t)timestamp_ns
                         yBuffer:(void *)yBuffer yStride:(int)yStride
                         uBuffer:(void *)uBuffer uStride:(int)uStride
                         vBuffer:(void *)vBuffer vStride:(int)vStride
                           width:(int)width
                          height:(int)height
                        rotation:(int)rotation;

/**
 输入视频数据到对应的 track
 
 @param buffer CVPixelBufferRef
 @param textureId 纹理id
 @param pts 时间戳(非 main track 可输入kCMTimeZero)
 @param tid 用于标志track的唯一标志符
 */
- (void)pushVideoBuffer:(CVPixelBufferRef)buffer
                texture:(int32_t)textureId
              andCMTime:(CMTime)pts
                trackId:(NSUInteger)tid;

/**
 刷新上一个视频帧
 
 @param pts 时间戳
 */
- (void)flushLastImageBufferWithTime:(CMTime)pts;

/**
 输入音频数据

 @param data 音频数据
 @param inNumberFrames 音频帧数量
 @param bytesPerSample 采样的字节数
 @param audioChannelCount 声道数
 @param sampleRate 采样率(例如：44100Hz)
 @param timestamp_us 时间戳(微秒)
 */
- (void)pushAudioBuffer:(uint8_t *)data
      andInNumberFrames:(int)inNumberFrames
      andBytesPerSample:(int)bytesPerSample
    andNumberOfChannels:(int)audioChannelCount
          andSampleRate:(int)sampleRate
         andTimestampUs:(int64_t)timestamp_us;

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
 @param inNumberFrames frames数
 @param pts_us 时间戳 us
 @param trackId 用于标志音频track的唯一标志符
 */
- (void)pushAudioBuffer:(uint8_t *)data
             andDataLen:(size_t)size
      andInNumberFrames:(int)inNumberFrames
              timestamp:(int64_t)pts_us
                trackId:(int)trackId;

/**
输入音频数据到对应的 track，录屏直播专用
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
输入编码压缩后的数据，录屏直播专用
@param data 视频压缩后的数据
@param timestamp_us 时间戳pts
@param dts 时间戳dts
@param videoFrameType 帧类型, 1: IDR帧  2:SPSPPS帧  3:B帧  4:P帧
*/
- (void)pushEncodedData:(uint8_t *)data size:(int)size timestamp:(int64_t)timestamp_us dts:(int64_t)dts videoFrameType:(int)videoFrameType;
/**
用于录屏直播调整编码码率
@param bitrate 编码码率bps
*/
@property (nonatomic, copy) void(^updateEncodeBitrateCallback)(int bitrate);

- (void)setSeiCurrentShiftDiffTime:(int64_t)timeMs;

- (EAGLContext *)getEAGLContext;

#pragma - mark DNSNodeSort
/**
 需要更新优选节点列表
 */
@property (nonatomic, copy) NSDictionary *(^shouldUpdateOptimumIPAddress)(NSString *host);
/**
 策略SDK根据参数来执行命令
 */
@property (nonatomic, copy) NSDictionary *(^excuteWithCommandAndUserInfo)(NSString *command, NSDictionary *userInfo);
#pragma - Status
/**
 LiveStreamSession 是否为 running 推流状态(链接中/推流中)

 @return session 的状态
 */
- (BOOL)isRunning;

/**
 查找对应的推流信息

 @param name 键的名字，参考 LiveStreamInfoKeys
 @return 对应键名的InfoValue, 具体返回值请参考 LiveStreamInfoKeys
 */
- (id)getStreamInfoForKey:(NSString *)name;

- (long)getTimestampForKey:(NSInteger)key;

/**
 获取实时统计信息
 
 @discussion
         外部定时调用查看推流信息，会有额外CPU占用，只做DEBUG使用
 
 @return 推流统计数据
 */
- (NSDictionary *)getStatistics;

//返回ObjVideoTrackSource的帧率，也就是上报的"preview_fps"
- (double)getVideoSourceFps;

// 当前直播累计发送成功的音频字节数（bytes），NSNumber 为 long long 类型
- (NSNumber *)getAudioBytesSent;

// 当前直播累计发送成功的视频字节数（bytes），NSNumber 为 long long 类型
- (NSNumber *)getVideoBytesSent;

#pragma mark - StreamMixer
@property (nonatomic, assign) BOOL enableAudioMixing;//是否支持多路音频混合处理,默认NO
@property (nonatomic, assign) BOOL enableVideoMixing;//是否支持多路视频帧混合处理,默认NO

- (void)addAudioSource:(LiveStreamLinkInfo *)linkInfo;

- (void)addVideoSource:(LiveStreamLinkInfo *)linkInfo;

// 需要再updateLinkInfo之前设置，否则会有一两帧布局异常
- (void)setMixerOutputSize:(CGSize)size;

- (void)removeAudioSource:(NSString *)uid;

- (void)removeVideoSource:(NSString *)uid;

// 0: audio 1: video
- (LSStreamMediaSource *)getSourceWithUID:(NSString *)uid streamType:(int)type;

- (LSStreamAudioSource *)getOriginAudioSource;
- (void)updateLinkInfo:(LSStreamMediaSource *)source;

/**
 !!! 该接口在推流运行状态下进行参数修改，谨慎使用
 具体字段见 LSStreamingParameterKey (LiveStreamDefines.h)
*/
- (void)updateTransportParamter:(NSString *)key value:(NSNumber *)value;

- (void)updateTransportParams:(NSDictionary *_Nullable)parmas;

- (void)requestIDRFrame;

- (void)updateAudioDeviceWithCapture:(LiveStreamCapture *_Nonnull)capture;

- (void)setupAlgorithmInfoListener:(NSInteger)interval;

- (AudioSource *)streamAudioSource;

//检查是否需要降低/恢复推流帧率
- (int)checkFpsFallback:(BOOL)fallback;
@end

@protocol LiveStreamSessionProtocol <NSObject>
//@optional
//- (void)streamSessionSetupReady;

@required
- (void)streamSession:(LiveStreamSession *_Nonnull)session onStatusChanged:(LiveStreamSessionState)state;

///
/// @param session 推流的Session
/// @param errorType  错误类型
/// @param error 错误码
/// @param msg 错误描述
- (void)streamSession:(LiveStreamSession *_Nonnull)session errorType:(LiveStreamErrorType)errorType onError:(LiveStreamErrorCode)error errorMessage:(NSString *_Nonnull)msg;

@end

@protocol LiveStreamSessionAudioProtocol <NSObject>

- (void)streamSession:(LiveStreamSession *_Nonnull)session
        pullAudioData:(void *_Nonnull)ioData
       earMonitorData:(void *_Nullable)earMonitingData
                 size:(UInt32)mDataSize
            timeStamp:(const int64_t)timeStamp
      mNumberChannels:(int)mNumberChannels
       numberOfFrames:(int)inNumberFrames
              admType:(LSAdmType)admType;

- (void)streamSession:(LiveStreamSession *_Nonnull)session
  pushPlayerAudioData:(AudioBufferList *)ioData
               frames:(int)frames
       bytesPerSample:(int)bytesPerSample
             channels:(int)channels
           sampleRate:(int)sampleRate;

@end

@interface LiveStreamSession (Audio)

- (void)setupAudioCaptureWithConfig:(LiveAudioConfiguration *_Nullable)config;

- (void)startAudioCapture;

- (void)stopAudioCapture;

- (void)startFakeAudioCapture;

- (void)stopFakeAudioCapture;

- (void)audioCaptureInterrupted:(BOOL)bInterrupt;

- (void)audioPlayerInterrupted:(BOOL)bInterrupt;

+ (NSString*)getVideoFrameElapse;

#pragma mark - set
- (void)setEnableAudioCaptureInBackground:(BOOL)enable;

- (void)setEnableSpeaker:(BOOL)enable;

- (void)setEnableNoiseSuppression:(BOOL)enable param:(float)param;

- (void)setEnableAudioLoudNorm:(BOOL)enable param:(float)param;

- (void)setEnableOutAudioLoudNorm:(BOOL)enable param:(NSDictionary *)loudNormParam;

- (void)setHeadphonesMonitoringEnabled:(BOOL)headphonesMonitoringEnabled;

- (void)setEchoCancellationEnabled:(BOOL)echoCancellationEnabled;

- (void)setEnablePlayer:(BOOL)enable;

- (void)setEnableAudioLowLatency:(BOOL)enable ioBufferDuration:(float)ioBufferDuration;

#pragma mark - get
- (BOOL)isMicRunning;

- (BOOL)isFakeAudioCaptureRunning;

- (BOOL)isHeadphonesMonitoringEnabled;

- (BOOL)isEchoCancellationEnabled;

- (BOOL)isRouteToSpeaker;

- (AudioStreamBasicDescription)audioStreamBasicDescription;

- (float)getAudioStreamVolumeDb;

@end

@interface LiveStreamSession (Debug)
/**
 设置debug等级 （默认为LiveStreamLogLevelInfo）
 */
- (void)setLogLevel:(LiveStreamLogLevel)level;

/**
 设置total rtmpk 模式

 @param enable 默认为NO
 */
- (void)setOnlyRTMPKMode:(BOOL)enable;

/**
 是否开启SEi相关日志（可能出现较大日志量），默认不开启。
 */
- (void)setSEILogEnabled:(BOOL)SEILogEnabled;

@end
