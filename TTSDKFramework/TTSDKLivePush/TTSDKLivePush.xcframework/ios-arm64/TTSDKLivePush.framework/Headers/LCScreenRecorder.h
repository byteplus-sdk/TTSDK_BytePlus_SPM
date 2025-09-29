//
//  LCScreenRecorder.h
//  AFgzipRequestSerializer
//
//  Created by KeeeeC on 2020/2/23.
//

#import <Foundation/Foundation.h>
#import <CoreMedia/CoreMedia.h>
@class LCScreenRecorder;

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, LCScreenRecorderStatus) {
    LCScreenRecorderStatus_Started,
    LCScreenRecorderStatus_Recording,
    LCScreenRecorderStatus_Finished,
    LCScreenRecorderStatus_Failed
};

@protocol LCScreenRecorderProtocol <NSObject>
- (void)screenRecorder:(LCScreenRecorder *)recorder didStatusChanged:(LCScreenRecorderStatus)status;
- (void)screenRecorder:(LCScreenRecorder *)recorder didRecordingFinished:(NSURL *)path error:(NSError*)error;
@optional
- (UIImage *)screenRecorder:(LCScreenRecorder *)recorder imageFromPixelBuffer:(CVPixelBufferRef)pixelBuffer;
@end

@interface LCScreenRecorder : NSObject
// LCScreenRecorderProtocol
@property (nonatomic,   weak) id<LCScreenRecorderProtocol> delegate;
// 不设置录制地址将只进行采集. 格式 xxx.mp4
@property (nonatomic,   copy) NSString  *outputPath;
// 默认为 15
@property (nonatomic, assign) uint8_t   frameRate;
// 分辨率 默认为360p
@property (nonatomic, assign) CGSize    outputSize;
// 码率 bps
@property (nonatomic, assign) NSInteger bitrate;

@property (nonatomic, assign) BOOL audioRecordExtenal;

- (instancetype)initWithLiveCore:(id)engine;

- (BOOL)startRecordingWithImageCallback:(void(^)(CVPixelBufferRef buffer, CMTime pts))callback;
- (BOOL)startScreenRecordingWithCaptureCallback:(void (^)(CVPixelBufferRef _Nonnull, CMTime))callback API_AVAILABLE(ios(11.0)) DEPRECATED_MSG_ATTRIBUTE("will be deleted");


typedef struct LCAudioFrame {
    // fmt
    int32_t             mSampleRate;        // 采样率
    int16_t             mSamplesPerChannel; // 单声道采样数
    uint8_t             mNumberOfChannels;  // 声道数
    uint8_t             mBytesPerSample;    // 采样大小
    
    // data
    void                *mData;
    
    // pts
    int64_t             mPresentationTimeStamp;
    int32_t             mTimeScale;
} LCAudioFrame;

// screen recorder v2
- (BOOL)setAudioFormat:(AudioStreamBasicDescription)asbd;
- (void)pushVideoBuffer:(CMSampleBufferRef)buffer DEPRECATED_MSG_ATTRIBUTE("will be deleted");

// screen recorder v3
// 所有绘制均有master layer 触发。其他layer 的时间会往master layer 同步.
// layerId 取值范围 [0, 32) 内部使用了 [32, 64)
- (void)setMasterLayer:(int)layerId DEPRECATED_MSG_ATTRIBUTE("will be deleted");

// 设置需要录制的视图.将会录制其所有enabled 属性为YES 的子控件.默认为YES
- (void)setContainerView:(UIView *)view;
// 设置子控件是否进行录制(CAGLLayer 需要disable ，且使用LCGLRender 进行绑定录制)
- (void)setSubview:(UIView *)view enable:(BOOL)enable DEPRECATED_MSG_ATTRIBUTE("will be deleted");

- (void)registerRenderWithView:(UIView *)view uid:(NSString *)uid DEPRECATED_MSG_ATTRIBUTE("will be delete");
- (void)updateLayoutForView:(UIView *)renderView uid:(NSString *)uid DEPRECATED_MSG_ATTRIBUTE("will be delete");;
- (void)shouldUpdateLayout DEPRECATED_MSG_ATTRIBUTE("will be delete");;
@property (nonatomic, copy) void(^bufferCallback)(CVPixelBufferRef buffer, CMTime timeInfo);
@property(nonatomic) float elapse;
@property (nonatomic) BOOL canDrawInBackground;
- (void)stopRecording;
- (void)cancelRecording;
- (UIImage *)takeShotForView:(UIView *)view;
- (void)snapshot:(void(^)(UIImage * _Nullable image))callback;
- (BOOL)isRecording;
- (void)enqueueAudioBuffer:(void *)data
            numberOfFrames:(int)frameCount
          numberOfchannels:(int)channelCount
                     track:(int)tId;
@end

NS_ASSUME_NONNULL_END
