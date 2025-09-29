//
//  VeLiveBufferProcessor.h
//  VeLiveBroadcastExtension-Common-Server-Socket
//
//  Created by Liuke on 2023/9/22.
//

#import <Foundation/Foundation.h>
#import <CoreMedia/CoreMedia.h>
#import <ReplayKit/ReplayKit.h>

NS_ASSUME_NONNULL_BEGIN

@class VeLiveReplayKitServerProcessor;
@class VeLivePusherScreenCaptureConfiguration;

@protocol VeLiveReplayKitServerProcessorDelegate <NSObject>
/**
 回调视频数据
 */
- (void)bufferProcessor:(nullable VeLiveReplayKitServerProcessor *)processor videoData:(nullable NSData *)data videoFrameType:(int)videoFrameType pts:(CMTime)pts dts:(CMTime)dts;
/**
 回调音频数据
 */
- (void)bufferProcessor:(nullable VeLiveReplayKitServerProcessor *)processor audioData:(nullable NSData *)data sampleRate:(NSUInteger)sampleRate channels:(NSUInteger)channels sampleBufferType:(RPSampleBufferType)sampleBufferType;

@optional

- (void)bufferProcessor:(nullable VeLiveReplayKitServerProcessor *)processor tag:(nullable NSString *)tag logLevel:(int)logLevel log:(nullable NSString *)log;

- (void)bufferProcessor:(nullable VeLiveReplayKitServerProcessor *)processor captureWidth:(NSInteger)captureWidth captureHeight:(NSUInteger)captureHeight;

- (void)bufferProcessor:(nullable VeLiveReplayKitServerProcessor *)processor captureFps:(NSUInteger)fps;

/**
 回调消息
 */
- (void)bufferProcessor:(nullable VeLiveReplayKitServerProcessor *)processor message:(nullable NSDictionary *)message;

- (void)bufferProcessorBroadcastStarted:(nullable VeLiveReplayKitServerProcessor *)processor;

- (void)bufferProcessorBroadcastPaused:(nullable VeLiveReplayKitServerProcessor *)processor;

- (void)bufferProcessorBroadcastResumed:(nullable VeLiveReplayKitServerProcessor *)processor;

- (void)bufferProcessorBroadcastFinished:(nullable VeLiveReplayKitServerProcessor *)processor;

@end

typedef enum : NSUInteger {
    VeLiveReplayKitStatusUnknown,
    VeLiveReplayKitStatusStarted,
    VeLiveReplayKitStatusRunning,
    VeLiveReplayKitStatusPaused,
    VeLiveReplayKitStatusResumed,
    VeLiveReplayKitStatusFinished
} VeLiveReplayKitStatus;

@interface VeLiveReplayKitServerProcessor : NSObject
@property (nonatomic, weak) id<VeLiveReplayKitServerProcessorDelegate> delegate;
@property (nonatomic) NSInteger fixVideoAudioDiffMS;
- (instancetype)initWithApplicationGroupIdentifier:(NSString*)applicationGroupIdentifier;
- (void)updateConfiguration:(VeLivePusherScreenCaptureConfiguration *)config;
- (void)updateBitrate:(NSInteger)bitrate;//kbps
- (void)updateFPS:(NSUInteger)fps;
- (void)updateCropRect:(CGRect)rect;// crop frame, and fill standard resolution or screen resolution
- (void)updateFillColor:(NSUInteger)colorHex;//fill color when crop resolution
- (void)sendMessage:(NSDictionary *)message;
- (void)setOrientation:(UIInterfaceOrientation)orientation;
- (void)stopScreenCapture;
- (void)pauseScreenCapture;
- (void)resumeScreenCapture;
- (void)sendLogLevel:(int)level;
- (VeLiveReplayKitStatus)getStatus;
- (void)dumpAppAudioData:(NSString *)filePath;
@end

NS_ASSUME_NONNULL_END
