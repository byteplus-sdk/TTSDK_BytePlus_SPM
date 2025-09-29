/*
 * Copyright (c) 2022 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher Observer
*/

#import <Foundation/Foundation.h>
#import "VeLivePusherDef.h"
@class VeLiveVideoFrame;
@class VeLiveAudioFrame;

NS_ASSUME_NONNULL_BEGIN

#pragma mark - VeLivePusherObserver

/**
 * @locale zh
 * @type callback
 * @brief 回调协议，用于监听推流器的推流错误、状态、网络质量、设备、首帧等回调事件等。
 */
/**
 * @locale en
 * @type callback
 * @brief The observer for live pusher events, including errors, statuses, network quality, device information, and first frame rendering.
 */
@protocol VeLivePusherObserver <NSObject>

@optional

/**
 * @locale zh
 * @type callback
 * @brief 推流错误回调。
 * @list PusherCallback
 * @order 0
 * @param code 错误码，详情请参见 [VeLivePusherCode](155320#VeLivePusherCode)。
 * @param subcode 子错误码，详情请参见 [VeLivePusherErrorCode](155320#VeLivePusherErrorCode)。
 * @param msg 错误信息。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when a streaming error occurs.
 * @param code The error code. See [VeLivePusherCode](broadcast-sdk-for-ios-api-error-code#VeLivePusherCode) for details.
 * @param subcode The subcode. See [VeLivePusherErrorCode](broadcast-sdk-for-ios-api-error-code#VeLivePusherErrorCode) for details.
 * @param msg The error message.
 * @list PusherCallback
 * @order 0
 */
- (void)onError:(int)code subcode:(int)subcode message:(nullable NSString *)msg;

/**
 * @locale zh
 * @type callback
 * @brief 推流状态变化回调。
 * @list PusherCallback
 * @order 1
 * @param status 变化后的推流状态，详情请参见 [VeLivePushStatus](155321#VeLivePushStatus)。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the streaming status changes.
 * @param status The updated streaming status. See [VeLivePushStatus](broadcast-sdk-for-ios-type-definition#VeLivePushStatus) for details.
 * @list PusherCallback
 * @order 1
 */
- (void)onStatusChange:(VeLivePushStatus)status;

/**
 * @locale zh
 * @type callback
 * @brief 首帧视频回调，当推流器发送出第一帧视频时，触发该回调。
 * @list PusherCallback
 * @order 2
 * @param type 首帧的类型，详情请参见 [VeLiveFirstFrameType](155321#VeLiveFirstFrameType)。
 * @param timestampMs 时间戳，单位为 ms。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the live pusher sends the first video frame.
 * @param type The type of the first frame. See [VeLiveFirstFrameType](broadcast-sdk-for-ios-type-definition#VeLiveFirstFrameType) for details.
 * @param timestampMs The timestamp, in milliseconds.
 * @list PusherCallback
 * @order 2
 */
- (void)onFirstVideoFrame:(VeLiveFirstFrameType)type timestampMs:(int64_t)timestampMs;

/**
 * @locale zh
 * @type callback
 * @brief 首帧音频回调，当推流器发送出第一帧音频时，触发该回调。
 * @list PusherCallback
 * @order 3
 * @param type 首帧的类型，详情请参见 [VeLiveFirstFrameType](155321#VeLiveFirstFrameType)。
 * @param timestampMs 时间戳，单位为 ms。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the live pusher sends the first audio frame.
 * @param type The type of the first audio frame. See [VeLiveFirstFrameType](broadcast-sdk-for-ios-type-definition#VeLiveFirstFrameType) for details.
 * @param timestampMs The timestamp, in milliseconds.
 * @list PusherCallback
 * @order 3
 */
- (void)onFirstAudioFrame:(VeLiveFirstFrameType)type timestampMs:(int64_t)timestampMs;

/**
 * @locale zh
 * @type callback
 * @brief 摄像头开启/关闭回调，当推流器的摄像头开启或关闭时，触发该回调。
 * @param open 摄像头的新状态是否为开启。<br>
 *      - `YES`：摄像头开启；
 *      - `NO`：摄像头关闭。
 * @list PusherCallback
 * @order 4
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the camera is turned on or turned off.
 * @param open Whether the updated status of the camera is on. <br>
 *       - `YES`: On;
 *       - `NO`: Off.
 * @list PusherCallback
 * @order 4
 */
- (void)onCameraOpened:(BOOL)open;

/**
 * @locale zh
 * @type callback
 * @brief 麦克风开启/关闭回调，当推流器的麦克风开启或关闭时，触发该回调。
 * @param open 麦克风的新状态是否为开启。<br>
 *      - `YES`：麦克风开启；
 *      - `NO`：麦克风关闭。
 * @list PusherCallback
 * @order 5
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the microphone is turned on or turned off.
 * @param open Whether the updated status of the microphone is on. <br>
 *      - `YES`：On;
 *      - `NO`：Off.
 * @list PusherCallback
 * @order 5
 */
- (void)onMicrophoneOpened:(BOOL)open;

/**
 * @locale zh
 * @type callback
 * @brief 网络质量状态回调，当推流器检测到网络质量发生变化时，触发该回调。
 * @list PusherCallback
 * @order 6
 * @param quality 变化后的网络质量。详情请参见 [VeLiveNetworkQuality](155321#VeLiveNetworkQuality)。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the network quality changes.
 * @param quality The updated network quality. See [VeLiveNetworkQuality](broadcast-sdk-for-ios-type-definition#VeLiveNetworkQuality) for details.
 * @list PusherCallback
 * @order 6
 */
- (void)onNetworkQuality:(VeLiveNetworkQuality)quality;

/**
 * @locale zh
 * @type callback
 * @brief 音量等级回调，当推流器采集的音频音量等级发生变化时，触发该回调。
 * @list PusherCallback
 * @order 7
 * @param level 变化后的音量等级。详情请参见 [VeLiveAudioPowerLevel](155321#VeLiveAudioPowerLevel)。
 * @param value 当前音量的分贝值（dB）。
 *        - -1 表示当前没有获取到对应的音量分贝值；
 *        - 分贝数小于 1，对应 `VeLiveAudioPowerLevelSilent` 级别；
 *        - 分贝数大于 1 小于等于 15，对应 `VeLiveAudioPowerLevelQuiet` 级别；
 *        - 分贝数大于 15 小于等于 30，对应 `VeLiveAudioPowerLevelLight` 级别；
 *        - 分贝数大于 30 小于等于 60，对应 `VeLiveAudioPowerLevelNormal` 级别；
 *        - 分贝数大于 60 小于等于 85，对应 `VeLiveAudioPowerLevelLoud` 级别；
 *        - 分贝数大于 85，对应 `VeLiveAudioPowerLevelNoisy` 级别。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the audio volume level changes.
 * @list PusherCallback
 * @order 7
 * @param level The updated volume level. See [VeLiveAudioPowerLevel](broadcast-sdk-for-ios-type-definition#VeLiveAudioPowerLevel) for details.
 * @param value The current volume measured in decibel value (dB).
 *        - A value of -1 indicates that the corresponding volume decibel value is not available.
 *        - Decibel values less than 1 correspond to the `VeLiveAudioPowerLevelSilent` level.
 *        - Decibel values greater than 1 and less than or equal to 15 correspond to the `VeLiveAudioPowerLevelQuiet` level.
 *        - Decibel values greater than 15 and less than or equal to 30 correspond to the `VeLiveAudioPowerLevelLight` level.
 *        - Decibel values greater than 30 and less than or equal to 60 correspond to the `VeLiveAudioPowerLevelNormal` level.
 *        - Decibel values greater than 60 and less than or equal to 85 correspond to the `VeLiveAudioPowerLevelLoud` level.
 *        - Decibel values greater than 85 correspond to the `VeLiveAudioPowerLevelNoisy` level.
 */
- (void)onAudioPowerQuality:(VeLiveAudioPowerLevel)level value:(float)value;

@end


#pragma mark - VeLivePusherStatisticsObserver

/**
 * @locale zh
 * @type callback
 * @brief 推流器周期性回调。
 */
/**
 * @locale en
 * @type callback
 * @brief The observer that periodically reports streaming statistics.
 */
@protocol VeLivePusherStatisticsObserver <NSObject>
@optional

/**
 * @locale zh
 * @type callback
 * @brief 推流周期性统计信息回调。
 * @list PusherCallback
 * @order 8
 * @param statistics 周期性统计信息，默认每 5s 回调一次，详情请参见 [VeLivePusherStatistics](155321#VeLivePusherStatistics)。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs periodically to report streaming statistics. By default, the callback is triggered every 5 seconds.
 * @param statistics The streaming statistics. See [VeLivePusherStatistics](broadcast-sdk-for-ios-type-definition#VeLivePusherStatistics) for details.
 * @list PusherCallback
 * @order 8
 */
- (void)onStatistics:(VeLivePusherStatistics *)statistics;

/**
 * @locale zh
 * @type callback
 * @brief 周期性日志信息回调。
 * @list PusherCallback
 * @order 9
 * @param logInfo 周期性日志信息。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs periodically to return log information.
 * @param logInfo The log information.
 * @list PusherCallback
 * @order 9
 */
- (void)onLogMonitor:(NSDictionary *) logInfo;

@end

#pragma mark - VeLiveFileRecordingListener

/**
 * @locale zh
 * @type callback
 * @brief 直播录制回调。
 */
/**
 * @locale en
 * @type callback
 * @brief The observer for recording events.
 */
@protocol VeLiveFileRecordingListener <NSObject>
@optional

/**
 * @locale zh
 * @type callback
 * @brief 直播录制开始回调。
 * @list PusherCallback
 * @order 10
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when recording starts.
 * @list PusherCallback
 * @order 10
 */
- (void)onFileRecordingStarted;

/**
 * @locale zh
 * @type callback
 * @brief 直播录制停止回调。
 * @list PusherCallback
 * @order 11
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when recording stops.
 * @list PusherCallback
 * @order 11
 */
- (void)onFileRecordingStopped;

/**
 * @locale zh
 * @type callback
 * @brief 直播录制错误回调。
 * @list PusherCallback
 * @order 12
 * @param errorCode 错误码，详情请参见 [VeLivePusherCode](155320#VeLivePusherCode)。
 * @param msg 错误信息。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when an error occurs during recording.
 * @param errorCode The error code. See [VeLivePusherCode](broadcast-sdk-for-ios-api-error-code#VeLivePusherCode) for details.
 * @param msg The error message.
 * @list PusherCallback
 * @order 12
 */
- (void)onFileRecordingError:(int)errorCode message:(nullable NSString *)msg;
@end

#pragma mark - VeLiveSnapshotListener

/**
 * @locale zh
 * @type callback
 * @brief 直播截图回调。
 */
/**
 * @locale en
 * @type callback
 * @brief The listener for screenshot capturing events.
 */
@protocol VeLiveSnapshotListener <NSObject>
@optional
/**
 * @locale zh
 * @type callback
 * @brief 截图成功回调。调用 [snapshot:](155318#VeLivePusher-snapshot) 截图成功后，会收到这个回调。
 * @list PusherCallback
 * @param image 视频的截图。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when a screenshot is successfully taken after snapshot:{@link #VeLivePusher#snapshot} is called.
 * @list PusherCallback
 * @param image The screenshot image.
 */
- (void)onSnapshotComplete:(UIImage *)image;
@end


/**
 * @locale zh
 * @type callback
 * @brief 自定义的视频处理回调。
 */
/**
 * @locale en
 * @type callback
 * @brief A protocol for custom video processing.
 */
#pragma mark - VeLiveVideoFrameFilter
@protocol VeLiveVideoFrameFilter <NSObject>
@required
/**
 * @locale zh
 * @type callback
 * @brief 自定义的视频处理方法。
 * @list PusherCallback
 * @order 14
 * @param srcFrame 源视频帧，详情请参见 [VeLiveVideoFrame](155321#VeLiveVideoFrame)。
 * @param dstFrame 处理后的视频帧，详情请参见 [VeLiveVideoFrame](155321#VeLiveVideoFrame)。
 * @return <br>
 *      - `=0`：处理成功；
 *      - `<0`：处理失败，该帧会被 SDK 丢弃；
 *      - `>0`：处理失败，该帧会被 SDK 继续传递到编码器。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the SDK captures a video frame. You can use the callback to process the frame in a custom way.
 * @param srcFrame The source video frame. See [VeLiveVideoFrame](broadcast-sdk-for-ios-type-definition#VeLiveVideoFrame) for details.
 * @param dstFrame The processed video frame. See [VeLiveVideoFrame](broadcast-sdk-for-ios-type-definition#VeLiveVideoFrame) for details.
 * @list PusherCallback
 * @order 14
 * @return <br/>
 *         - `=0`: The video frame is successfully processed.
 *         - `<0`: The processing has failed. The frame will be discarded by the SDK.
 *         - `>0`: The processing has failed. The frame will be passed to the encoder by the SDK.
 */
- (int)onVideoProcess:(VeLiveVideoFrame *)srcFrame dstFrame:(VeLiveVideoFrame *)dstFrame;


@end


#pragma mark - VeLiveAudioFrameFilter

/**
 * @locale zh
 * @type callback
 * @brief 自定义的音频处理回调。
 */
/**
 * @locale en
 * @type callback
 * @brief A protocol for custom audio processing.
 */
@protocol VeLiveAudioFrameFilter <NSObject>
@required
/**
 * @locale zh
 * @type callback
 * @brief 自定义的音频处理方法。
 * @list PusherCallback
 * @order 15
 * @param srcFrame 源音频帧，详情请参见 [VeLiveAudioFrame](155321#VeLiveAudioFrame)。
 * @param dstFrame 处理后的音频帧，详情请参见 [VeLiveAudioFrame](155321#VeLiveAudioFrame)。
 * @return - `=0`：处理成功；
 *         - `≠0`：处理失败，该帧会被 SDK 继续传递到编码器。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the SDK captures an audio frame. You can use the callback to process the frame in a custom way.
 * @param srcFrame The source audio frame. See [VeLiveAudioFrame](broadcast-sdk-for-ios-type-definition#VeLiveAudioFrame) for details.
 * @param dstFrame The processed audio frame. See [VeLiveAudioFrame](broadcast-sdk-for-ios-type-definition#VeLiveAudioFrame) for details.
 * @list PusherCallback
 * @order 15
 * @return  <br>
 *       - `=0`: Success.
 *       - `≠0`: Failure. The frame will be passed to the encoder by the SDK.
 */
- (int)onAudioProcess:(VeLiveAudioFrame *)srcFrame dstFrame:(VeLiveAudioFrame *)dstFrame;

@end


#pragma mark - VeLiveVideoFrameListener

/**
 * @locale zh
 * @type callback
 * @brief 视频帧订阅回调。
 */
/**
 * @locale en
 * @type callback
 * @brief The listener for video frames.
 */
@protocol VeLiveVideoFrameListener <NSObject>
@optional
/**
 * @locale zh
 * @type callback
 * @brief 设置当前 Listener 需要的视频帧来源。
 * @list PusherCallback
 * @order 16
 * @return 您所要订阅的视频数据的位置信息，详情请参见 VeLiveVideoFrameSource{@link #VeLiveVideoFrameSource}。
 */
/**
 * @locale en
 * @type callback
 * @brief Sets the source of the video frame that the listener needs.
 * @list PusherCallback
 * @order 16
 * @return The source type of the video frame you want to subscribe to. See VeLiveVideoFrameSource{@link #VeLiveVideoFrameSource} for details.
 */
- (VeLiveVideoFrameSource)getObservedVideoFrameSource;
/**
 * @locale zh
 * @type callback
 * @brief 采集视频帧回调。只有当您通过 [getObservedVideoFrameSource](#VeLiveVideoFrameListener-getobservedvideoframesource) 返回 `VeLiveVideoFrameSourceCapture` 时，才会触发该回调。
 * @list PusherCallback
 * @param frame 视频帧数据，详情请参见 [VeLiveVideoFrame](155321#VeLiveVideoFrame)。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when a video frame is captured. This callback will be triggered only if you return `VeLiveVideoFrameSourceCapture` when implementing the [getObservedVideoFrameSource](#VeLiveVideoFrameListener-getobservedvideoframesource) callback method.
 * @list PusherCallback
 * @param frame The captured video frame. See VeLiveVideoFrame{@link #VeLiveVideoFrame} for details.
 */
- (void)onCaptureVideoFrame:(VeLiveVideoFrame *)frame;
/**
 * @locale zh
 * @type callback
 * @brief 编码前视频帧回调。只有当您通过 [getObservedVideoFrameSource](#VeLiveVideoFrameListener-getobservedvideoframesource) 返回 `VeLiveVideoFrameSourcePreEncode` 时，才会触发该回调。
 * @list PusherCallback
 * @param frame 视频帧数据，详情请参见 [VeLiveVideoFrame](155321#VeLiveVideoFrame)。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when a video frame is to be encoded. This callback will be triggered only if you return `VeLiveVideoFrameSourcePreEncode` when implementing the [getObservedVideoFrameSource](#VeLiveVideoFrameListener-getobservedvideoframesource) callback method.
 * @list PusherCallback
 * @param frame The video frame prior to encoding. See [VeLiveVideoFrame](broadcast-sdk-for-ios-type-definition#VeLiveVideoFrame) for details.
 */
- (void)onPreEncodeVideoFrame:(VeLiveVideoFrame *)frame;
@end

/**
 * @locale zh
 * @type callback
 * @brief 音频帧订阅回调。
 */
/**
 * @locale en
 * @type callback
 * @brief The listener for audio frames.
 */
#pragma mark - VeLiveAudioFrameListener
@protocol VeLiveAudioFrameListener <NSObject>
@optional
/**
 * @locale zh
 * @type callback
 * @brief 设置当前 Listener 需要的音频帧来源。
 * @list PusherCallback
 * @order 19
 * @return 订阅的音频帧位置信息，详情请参见 VeLiveAudioFrameSource{@link #VeLiveAudioFrameSource}。
 */
/**
 * @locale en
 * @type callback
 * @brief Sets the source of the audio frame that the listener needs.
 * @list PusherCallback
 * @order 19
 * @return The source type of the audio frame you want to subscribe to. See VeLiveAudioFrameSource{@link #VeLiveAudioFrameSource} for details.
 */
- (VeLiveAudioFrameSource)getObservedAudioFrameSource;
/**
 * @locale zh
 * @type callback
 * @brief 采集音频帧回调。只有当您通过 [getObservedAudioFrameSource](#VeLiveAudioFrameListener-getobservedaudioframesource) 返回 `VeLiveAudioFrameSourceCapture` 时，才会触发该回调。
 * @list PusherCallback
 * @param frame 音频帧数据，详情请参见 [VeLiveAudioFrame](155321#VeLiveAudioFrame)。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when an audio frame is captured. This callback will be triggered only if you return `VeLiveAudioFrameSourceCapture` when implementing the [getObservedAudioFrameSource](#VeLiveAudioFrameListener-getobservedaudioframesource) callback method.
 * @list PusherCallback
 * @param frame The captured audio frame data. See VeLiveAudioFrame{@link #VeLiveAudioFrame} for details.
 */
- (void)onCaptureAudioFrame:(VeLiveAudioFrame *)frame;
/**
 * @locale zh
 * @type callback
 * @brief 编码前音频帧回调。只有当您通过 [getObservedAudioFrameSource](#VeLiveAudioFrameListener-getobservedaudioframesource) 返回 `VeLiveAudioFrameSourcePreEncode` 时，才会触发该回调。
 * @list PusherCallback
 * @param frame 音频帧数据，详情请参见 [VeLiveAudioFrame](155321#VeLiveAudioFrame)。
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when an audio frame is to be encoded. This callback will be triggered only if you return `VeLiveAudioFrameSourcePreEncode` when implementing the [getObservedAudioFrameSource](#VeLiveAudioFrameListener-getobservedaudioframesource) callback method.
 * @list PusherCallback
 * @param frame The audio frame prior to encoding. See VeLiveAudioFrame{@link #VeLiveAudioFrame} for details.
 */
- (void)onPreEncodeAudioFrame:(VeLiveAudioFrame *)frame;
@end

/**
 * @locale en
 * @type callback
 */
/**
 * @locale zh
 * @type callback
 */
@protocol VeLiveScreenCaptureStatusObserver <NSObject>
@optional
/**
 * @locale en
 * @type callback
 * @brief Triggered when screen streaming starts. This callback is triggered once the `[RPBroadcastSampleHandler startBroadcast]` callback is triggered.
 * @list PusherCallback
 */
/**
 * @locale zh
 * @type callback
 * @brief 录屏推流开始的回调。当 `[RPBroadcastSampleHandler startBroadcast]` 回调被触发时，会同时触发该回调。
 * @list PusherCallback
 */
- (void)broadcastStarted;

/**
 * @locale en
 * @type callback
 * @brief Triggered when screen streaming pauses. This callback is triggered once the `[RPBroadcastSampleHandler pauseBroadcast]` callback is triggered.
 * @list PusherCallback
 */
/**
 * @locale zh
 * @type callback
 * @brief 屏幕推流暂停的回调。当 `[RPBroadcastSampleHandler pauseBroadcast]` 回调被触发时，会同时触发该回调。
 * @list PusherCallback
 */
- (void)broadcastPaused;

/**
 * @locale en
 * @type callback
 * @brief Triggered when screen streaming resumes. This callback is triggered once the `[RPBroadcastSampleHandler resumeBroadcast]` callback is triggered.
 * @list PusherCallback
 */
/**
 * @locale zh
 * @type callback
 * @brief 屏幕推流恢复的回调。当 `[RPBroadcastSampleHandler resumeBroadcast]` 回调被触发时，会同时触发该回调。
 * @list PusherCallback
 */
- (void)broadcastResumed;

/**
 * @locale en
 * @type callback
 * @brief Triggered when screen streaming stops. This callback is triggered once the `[RPBroadcastSampleHandler finishBroadcast]` callback is triggered.
 * @list PusherCallback
 */
/**
 * @locale zh
 * @type callback
 * @brief 屏幕推流结束的回调。当 `[RPBroadcastSampleHandler finishBroadcast]` 回调被触发时，会同时触发该回调。
 * @list PusherCallback
 */
- (void)broadcastFinished;
@end

NS_ASSUME_NONNULL_END
