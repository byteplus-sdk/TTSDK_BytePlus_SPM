//
//  LiveCore+Capture.h
//  Pods
//
//  Created by 赵凯 on 2019/8/20.
//

#import "CommonMacros.h"
#import "LiveCore.h"
#import "LiveCoreCamera.h"
#import "LiveAudioConfiguration.h"
#ifdef LIVE_ENABLE_VIDEO_EFFECT
#import "LSBachContourInfoModel.h"
#endif 

@protocol LiveCoreCaptureDelegate <NSObject>

@optional

/// 音频采集的事件回调
/// @param type 见 @b LSLiveAudioCaptureEventType     在LiveStreamDefines.h
- (void) onAudioCaptureEvent:(LSLiveAudioCaptureEventType)type;

- (void)audioCatcherOnData:(NSString *)fileName startTimeMs:(long)startTimeMs durationTimeMs:(long)durationTimeMs outSampleHz:(int)outSampleHz outChannel:(int)outChannel format:(LiveStreamAudioCatchFormatType)format;

- (void)audioCatcherOnError:(int)errorCode message:(NSString *)message;

- (void)audioCatcherOnComplete;

/// 视频提亮算法事件回调
/// @param code: 0 提亮算法关闭，1 提亮算法开启
/// @param message: json格式的其他信息。示例：{"cost_time": 0.011, "bright_before": 6.23, "bright_after": 11.98}
- (void)onVideoBrightenStatusChange:(int)code message:(NSString*)message;

@end

@class LiveStreamCapture;

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, LCPreviewMode) {
    LCPreviewMode_Normal = 0,
    LCPreviewMode_GameInteract,
    LCPreviewMode_Gaming,
    LCPreviewMode_CameraGaming,
};

typedef NS_ENUM(NSInteger, LiveCoreCaptureMode) {
    LiveCoreCaptureModeAudioAndVideo  = 0, // 音频 + 视频
    LiveCoreCaptureModeAudioOnly      = 1, // 纯音频推流
    LiveCoreCaptureModeVideoOnly      = 2, // 纯视频推流(静音)
    LiveCoreCaptureModeANDDarkFrame  = 3, //音频 + 黑帧 （用于音频直播）
};

#ifndef LIVE_STREAM_DECLARE_TC_CODE_BLOCK
typedef NS_ENUM(NSInteger, LiveCoreContourSEIDataFormat) {
    LiveCoreContourSEIDataFormatString = 0, // 字符串格式传送轮廓SEI
    LiveCoreContourSEIDataFormatBinary = 1  // 二进制格式传送轮廓SEI
};
#endif //LIVE_STREAM_DECLARE_TC_CODE_BLOCK


typedef void(^FetchEffectDetectResultCallback)(int result);

@interface LiveCore (Capture)

@property (nonatomic, strong) UIView *previewView;
/**
 camera 对象，提供摄像头参数调节及能力开关接口，见 LiveCoreCamera.h
 */
@property (nonatomic, strong) LiveCoreCamera *camera;
/**
    控制采集数据，默认是LiveCoreStreamModeAudioAndVideo，语音直播、电台连麦需要设置LiveCoreStreamModeANDDarkFrame模式
*/
@property (nonatomic, assign) LiveCoreCaptureMode captureMode;

/**
 处理后的数据回调
 */
@property (nonatomic, copy) void(^videoProcessingCallback)(CVPixelBufferRef buffer, CMTime pts);

/**
 原始数据回调
 */
@property (nonatomic, copy) void(^didCapturedVideoFrame)(CVPixelBufferRef buffer, CMTime pts);

@property (nonatomic, weak) id<LiveCoreCaptureDelegate> captureDelegate;

#pragma mark - Video
/**
    外部创建capture，创建完之后，所有权需要交给LiveCore
    如果不创建，调用resetPreviewOn 会检查内部创建
 */
-(void)setLiveCapture:(LiveStreamCapture *)capture;

/**
    获取captue 实例
 */
- (LiveStreamCapture *)liveCapture;

/**
 开启内部视频采集
 */
- (void)startVideoCapture;
- (void)startVideoCapture:(AVCaptureSessionPreset)sessionPreset;
- (void)startVideoCapture:(AVCaptureSessionPreset)sessionPreset withStateDelegate:(nullable id<LCCameraStateDelegate>)delegate;

- (void)setEnableCalculateAudioLoudness:(BOOL)enable;

- (void)setEnableAudioMonitor:(BOOL)enable timefreq:(int)time_freq_in_ms;

- (void)setAudioMonitorDelegate:(id<LiveCoreAudioDeviceMonitorDelegate>) delegate;
/**
 关闭内部采集/视频数据输入
 */
- (void)stopVideoCapture;

/**
 重置预览窗口
 
 @param view 承载预览窗口的父控件
 */
- (void)resetPreviewOn:(UIView *)view;

/// 设置预览模式
/// @param mode 预览模式
- (void)setPreviewMode:(LCPreviewMode)mode;

/**
 * 设置本地预览镜像
 * @param bMirror 是否开启本地预览镜像
 */
- (void)setPreviewMirror:(BOOL)bMirror;

/// 目前只针对性能瓶颈的特殊场景开启，开启后业务需要针对单view进行适配，未适配的业务场景不要开启
/// @param enable 开启 or 关闭
- (void)enableSingleView:(BOOL)enable;

/// 获取是否开启了单view状态
- (BOOL)fetchSingleViewStatus;

/// 设置单view下的视图裁剪区域，仅用作单view场景
/// @param region 视图裁剪区域 注意：如果调用该接口，表示业务接管单view的显示区域，不调用该接口则由LiveCore计算控制，可能会cover不了业务所有的布局形式
- (void)setSingleViewCropRegion:(CGRect)region;
/**
 外部输入图像数据接口
 
 @discussion
 默认为mainTrack，开启内部视频采集该接口将不生效
 
 @param pixelBufferRef 图像数据
 @param pts 时间戳
 */
- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
              andCMTime:(CMTime)pts;

#if !defined(LIVE_STREAM_DECLARE_TC_CODE_BLOCK) && defined(LIVE_ENABLE_VIDEO_EFFECT)

#pragma mark - Effect Bach

/**
 开启effect bach 算法 (人体轮廓识别)，指定数据在SEI的格式
  
 @paramalgorithmConfig 算法参数
 @param format SEI格式 (LiveCoreContourSEIDataFormat)
 */
- (BOOL)startEffectBachAlgorithmWithConfig:(NSString *)algorithmConfig seiFormat:(LiveCoreContourSEIDataFormat)format;

/// 开启effect bach 算法 (人体轮廓识别)，轮廓SEI数据格式默认 字符串格式
/// @param algorithmConfig 算法参数
- (BOOL)startEffectBachAlgorithmWithConfig:(NSString *)algorithmConfig;

/// 关闭effect bach 算法 (人体轮廓识别)
- (BOOL)stopEffectBachAlgorithm;

/// 设置effect bach 算法开关和计算的帧间隔
- (void)setEffectBachAlgorithmEnable:(BOOL)enable threshold:(NSInteger)value;

/// (主播端) 获取本地主播人像切割回调
- (void)setContourDataCallBack:(void(^)(contour_info_st_t *uncompressContourData)) contourDataBlock;

- (void)setContourModelCallBack:(void(^)(LSBachContourInfoModel *contourModel)) contourDataBlock;

#endif

#ifdef LIVE_ENABLE_VIDEO_EFFECT
/// (看播端) 解析流收到的 SEI -> 轮廓数据
- (contour_info_st_t *)bachContourInfoUncompressWithString:(NSString *)seiString;
- (LSBachContourInfoModel *)bachContourInfoAndExtraDataUncompressWithString:(NSString *)seiString;
/// (看播端) 解析流收到的 SEI -> 轮廓数据 [二进制格式]
- (contour_info_st_t *)bachContourInfoUncompressWithData:(NSData *)extraData;
- (LSBachContourInfoModel *)bachContourInfoAndExtraDataUncompressWithData:(NSData *)extraData;
#endif

#pragma mark - Audio main
- (void)setupAudioCaptureWithConfig:(LiveAudioConfiguration *)config;
/**
 开启内部音频采集
 */
- (void)startAudioCapture;
- (NSError*)startAudioCaptureWithCert:(id)cert;

/**
 关闭内部音频采集
*/
- (void)stopAudioCapture;
- (NSError*)stopAudioCaptureWithCert:(id)cert;

- (void)startFakeAudioCapture;

- (void)stopFakeAudioCapture;

- (void)audioCaptureInterrupted:(BOOL)bInterrupt;
- (NSError*)audioCaptureInterrupted:(BOOL)bInterrupt withCert:(id)cert;

- (BOOL)isMicOccupiedSilenced;

- (void)audioPlayerInterrupted:(BOOL)bInterrupt;

#pragma mark - Audio set
- (void)setEnableAudioCaptureInBackground:(BOOL)enable;

- (void)setEnableSpeaker:(BOOL)enable;

- (void)setEnableNoiseSuppression:(BOOL)enable param:(float)param;


/// 设置音频降噪，包含降噪算法类型，是否启用，降噪参数，以及模型的地址
/// @param type @b LSLiveAudioAlgorithmType 枚举类型
/// @param enable ? 启用 : 禁用降噪。
/// @param param 降噪参数。不同的降噪算法参数范围是不一样的，具体可以看 @b LSLiveAudioAlgorithmType
/// @param url 算法资源文件的路径。对于不需要该路径的降噪算法可以传空
- (void)setEnableNoiseSuppressionWithType:(LSLiveAudioAlgorithmType)type enable:(BOOL)enable param:(float)param resourceUrl:(NSString * _Nullable)url;

- (void)setEnableExternalSoundCard:(BOOL)enable;

- (void)setAudioRecordCallback:(void (^) (void *data, int numberOfFrames, int channels, int64_t pts, LCAudioCallbackType type)) callback;
- (void)setVideoRecordCallback:(void (^) (CVPixelBufferRef pixelBuffer, CMTime pts)) callback;

- (void)setEnableAudioLoudNorm:(BOOL)enable param:(float)param;

- (void)setDiagnosisModelPath:(NSString *)modelPath;

- (void) setSoftAECModelPath:(NSString * _Nullable)modelpath;
- (void)setAECType:(int)type;
- (int)getAECType;
- (void)setEnableSoftAec:(BOOL)enable;
- (bool)isEnableSoftAec;
- (void)setEnableAecOnHeadsetMode:(BOOL)enable;
- (BOOL)isEnableAecOnHeadsetMode;
- (void)setEnableAutoMediaVolOnSWAEC;
- (void)setHeadphonesMonitoringEnabled:(BOOL)headphonesMonitoringEnabled;
- (void)setEnableMediaVolOnSWAec:(BOOL)enable;
- (void)setEnableAgc:(BOOL)enable;
- (void)setEchoCancellationEnabled:(BOOL)echoCancellationEnabled;
- (NSError*)setEchoCancellationEnabled:(BOOL)enable withCert:(id)cert;

- (void)setEnablePlayer:(BOOL)enable;

- (void)setEnableAutoResumeAudioCaptureOnAppActive:(BOOL) autoResumeCapture;
/**
 在回到前台时是否自动开始视频采集
 */
- (void)setAutoResumeVideoCaptureOnAppActive:(BOOL)autoResume;

- (void)setEnableAudioCaptureRespondToAppStatus:(BOOL)enabled;

- (void)setEnableAudioLowLatency:(BOOL)enable ioBufferDuration:(float)ioBufferDuration;

- (void)setEnablePlayoutEcho:(BOOL)enable;

- (void)resetCheckAudioIOPipelineInterval:(double)interval;

#pragma mark - Audio get
- (BOOL)isMicRunning;

- (BOOL)isFakeAudioCaptureRunning;

- (BOOL)isHeadphonesMonitoringEnabled;

- (BOOL)isEchoCancellationEnabled;

- (BOOL)isRouteToSpeaker;

- (BOOL)isAudioCaptureInterrupted;

/**
 获取当前音频格式
 */
- (AudioStreamBasicDescription)audioStreamBasicDescription;

- (NSDictionary *)getAudioQosInfo;

- (int64_t)getLatestAudioPts;

- (int)getAudioRmsInCaptureTime;

#ifndef LIVE_STREAM_DECLARE_TC_CODE_BLOCK
#pragma mark - Recognize
/// 开启/关闭语音识别
- (void)startSpeechRecognizing;
- (void)stopSpeechRecognizing;
- (BOOL)isSpeechRecognizing;
#endif //LIVE_STREAM_DECLARE_TC_CODE_BLOCK

/// 最近输入原始帧回调
- (void)setInputFrameCallback:(nullable void (^)(CVPixelBufferRef pixelBuffer))callback;
/// 最近effect处理帧回调
- (void)setEffectFrameCallback:(nullable void (^)(CVPixelBufferRef pixelBuffer))callback;

/// The lastest input frame callback. Should be called after first frame processed.
/// @param rect Each number should be ranged from [0.0 - 1.0]
/// @param originSize should be a exact resolution.
/// @param croppedInputFrameCallback Pass nil immediately if you wanna disable it to avoid extra cost.
/// @return If NO, check: 1. Whether the streaming has been started. 2. Whether your parameter \b rect is valid.
- (BOOL)setCroppedInputFrameCallbackWithRect:(CGRect)rect originSize:(CGSize)originSize callback:(nullable void (^)(CVPixelBufferRef _Nonnull))croppedInputFrameCallback;

/// The lastest input frame callback. Should be called after first frame processed.
/// @param rect Each number should be ranged from [0.0 - 1.0]
/// @param originSize should be a exact resolution.
/// @param croppedEffectFrameCallback Pass nil immediately if you wanna disable it to avoid extra cost.
/// @return If NO, check: 1. Whether the streaming has been started. 2. Whether your parameter \b rect is valid. 3. Whether an effect has been applied.
- (BOOL)setCroppedEffectFrameCallbackWithRect:(CGRect)rect originSize:(CGSize)originSize callback:(nullable void (^)(CVPixelBufferRef _Nonnull))croppedEffectFrameCallback;

/// Get the CVPixelBufferRef data of the current frame of the capture module
/// @param effected Whether through the Effect module
- (CVPixelBufferRef)getPixelBufferWithIsEffected:(BOOL)effected DEPRECATED_MSG_ATTRIBUTE("use setInputFrameCallback && setEffectFrameCallback instead");

/// Get the Jpeg data of the current frame  of the capture module
/// @param effected Whether through the Effect module
- (NSData *)getJpegDataWithIsEffected:(BOOL)effected compressionRatio:(CGFloat)ratio DEPRECATED_MSG_ATTRIBUTE("use setInputFrameCallback && setInputFrameCallback instead");

#pragma mark - dump
- (void)configureAudioCatcher:(NSString *)path durationMs:(long)durationMs format:(LiveStreamAudioCatchFormatType)format isPeriodCatch:(bool)periodCatch totalDurationMsOnPeriodCatch:(long)totalDurationMsOnPeriodCatch outSampleHz:(int)outSampleHz outChannel:(int)outChannel;

/// Start Raw Audio Dump. Should be called after @b configureAudioCatcher and @b captureDelegate should be set.
- (void)startAudioCatcher;

- (void)stopAudioCatcher;

#pragma mark - Effect AB Info Set and Get

/// 给Effect SDK 设置业务license 注意：该接口调用时机需要在 -(void)setLiveCapture:(LiveStreamCapture *)capture;调用后
/// @param license  场景 如：live 、XS 等
- (void)setEffectABLicense:(NSString *_Nonnull)license;

- (void)setEffectABInfo:(NSString *)abInfo;

/// 设置场景对应的所有AB信息
/// @param abInfo AB信息，数据按照规范传递，如果未按照规范的结构，info可能会解析失败
/// @param license  场景 如：live 、XS 等
+ (void)setEffectABInfo:(NSString *)abInfo withLicense:(NSString *)license;

/// 根据license获取Effect关心的AB字段信息
/// @param license 业务license，如：live 、XS 等
/// @return 类型Json String  返回Effect关心的AB字段信息
+ (NSString *)getEffectABInfoWithLicense:(NSString *)license;

/// 算法过滤调用接口
/// @param image 决策图片
/// @param algorithmType 算法类型
/// @param isLastPhone 是否是最后一张
/// @param callback 返回Effect对图片决策回调
- (void)fetchEffectDetectPhotoContentWithImage:(UIImage *)image algorithmType:(NSString *) algorithmType isLastPhone:(BOOL)isLastPhone callback:(FetchEffectDetectResultCallback)callback;

/// 照片选中，传入Effect
/// @param image 图片
/// @param algorithmType 算法类型
- (void)setEffectRenderCacheTextureWithImage:(UIImage *)image algorithmType:(NSString *) algorithmType;

- (LSLiveEffectImage)getEffectCapturedImagewithKey:(NSString *)key;

- (void)releaseEffectCapturedImage:(LSLiveEffectImage)image;

- (void)enableAudioPushStream :(BOOL)enable;

@end

NS_ASSUME_NONNULL_END
