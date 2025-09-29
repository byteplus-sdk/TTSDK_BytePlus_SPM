//
//  LiveStreamCapture.h
//  LiveStreamFramework
//
//  Created by KeeeeC on 2019/4/18.
//
#import "CommonMacros.h"
#import <UIKit/UIKit.h>
#import <AVFoundation/AVFoundation.h>
#import "LiveStreamDefines.h"
#import "LiveStreamEffectDefines.h"
#import "LSEffectTrackHandleProtocol.h"

/// 预览视图渲染模式。
FOUNDATION_EXTERN NSString * const kLiveStreamCapturePreviewConfigurationRenderingMode;
/// 鱼眼模式渲染参数。
FOUNDATION_EXTERN NSString * const kLiveStreamCapturePreviewConfigurationFisheyeParameters;

/**
 Values for kLiveStreamCapturePreviewConfigurationRenderingMode
 */
FOUNDATION_EXTERN NSString * const kLiveStreamCaptureRenderingModeDefault;
FOUNDATION_EXTERN NSString * const kLiveStreamCaptureRenderingModePanorama;
FOUNDATION_EXTERN NSString * const kLiveStreamCaptureRenderingModeFisheye;

@class LiveStreamConfiguration;
@class LSGLFramebuffer;

typedef void(^FetchEffectDetectResultCallback)(int result);

typedef NS_ENUM(NSInteger, LSMovieVideoScaleMode) {
    LSMovieVideoScaleFit        = 0,
    LSMovieVideoScaleAspectFill = 1,
    LSMovieVideoScaleFill       = 2,
};

@protocol LiveStreamAudioCatchDelegate <NSObject>

- (void)audioCatchOnData:(NSString *)fileName startTimeMs:(long)startTimeMs durationTimeMs:(long)durationTimeMs outSampleHz:(int)outSampleHz outChannel:(int)outChannel format:(LiveStreamAudioCatchFormatType)format;

- (void)audioCatchOnError:(int)errorCode message:(NSString *)message;

- (void)audioCatchOnComplete;

@end

/// LiveStreamCapture通用事件/错误回调
@protocol LiveStreamCaptureDelegate <NSObject>
@optional
- (void)onCaptureEvent:(int)type code2:(int)code message:(NSString*)message;
- (void)onCaptureError:(int)type code2:(int)code message:(NSString*)message;
@end

/// LiveStreamCapture effect 相关回调
@protocol LiveStreamCaptureEffectDelegate <NSObject>
@optional
- (void)needAddMonitoringLinkMicAudioData; // 需要监听推到对端的连麦声
- (void)needRemoveMonitoringLinkMicAudioData; // 不再需要监听推到对端的连麦声
@end

NS_ASSUME_NONNULL_BEGIN
@class LSLiveAlgorithmResultData;
@class LiveStreamSession;
@class LiveStreamRenderSink;

/// LiveStreamCapture 辅助流，后续辅助流相关的都收敛到 LiveStreamAudioCapture 更合适一些
@protocol LiveStreamCaptureAudioAuxDelegate <NSObject>

- (LiveStreamRenderSink *)byteAudioAuxRenderSink;

@end

@interface LiveStreamCaptureConfig : NSObject
#pragma mark -  Camera Config
@property (nonatomic, assign) BOOL useExternalCamera;

#pragma mark -  Render or Preview Config
typedef NS_ENUM(NSInteger, LiveStreamPreviewMode) {
    LiveStreamPreviewMode_LIVE = 0,
    LiveStreamPreviewMode_PK = 1,
    LiveStreamPreviewMode_GAME = 2
};
@property (nonatomic, assign) LiveStreamPreviewMode mode;// 采集预览模式
@property (nonatomic, assign) BOOL useES3;
@property (nonatomic, assign) BOOL fixES3Issue; //全量后可去掉
/**
 canvas's background color. Default is dark(#000000)
 */
@property (nonatomic, copy) NSString *backgroundColorOfCanvas;

#pragma mark -  Effect Config
@property (nonatomic, assign) BOOL useNewEffectLabAPI;

/**
 使用新的接口回调来实现
 */
#pragma mark -  Effect Config
@property (nonatomic, assign) BOOL usingNewEffectMsgRegister;
/**
 特效处理环节是否使用 bef_effect_process_texture
 默认为 NO，会使用 云渲染 相关的 bef_effect_process_texture_with_native_buffer
 */
@property (nonatomic, assign) BOOL useEffectProcessRawTextureAPI;
/**
 是否每帧特效处理前都更新 bef_effect_set_width_height
 默认为 NO，走老的 size 有变化多处更新的策略
 */
@property(nonatomic, assign) BOOL useEffectSetWidthHeightV2;
/// 是否启用 effect 多 track 处理能力，如业务依据直播中特效预览的 AB 参数来同步设置该数据
@property (nonatomic, assign) BOOL enableEffectMultiTrack;
@property (nonatomic, assign) BOOL useAmazing;
@property (nonatomic, copy) NSDictionary* neptuneSdkParams;
@property (nonatomic, assign) BOOL forceDetectInFirstThreeFrames;
@property (nonatomic, copy) NSString *effectPlatformConfig;
@property (nonatomic, copy) NSString *effectLicense; //effect 场景属性
@property (nonatomic, copy) NSString *effectCacheDirectory;
/*
 initial livestreamCapture.outputSize while modifying CameraOutputSize.
 */
@property(nonatomic, assign) BOOL initOutputSizeWhileChangingCameraOutputSize;

@property (nonatomic, assign) BOOL enableShaderAlphaSupport;//for tob
@property (nonatomic, copy) NSDictionary *sdkParams;

+ (LiveStreamCaptureConfig *)defaultConfig;
@end

@interface LiveStreamCapture : NSObject
#pragma mark -  LiveStreamCapture Normal
/**
 stopVideoCapture 情况下会释放内部，节省资源
 */
@property (nonatomic, assign) BOOL purgeMemoryIfNeeded;

/**
 端上合流模块，同一路流 get 到相同的帧对象不做处理，解决闪屏问题
 */
@property (nonatomic, assign) BOOL unableMixerWithSameFrameBuffer;

@property (nonatomic, assign) BOOL mixOnClient;

/**
 在一起看时，是否仅播放，默认是NO
 如果设置为YES,那么将不会mix 视频声音给rtc和cdn
 */
@property (nonatomic, assign) BOOL movieInteractOnlyPlay;

@property (nonatomic, assign) BOOL karaokeRunning;

/**
 如需开启LiveGame，需要指定session对象
 */
@property (nonatomic, weak) LiveStreamSession *session;

@property (nonatomic, assign) BOOL enableKTVCamera;

@property (nonatomic, assign) BOOL enablePipelineKTVCamera;

/**
 是否需要播放movie的音频
 */
@property (nonatomic, assign) BOOL needPlayMovieInteractAudio;

/**
 上报log 日志回调接口
 */
@property (nonatomic, copy) void(^logCallback)(NSDictionary *log);

/**
 事件通知
 */
@property (nonatomic, weak) id<LiveStreamCaptureDelegate> commonDelegate;

/**
 辅助流
 */
@property (nonatomic, weak) id<LiveStreamCaptureAudioAuxDelegate> audioAuxDelegate;

/**
 Effect
 */
@property (nonatomic, weak) id<LiveStreamCaptureEffectDelegate> effectDelegate;

#ifndef LIVE_STREAM_DECLARE_TC_CODE_BLOCK
/// 云渲染预连接 - 视频帧只上屏不推流
@property (nonatomic, assign, readonly) BOOL cloudRenderPrelink;
#endif //LIVE_STREAM_DECLARE_TC_CODE_BLOCK

@property (nonatomic, strong) void(^videoRecordCallback)(CVPixelBufferRef pixelBuffer, CMTime pts);

- (instancetype)initWithConfig:(LiveStreamCaptureConfig *)config;
/*
 开始采集/送入数据
 */
- (void)startVideoCapture;

/*
 停止并释放资源
 */
- (void)stopVideoCapture;

- (LiveStreamCaptureConfig *)getCaptureConfig;

- (void)setAudioStreamBasicDescription:(AudioStreamBasicDescription)asbd;

#pragma mark - Camera
/**
 default is 15
 */
@property (nonatomic, assign) NSInteger videoFPS;
/**
 * 送特效前帧率
 */
@property (atomic, assign) double inCapFPS;
/**
 * 过特效后帧率
 */
@property (atomic, assign) double outCapFPS;
/**
 摄像头方向信息
 */
@property (nonatomic, readwrite) AVCaptureDevicePosition cameraPosition;
/**
 摄像头方向信息
 */
@property (nonatomic, copy) int(^getCameraFacingBlock)(void);
/**
 摄像头ISO信息
 */
@property (nonatomic, copy) int(^getCameraISOBlock)(void);

#pragma mark - GL Process & size
@property (nonatomic, assign, readonly) int cameraLayerId; // camera的 layerId 固定为 2

@property (nonatomic, assign) int cameraZOrder; // 可以设置camera的 zOrder，默认为 0
/**
 设置外置输入源 pixel format
 */
@property (nonatomic, assign) OSType inPixelFmt;
/**
  set mixer‘s canvas color
 @param colorString canvas背景颜色，支持格式 "#000000" OR "000000"
 */
- (void)setCanvasColor:(NSString *)colorString;
/**
 外置输入源 图像旋转模式
 LSRotateModeRotateLeft | LSRotateModeRotateRight 会交换 outputSize的宽高
 */
@property (nonatomic, assign) LiveStreamRotateMode inRotateMode;
/**
 设置图形输出大小(默认与输入保持同样大小)
 */
@property (nonatomic, assign) CGSize outputSize;

@property (nonatomic, assign) BOOL renderOnSingleView;

- (EAGLContext *)getGLContext;
/**
 增加输入源
 
 @param rect           绘制区域
 @param layerId    layer 的唯一标识符， Game的 layerId 固定为 1，Camera的 layerId 固定为 2，KaraokeMovie的 layerId 固定为 3
 @param zOrder      显示顺序，先显示 zOrder 值小的，后显示 zOrder 值大的。如果rect重叠，后显示的会覆盖前面渲染的。
 */
- (void)addVideoInput:(CGRect)rect zOrder:(int)zOrder forLayer:(int)layerId;

- (void)addVideoInput:(CGRect)rect
             fillMode:(LSRenderMode)mode
               zOrder:(int)zOrder
             forLayer:(int)layerId
             rotation:(LiveStreamRotateMode)rotate;

- (void)addVideoInput:(CGRect)rect
             fillMode:(LSRenderMode)mode
               zOrder:(int)zOrder
             forLayer:(int)layerId
             rotation:(LiveStreamRotateMode)rotate
                alpha:(CGFloat)alpha;

- (void)updateVideoRect:(CGRect)rect zOrder:(int)zOrder forLayer:(int)layerId animated:(BOOL)animated frames:(int)frames;

- (void)updateVideoRect:(CGRect)rect
                 zOrder:(int)zOrder
               forLayer:(int)layerId
               mode:(LSRenderMode)mode
               animated:(BOOL)animated
                 frames:(int)frames;

- (void)updateVideoRect:(CGRect)rect
                 zOrder:(int)zOrder
               forLayer:(int)layerId
                   mode:(LSRenderMode)mode
               animated:(BOOL)animated
                 frames:(int)frames
                  alpha:(CGFloat)alpha
               useAlpha:(BOOL)useAlpha;
/**
 移除输入源

 @param layerId layer 的唯一标识符
 */
- (void)removeVideoInput:(int)layerId;

/// 移除输入源
/// @param layerId ayer 的唯一标识符
/// note：外部调用，区别于removeVideoInput，暂时由投屏场景退出时使用
- (void)removeVideoInputV2:(int)layerId;

@property (nonatomic, assign) LSRenderMode inputFillMode;// 预览填充模式
/**
 是否启用投屏游戏场景下的timevalue check
 在开启游戏投屏时设置为yes 结束游戏投屏停时设置no
 */
@property (nonatomic, assign) BOOL enableGameTimeCheck;

@property (nonatomic, weak) id<LiveStreamAudioCatchDelegate> catchDelegate;

/// 设置输出的裁剪size
- (void)setOutputCropSize:(CGSize)cropSize DEPRECATED_MSG_ATTRIBUTE("use -setCameraCropOutputSize instead");

//设置裁剪输出时，bypass也是使用相同的输出大小
- (void) setCameraCropOutputSize : (CGSize) cropSize;

/// 从某个裁剪size 裁剪到 输出的size
/// @param from 某个输入size
- (void)setCropFromSize:(CGSize)from;

- (void)renderUseSmooth:(BOOL)useSmooth;

- (void)enableMipmapRatio:(float)mipmap;

/// 直播场景引入了 facial avatar 表情特效
/// RENDER_MSG_TYPE_RESOURCE 下，业务也需要再次消费相关状态，所以内部需要兼容更改返回值为 NO
/// 并将 arg3 透传出去
- (void)adaptEffectRenderMsgTypeResource:(BOOL)open;

/// BMF 视频降噪模块
- (BOOL)setupVideoDenoise:(LiveStreamConfiguration *)config callback:(void(^)(float))cb;
- (void)updateVideoDenoise:(NSDictionary*)params;
- (BOOL)videoDenoiseEnabled;

/// BMF 视频降噪模块里是否使用每帧都获取 ISO 参数的逻辑
- (BOOL)needISOInfoForEveryCameraFrame;

//目前只针对性能瓶颈的特殊场景开启，开启后业务需要针对单view进行适配，未适配的业务场景不要开启
- (BOOL)enableSingleView:(BOOL)enable;
//获取是否开启了单view状态
- (BOOL)fetchSingleViewStatus;

/// 设置单view下的视图裁剪区域，仅用作单view场景
/// @param region 视图裁剪区域
- (void)setSingleViewCropRegion:(CGRect)region;

#pragma mark - Preview
/**
 设置当前采集模式
 */
typedef NS_ENUM(NSInteger, LSPreviewMode) {
    LSPreviewMode_Normal = 0,
    LSPreviewMode_GameInteract,
    LSPreviewMode_Gaming,
    LSPreviewMode_CameraGaming,
    LSPreviewMode_EffectInteractGame,
    LSPreviewMode_MovieInteract,
};
@property (nonatomic, assign) LSPreviewMode previewMode;
@property (nonatomic, assign) int previewFps;
@property (nonatomic, assign) LSRenderMode previewFillMode;// 预览填充模式 默认：LSRenderModeScaleAspectFill
@property (nonatomic, readonly) CGSize previewOffsetScale; //控制顶点坐标的偏移，用于你画我猜上的显示适配 默认是(1，1)表示没有偏移，大于1代表是超出preview画面 小于1代表偏移到preview内部
/**
 开启预览
 
 @param view 承载预览的父视图
 */
- (UIView *)resetPreviewView:(UIView *)view;

/**
 获取直播中Effect旁路预览的操作对象，有可复用的复用，没有的话创建新的，内部分配 index
 
 @return 预览对应的操作对象
 */
- (id<LSEffectTrackHandleProtocol>)acquireEffectTrackHandle;

/**
 释放Effect旁路预览对应的操作对象
 @param handle 预览对应的操作对象
 */
- (void)recycleEffectTrackHandle:(id<LSEffectTrackHandleProtocol>)handle;

/**
 设置直播中Effect旁路预览的父视图
 
 @param view 承载预览的父视图
 @param handle 预览对应的操作对象
 @return 如果初始化成功，返回 gl render view ，否则为 nil
 */
- (UIView *)resetEffectTrackRenderView:(UIView * __nullable)view handle:(id<LSEffectTrackHandleProtocol>)handle;

/**
 按照传入的参数开启预览
 @param view 承载预览的父视图
 @param configuration 预览视图相关配置
 */
- (UIView *)resetPreviewView:(UIView *)view withConfiguration:(nullable NSDictionary *)configuration;

/**
 更新预览相关参数
 @param configuration 预览相关配置
 */
- (void)updatePreviewWithConfiguration:(nullable NSDictionary *)configuration;

/**
 设置预览视图大小

 @param rect 在父视图中的布局
 */
- (void)setPreviewFrame:(CGRect)rect;

/**
 获取预览视图
 */
- (UIView *)previewView;
/**
  设置本地预览镜像
 */
- (void)setPreviewMirror:(BOOL)bMirror;

/**
 设置推流镜像
*/
- (void)setStreamMirror:(BOOL)bMirror;

/**
 设置旁路流（发送给RTC的视频流）镜像
*/
- (void)setBypassMirror:(BOOL)bMirror;

#pragma mark - Callback
/// 最近输入原始帧回调
@property (nonatomic, copy) void(^inputFrameCallback)(CVPixelBufferRef pixelBuffer);
/// 最近effect处理帧回调
@property (nonatomic, copy) void(^effectFrameCallback)(CVPixelBufferRef pixelBuffer);

/// The lastest cropped input frame callback. @sa setCroppedInputFrameCallback
@property (nonatomic, copy) void(^croppedInputFrameCallback)(CVPixelBufferRef pixelBuffer);

/// The lastest cropped effect frame callback. @sa setCroppedEffectFrameCallback
@property (nonatomic, copy) void(^croppedEffectFrameCallback)(CVPixelBufferRef pixelBuffer);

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

/**
 处理后的视频数据回调信息
 */
- (void)setVideoProcessedCallback:(void (^ _Nullable)(CVPixelBufferRef _Nonnull buffer, GLint texture, CMTime pts))videoProcessedCallback;
/**
 预览绘制首帧回调
 */
@property (nonatomic, copy) void(^firstFrameRenderCallback)(BOOL success, int64_t pts, uint32_t err_no);

/**
 @param bypassCallback 旁路推流(bypass)数据回调
 */
- (void)setVideoProcessedBypassCallback:(void (^ _Nonnull)(CVPixelBufferRef _Nonnull buffer, CMTime pts))bypassCallback;

/**
 ROI信息回调
 */
@property (nonatomic, copy) void(^roiInfoCallback)(NSDictionary * _Nonnull dic);

#pragma mark - Push
/**
 输入视频数据
    默认输入到 camera layer(layerId 为0)

 @param pixelBufferRef imageBuffer
 @param pts 时间戳
 */
- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
              andCMTime:(CMTime)pts;

- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
              withCMTime:(CMTime)pts
                toLayer:(GLint)layerId;

- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
              withCMTime:(CMTime)pts
                toLayer:(GLint)layerId
               useAlpha:(BOOL)useAlpha;

- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
              andCMTime:(CMTime)pts
              extraInfo:(NSDictionary*)info;

- (void)forceDisplayTexture:(int)textureId
                      width:(NSInteger)width
                     height:(NSInteger)height
                        pts:(CMTime)pts
                    layerId:(int)layerId;

- (void)pushVideoTexture:(int)textureId
                   width:(NSInteger)width
                  height:(NSInteger)height
                     pts:(CMTime)pts
                 toLayer:(int)layerId;

#pragma mark - Effect
typedef void(^EffectInfoBlock_t)(void *a, void *b);
@property (nonatomic, copy) LSGLFramebuffer *(^effectInfoBlck)(LSGLFramebuffer *framebuffer, CMTime frametime, EffectInfoBlock_t(^)(void));
/**
 查看effect 模块是否开启
 
 @return BOOL
 */
- (BOOL)isEffectEnabled;

/**
 开启/关闭 effect 模块。默认未开启
 */
- (void)setEnableEffect:(BOOL)enable;

- (BOOL) isEffectEnabled:(LSLiveEffectType) type;

/// Get the CVPixelBufferRef data of the current frame
/// @param effected Whether through the Effect module
- (CVPixelBufferRef)getPixelBufferWithIsEffected:(BOOL)effected DEPRECATED_MSG_ATTRIBUTE("use inputFrameCallback && effectFrameCallback instead");

/// Get the Jpeg data of the current frame
/// @param effected Whether through the Effect module
- (NSData *)getJpegDataWithIsEffected:(BOOL)effected compressionRatio:(CGFloat)ratio DEPRECATED_MSG_ATTRIBUTE("use inputFrameCallback && effectFrameCallback instead");

- (void)fetchEffectDetectPhotoContentWithImage:(UIImage *)image algorithmType:(NSString *) algorithmType isLastPhone:(BOOL)isLastPhone callback:(FetchEffectDetectResultCallback)callback;

- (void)setEffectRenderCacheTextureWithImage:(UIImage *)image algorithmType:(NSString *) algorithmType;

- (LSLiveEffectImage)getEffectCapturedImagewithKey:(NSString *)key;

- (void)releaseEffectCapturedImage:(LSLiveEffectImage)image;

#if defined(LIVE_ENABLE_VIDEO_EFFECT) && !defined(LIVE_STREAM_DECLARE_TC_CODE_BLOCK)
- (BOOL)startEffectBachAlgorithmWithConfig:(NSString *)algorithmConfig;

- (BOOL)stopEffectBachAlgorithm;
#endif

/// 增加一路接入effect辅助流的输入
/// @param key 标识
/// @param width 设置辅助流输出分辨率 宽
/// @param height 设置辅助流输出分辨率 高
/// @param fillMode 设置辅助流输出填充模式
- (void)addEffectAuxForKey:(NSString *)key
                     width:(int)width
                    height:(int)height
                  fillMode:(LSRenderMode)mode;

/// 移除一路接入effect辅助流的输入，用完必须移除
/// @param key 标识
- (void)removeEffectAuxForKey:(NSString *)key;

/// 移除所有入effect辅助流的输入
- (void)removeAllEffectAux;

/// 更新effect辅助流的分辨率
/// @param width 设置辅助流输出分辨率 宽
/// @param height 设置辅助流输出分辨率 高
/// @param key 标识
- (void)updateEffectAuxWidth:(int)width
                      height:(int)height
                      forKey:(NSString *)key;

/// 更新effect辅路数据
/// @param auxPixelBuffer 辅路数据
/// @param key effect需要的标识
- (void)updateEffectAuxBuffer:(CVPixelBufferRef)auxPixelBuffer
                          key:(NSString *)key;
@end
#ifndef LIVE_STREAM_DECLARE_TC_CODE_BLOCK
@interface LiveStreamCapture (Movie)

- (void)pushAudioData:(short *)data size:(NSInteger)size;

- (void)pushFLTAudioData:(float **)data size:(NSInteger) size;

- (void)preparePushExtraAudio:(int) sampleRate channels:(int) channesNumber;

- (void)stopPushExtraAudio;

- (void)setMovieMixVolume:(float) movieVolume captureVolume:(float) captureVolume;

- (void)setMoviePlayVolume:(float) movieVolume;

- (void)setMoviePlayVolume:(float) movieVolume captureVolume:(float) captureVolume;

- (void)startPlayMovie;

- (void)pausePlayMovie:(BOOL)pushLastVideoBuffer;

- (void)stopPlayMovie;

- (void)setMovieMixerMode:(LSMovieVideoScaleMode)mode;

- (void)reportMoviePlayStats;

- (BOOL) isBGMPlaying;

@end
#endif //LIVE_STREAM_DECLARE_TC_CODE_BLOCK

@interface LiveStreamCapture (ReducedMode)

typedef NS_ENUM(NSInteger, LSCaptureMode) {
    LSCaptureEffectMode,    // 特效模式(Default)
    LSCaptureReducedMode    // 精简模式
};

/**
 根据采集、渲染模式创建capture
 默认为 LSCaptureEffectMode 带有整套特效渲染链
 @param config capture 参数配置透传
 @param mode 采集、渲染模式
 */
- (instancetype)initWithMode:(LSCaptureMode)mode config:(LiveStreamCaptureConfig *)config;

@end

@interface LiveStreamCapture(DumpRawData)
- (void)startRecordingWithDuration:(NSTimeInterval)duration
                             delay:(NSTimeInterval)delay
                               fps:(NSUInteger)fps
                WithCompletionHandler:(void (^)(NSError * _Nonnull error, int type, NSURL * _Nonnull url))completionHandler;

- (void)resetRecording;
- (BOOL)dumpIsFinished;

- (void) setEffectRecordPath:(NSString *)filePath;


- (void) startRecordingWav:(NSInteger) ticketId maxRecordingDuration:(float) recordingSeconds withCompleteHandler:(void (^)(NSString *audioURL, NSInteger ticketId, NSError *error)) completionHandler;
 
- (void) stopRecordingWav:(void (^)(NSString *audioURL, NSInteger ticketId, NSError *error)) completionHandler;

- (void)configureAudioCatcher:(NSString *)path durationMs:(long)durationMs format:(LiveStreamAudioCatchFormatType)format isPeriodCatch:(bool)periodCatch totalDurationMsOnPeriodCatch:(long)totalDurationMsOnPeriodCatch outSampleHz:(int)outSampleHz outChannel:(int)outChannel;

- (void)startAudioCatcherWithDelegate:(id<LiveStreamAudioCatchDelegate>)delegate;

- (void)stopAudioCatcher;

@end

@interface LiveStreamCapture (statistic)
- (NSDictionary *)getStatisticInfo;
- (NSDictionary *)getMessageInfo;
@end

@interface LiveStreamCapture (SpeechRecognizing)
#ifndef LIVE_STREAM_DECLARE_TC_CODE_BLOCK
/**
 * 开启/关闭语音识别
 */
- (void)startSpeechRecognizing;
- (void)stopSpeechRecognizing;
- (BOOL)isSpeechRecognizing;
@property (nonatomic, copy) void(^speechRecognizeCallback)(NSInteger _id, NSString *info);
#endif //LIVE_STREAM_DECLARE_TC_CODE_BLOCK

- (void)setEnableAudioEffect:(BOOL)enable;

@end

@interface LiveStreamCapture (VideoBrighten)
- (void)videoBrightenSetup:(LiveStreamConfiguration *)sessionConfig;
- (NSDictionary *)videoBrightenGetReport;
- (void)setVideoBrightenMask:(int)mask;
- (int)videoBrightenMask;
- (NSDictionary *)videoBrightenParams;
@end

@interface LiveStreamCapture (VideoNoiseEvaluate)
- (void)videoNoiseEvaluateSetup:(LiveStreamConfiguration *)sessionConfig;
- (NSDictionary *)videoNoiseEvaluateGetReport;
- (void)setVideoNoiseEvaluateMask:(int)mask;
- (int)videoNoiseEvaluateMask;
@end

@interface LiveStreamCapture (privateAPI)
- (void)audioProcessWithData:(void *_Nonnull)ioData
               processedData:(void *)processedData
              earMonitorData:(void *)earMonitingData
                        size:(UInt32)mDataByteSize
                   timeStamp:(const int64_t)timeStamp
             mNumberChannels:(UInt32)mNumberChannels
              numberOfFrames:(int)inNumberFrames
                     admType:(LSAdmType)admType;

- (void)audioProcessWithData:(void *_Nonnull)ioData
               processedData:(void *)processedData
              earMonitorData:(void *)earMonitingData
                        size:(UInt32)mDataByteSize
                  sampleRate:(int)sampleRate
                   timeStamp:(const int64_t)timeStamp
             mNumberChannels:(UInt32)mNumberChannels
              numberOfFrames:(int)inNumberFrames
                     admType:(LSAdmType)admType;

//for ByteAudio
- (void)audioProcessWithData:(void *_Nonnull)ioData
                        size:(UInt32)mDataByteSize
                   timeStamp:(const int64_t)timeStamp
             mNumberChannels:(UInt32)mNumberChannels
              numberOfFrames:(int)inNumberFrames;

//for ByteAudio
- (void)audioProcessWithData:(void *_Nonnull)ioData
                        size:(UInt32)mDataByteSize
                  sampleRate:(int)sampleRate
                   timeStamp:(const int64_t)timeStamp
             mNumberChannels:(UInt32)mNumberChannels
              numberOfFrames:(int)inNumberFrames;

//for ByteAudio ear monitor route
- (void)audioProcessEarMonitorData:(void *_Nonnull)ioData
                        size:(UInt32)mDataByteSize
                  sampleRate:(int)sampleRate
                   timeStamp:(const int64_t)timeStamp
             mNumberChannels:(UInt32)mNumberChannels
              numberOfFrames:(int)inNumberFrames;

- (void)doPlayerProcessWithData:(void *)ioData size:(UInt32)mDataByteSize numberOfFrames:(int)frames;

- (void)doPlayerCommonAuxStreamProcessWithData:(void *)ioData size:(UInt32)mDataByteSize numberOfFrames:(int)frames;

- (void)doPlayerAecRefProcessWithData:(void *)ioData size:(UInt32)mDataByteSize numberOfFrames:(int)frames;

- (void)p_processOtherMixHandle:(AudioBufferList* )ioData sampleFrames:(NSInteger)inNumberFrames elementIndex:(UInt32)index withMixerHandle:(id )handle;

- (void)pushVideoBuffer:(CVPixelBufferRef)pixelBufferRef
              andCMTime:(CMTime)pts needRender:(BOOL)needRender;
#pragma mark - privete video api call for livecore
// 设置本地
- (void) setCameraOutputSize : (CGSize) size;

- (CGSize) getCameraOutputSize;
/**
 设置触发合流的 layerId
 */
- (void)setMixerTriggerLayer:(int)layerId;
/**
 设置上屏帧率
 */
- (void)setPreviewFps:(int)layerId fps:(int)fps;
/**
 开启/关闭 旁路推流(bypass). 设置输出大小及格式

 @param size 图像大小
 @param fmt 像素格式
 @param enable 开启/关闭
 */
- (void)setBypassOutputSize:(CGSize)size pixelFormat:(OSType)fmt enable:(BOOL)enable;

- (void)setBypassOutputSize:(CGSize)size pixelFormat:(OSType)fmt enable:(BOOL)enable isLandscapeVideo:(BOOL)isLandscapeVideo;

- (void)setShouldCheckInputSize:(BOOL)shouldCheck;

- (NSDictionary <NSString *,NSDictionary*>*)getMixerVideoInfoMessage;

- (void)enableVideoOptSwitch:(BOOL)enable;

- (void)enableMemoryOptSwitch:(BOOL)enable;

- (void)enableStableReliabilityOptimizationMixer:(BOOL)enableMixer;

- (void)enableBypassSkipRender:(BOOL)enable;

/// 获取丢帧数
- (int)fetchDropCount;

- (NSString*)dumpAllNodes;

@end


@interface LiveStreamCapture (GLPreMixerInput)

//前置混流模块
- (void)addPreMixVideoInput:(CGRect)rect zOrder:(int)zOrder forLayer:(int)layerId;

- (void)removePreMixVideoInput:(int)layerId;

- (void)updatePreMixVideoRect:(CGRect)rect zOrder:(int)zOrder forLayer:(int)layerId animated:(BOOL)animated frames:(int)frames;

- (void)pushPreMixVideoBuffer:(CVPixelBufferRef)pixelBufferRef
              withCMTime:(CMTime)pts
                toLayer:(GLint)layerId;

- (void)pushPreMixVideoTexture:(int)textureId width:(NSInteger)width height:(NSInteger)height
                     pts:(CMTime)pts toLayer:(int)layerId;

- (void)setPreMixMixerTriggerLayer:(int)layerId;

- (void)enablePreMix:(BOOL)enable;

- (BOOL)isEnablePreMix;

@end

@protocol LiveCoreAudioDeviceMonitorDelegate <NSObject>
- (void) onAudioDeviceStatus:(NSInteger) type isMute:(BOOL) is_mute audioDb:(NSInteger) audio_db inTime: (NSInteger) time;
@end


NS_ASSUME_NONNULL_END
