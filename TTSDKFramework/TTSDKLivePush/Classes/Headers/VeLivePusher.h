/*
 * Copyright (c) 2022 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher
*/

#import <Foundation/Foundation.h>
#import "VeLivePusherObserver.h"
#import "VeLivePusherDef.h"
#import "VeLiveMediaPlayer.h"
#import "VeLivePusherConfiguration.h"
#import "VeLiveDeviceManager.h"
#import "VeLiveVideoEffectManager.h"
#import "VeLiveMixerManager.h"

NS_ASSUME_NONNULL_BEGIN
/**
 * @locale zh
 * @type api
 * @brief 推流引擎类。
 */
/**
 * @locale en
 * @type api
 * @brief The live pusher.
 */
@interface VeLivePusher : NSObject

#pragma mark -- init/destroy

- (instancetype)init NS_UNAVAILABLE;

+ (instancetype)new NS_UNAVAILABLE;

/**
 * @locale zh
 * @type api
 * @brief 初始化推流器。
 * @list VeLivePusher
 * @order 0
 * @param config 推流配置类。详细信息请参见 [VeLivePusherConfiguration](155321#VeLivePusherConfiguration)。
 */
/**
 * @locale en
 * @type api
 * @brief Initializes the live pusher.
 * @param config The pusher configurations. See [VeLivePusherConfiguration](docs-broadcast-sdk-for-ios-type-definition#VeLivePusherConfiguration) for details.
 * @list VeLivePusher
 * @order 0
 */
- (instancetype)initWithConfig:(VeLivePusherConfiguration *)config NS_DESIGNATED_INITIALIZER;

/**
 * @locale zh
 * @type api
 * @brief 停止采集和推流，并销毁推流器。通常在调用 [stopPush](#VeLivePusher-stoppush) 结束推流后调用此方法进行清理。
 * @list VeLivePusher
 * @order 2
 */
/**
 * @locale en
 * @type api
 * @brief Stops capturing and pushing streams and destroys the live pusher. Call this method after [stopPush](#VeLivePusher-stoppush) is called.
 * @list VeLivePusher
 * @order 2
 */
- (void)destroy;

#pragma mark -- 监听代理
/**
 * @locale zh
 * @type api
 * @brief 设置推流器回调，通过设置回调，监听推流器的推流错误、状态、网络质量、设备、首帧等回调事件。
 * @notes <br>
 *     - 需要在创建推流引擎后，调用本方法；
 *     - 重复调用本方法，仅最后一次调用生效。
 * @list VeLivePusher
 * @order 4
 * @param observer 推流器回调对象，详细信息请参见 [VeLivePusherObserver](155319#VeLivePusherObserver)。
 */
/**
 * @locale en
 * @type api
 * @brief Sets an observer to listen for live pusher events, including errors, statuses, network quality, device information, and first frame rendering.
 * @param observer The observer. Refer to VeLivePusherObserver{@link #VeLivePusherObserver} for details.
 * @notes  <br>
 *      - This method must be called after the live pusher is created;
 *      - If you make multiple calls to this method, only the last call takes effect.
 * @list VeLivePusher
 * @order 4
 */
- (void)setObserver:(nullable id <VeLivePusherObserver>)observer;

/**
 * @locale zh
 * @type api
 * @brief 设置推流器周期性回调，用于定期获取推流状态信息。
 * @notes <br>
 *     - 需要在创建推流引擎后，调用本方法；
 *     - 重复调用本方法，仅最后一次调用生效。
 * @list VeLivePusher
 * @order 6
 * @param observer 推流器周期性回调对象，详细信息请参见 [VeLivePusherStatisticsObserver](155319#VeLivePusherStatisticsObserver)。
 * @param interval 周期性回调的时间间隔，单位为 s，默认值为 5。
 */
/**
 * @locale en
 * @type api
 * @brief Sets an observer to periodically report push-stream statistics.
 * @param observer The observer. Refer to VeLivePusherStatisticsObserver{@link #VeLivePusherStatisticsObserver} for details.
 * @param interval The time interval between two callbacks, in seconds. The default value is `5`.
 * @notes  <br>
 *      - This method must be called after the live pusher is created;
 *      - If you make multiple calls to this method, only the last call takes effect.
 * @list VeLivePusher
 * @order 6
 */
- (void)setStatisticsObserver:(nullable id <VeLivePusherStatisticsObserver>)observer interval:(int)interval;

/**
 * @locale zh
 * @type api
 * @brief 添加视频帧的监听回调，用于获取推流器输出的视频帧。
 * @list VeLivePusher
 * @order 51
 * @param listener 视频帧的监听回调，详细信息请参见 [VeLiveVideoFrameListener](155319#VeLiveVideoFrameListener)。
 * @return <br>
 *      - `0`：成功；
 *      - `≠0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Adds a video frame listener.
 * @param listener The listener. See VeLiveVideoFrameListener{@link #VeLiveVideoFrameListener} for details.
 * @list VeLivePusher
 * @order 51
 * @return  <br>
 *       - `0`: Success;
 *       - `≠0`: Failure.
 */
- (int)addVideoFrameListener:(id <VeLiveVideoFrameListener>)listener;

/**
 * @locale zh
 * @type api
 * @brief 移除已添加的视频帧监听回调。
 * @notes <br>
 *    如果没有添加过此监听回调或者监听回调已被移除，调用此方法将返回失败。
 * @list VeLivePusher
 * @order 52
 * @param listener 视频帧的监听回调，详细信息请参见 [VeLiveVideoFrameListener](155319#VeLiveVideoFrameListener)。
 * @return <br>
 *      - `0`：成功；
 *      - `<0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Removes the video frame listener.
 * @param listener The listener. See [VeLiveVideoFrameListener](broadcast-sdk-for-ios-callback#VeLiveVideoFrameListener) for details.
 * @notes  <br>
 *    Calling this method will return a failure if the listener has not been added or has been removed.
 * @list VeLivePusher
 * @order 52
 * @return  <br>
 *       - `0`: Success;
 *       - `<0`: Failure.
 */
- (int)removeVideoFrameListener:(id <VeLiveVideoFrameListener>)listener;

/**
 * @locale zh
 * @type api
 * @brief 添加音频帧的监听回调，用于获取推流器输出的音频帧。
 * @list VeLivePusher
 * @order 53
 * @param listener 音频帧监听回调，详细信息请参见 [VeLiveAudioFrameListener](155319#VeLiveAudioFrameListener)。
 * @return <br>
 *      - `0`：成功；
 *      - `<0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Adds an audio frame listener.
 * @list VeLivePusher
 * @order 53
 * @param listener The listener. See [VeLiveAudioFrameListener](docs-broadcast-sdk-for-ios-callback#VeLiveAudioFrameListener) for details.
 * @return  <br>
 *       - `0`: Success;
 *       - `<0`: Failure.
 */
- (int)addAudioFrameListener:(id <VeLiveAudioFrameListener>)listener;

/**
 * @locale zh
 * @type api
 * @brief 移除已添加的音频帧监听回调。
 * @notes <br>
 *    如果没有添加过此监听回调或者监听回调已被移除，调用此方法将返回失败。
 * @list VeLivePusher
 * @order 54
 * @param listener 音频帧的监听回调，详细信息请参见 [VeLiveAudioFrameListener](155319#VeLiveAudioFrameListener)。
 * @return <br>
 *      - `0`：成功；
 *      - `<0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Removes the audio frame listener.
 * @notes  <br>
 *    Calling this method will return a failure if the listener has not been added or has been removed.
 * @list VeLivePusher
 * @order 54
 * @param listener The listener. See [VeLiveAudioFrameListener](docs-broadcast-sdk-for-ios-callback#VeLiveAudioFrameListener) for details.
 * @return  <br>
 *       - `0`: Success;
 *       - `<0`: Failure.
 */
- (int)removeAudioFrameListener:(id <VeLiveAudioFrameListener>)listener;

/**
 * @locale zh
 * @type api
 * @brief 添加屏幕采集的监听。
 * @notes <br>
 *    如果没有添加过此监听回调或者监听回调已被移除，调用此方法将返回失败。
 * @list VeLivePusher
 * @param listener 屏幕采集事件监听回调，详细信息请参见 VeLiveScreenCaptureStatusObserver{@link #VeLiveScreenCaptureStatusObserver}
 * @param observer 录屏推流事件监听器。详情见 [VeLiveScreenCaptureStatusObserver](155319#VeLiveScreenCaptureStatusObserver)。
 * @order 5
 * @return <br>
 *      - `0`：成功；
 *      - `<0`：失败。
 */
/**
 * @locale en
 * @brief Sets the observer for screen capturing events.
 * @notes Calling this method will return a failure if the listener has not been added or has been removed.
 * @list VeLivePusher
 * @param observer The observer for screen capturing events. See [VeLiveScreenCaptureStatusObserver](docs-broadcast-sdk-for-ios-callback#VeLiveScreenCaptureStatusObserver) for details.
 * @order 5
 * @return - `0`: Success;
 *         - `<0`: Failure.
 */
- (int)setScreenCaptureObserver:(id <VeLiveScreenCaptureStatusObserver>)observer;

#pragma mark -- 推流相关API

/**
 * @locale zh
 * @type api
 * @brief 设置本地预览视图。如您对采集到的画面进行了美颜等处理，View 中显示的是美颜后的画面。
 * @list VeLivePusher
 * @order 7
 * @param view 本地预览视图。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the preview for the local camera. If beauty AR is applied to the captured video or if it undergoes any other processing, the preview will display the processed video.
 * @param view The preview view.
 * @list VeLivePusher
 * @order 7
 */
- (void)setRenderView:(nullable UIView *)view;

/**
 * @locale zh
 * @type api
 * @list VeLivePusher
 * @order 10
 * @brief 设置本地预览填充模式。
 * @param fillMode 本地预览填充模式，默认值为 `VeLivePusherRenderModeHidden`，即视频帧自适应画布的填充模式，详细信息请参见 [VeLivePusherRenderMode](155321#VeLivePusherRenderMode)。
 */
/**
 * @locale en
 * @type api
 * @list VeLivePusher
 * @order 10
 * @brief Sets the fill mode of the local preview.
 * @param fillMode The local preview fill mode is set to `VeLivePusherRenderModeHidden` by default, which means the video frame will adapt to the canvas fill mode. See [VeLivePusherRenderMode](docs-broadcast-sdk-for-ios-type-definition#VeLivePusherRenderMode) for details.
 */
- (void)setRenderFillMode:(VeLivePusherRenderMode)fillMode;

/**
 * @locale zh
 * @type api
 * @brief 开启/关闭镜像。该方法可用于配置预览和推流画面是否镜像。
 * @list VeLivePusher
 * @order 8
 * @param type 镜像类型，详细信息请参见 [VeLiveVideoMirrorType](155321#VeLiveVideoMirrorType)。
 * @param enable 是否开启镜像。<br>
 *               - `YES`：开启；
 *               - `NO`：关闭。
 */
/**
 * @locale en
 * @type api
 * @brief Enables or disables mirroring for the local preview and the streamed video.
 * @list VeLivePusher
 * @order 8
 * @param type Mirror mode. See [VeLiveVideoMirrorType](broadcast-sdk-for-ios-type-definition#VeLiveVideoMirrorType) for details.
 * @param enable Whether to enable mirroring.<br>
 *        - `YES`: Enable;
 *        - `NO`: Disable.
 */
- (void)setVideoMirror:(VeLiveVideoMirrorType)type enable:(BOOL)enable;

/**
 * @locale zh
 * @type api
 * @brief 获取指定镜像类型和采集类型下的视频镜像状态。适用于主播需要了解当前镜像状态的场景，例如直播前确认预览画面是否符合预期。
 * @list VeLivePusher
 * @order 9
 * @param mirrorType 镜像类型。详细信息请参见 [VeLiveVideoMirrorType](147521#VeLiveVideoMirrorType)。
 * @param captureType 视频采集类型。详细信息请参见 VeLiveVideoCaptureType{@link #VeLiveVideoCaptureType}。
 * @return 视频镜像状态。
 *     - `YES`：已开启镜像。
 *     - `NO`：未开启镜像。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the video mirror status for a specific mirror type and capture type. Suitable for scenarios where the host needs to know the current mirror status, such as confirming whether the preview screen meets expectations before going live.
 * @param mirrorType Mirror type. See [VeLiveVideoMirrorType](broadcast-sdk-for-android-type-definition#VeLiveVideoMirrorType) for details.
 * @param captureType Video capture type. See [VeLiveVideoCaptureType](broadcast-sdk-for-android-type-definition#VeLiveVideoCaptureType) for details.
 * @list VeLivePusher
 * @order 9
 * @return Mirror status.
 *     - `YES`: Mirror is enabled.
 *     - `NO`: Mirror is disabled.
 */
- (BOOL)isMirror:(VeLiveVideoMirrorType)mirrorType captureType:(VeLiveVideoCaptureType)captureType;
/**
 * @locale zh
 * @type api
 * @brief 开始推流。
 * @list VeLivePusher
 * @order 24
 * @param url 推流地址，用于将直播流推送到目标服务器。
 */
/**
 * @locale en
 * @type api
 * @brief Starts streaming.
 * @param url The push stream address.
 * @list VeLivePusher
 * @order 24
 */
- (void)startPush:(NSString *)url;

/**
 * @locale zh
 * @type api
 * @brief 开始推流，支持备用推流地址。
 * @notes <br>
 *    当数组中第一个推流地址不可用时，会自动切换到后面的备用推流地址继续推流。
 * @list VeLivePusher
 * @order 25
 * @param urls 推流地址列表，包含一个或多个推流地址。
 */
/**
 * @locale en
 * @type api
 * @brief Starts streaming with one or more push stream addresses.
 * @param urls A list of push stream addresses.
 * @notes  <br>
 *    When the first push stream address in the array is unavailable, the SDK will automatically switch to the subsequent addresses.
 * @list VeLivePusher
 * @order 25
 */
- (void)startPushWithUrls:(NSArray<NSString *> *)urls;

/**
 * @locale zh
 * @type api
 * @brief 停止推流。
 * @notes <br/>
 *        停止推流后，可以通过调用 [startPush:](#VeLivePusher-startpush) 或 [startPushWithUrls:](#VeLivePusher-startpushwithurls) 方法重新开始推流。
 * @list VeLivePusher
 * @order 26
 */
/**
 * @locale en
 * @type api
 * @brief Stops streaming.
 * @notes <br/>
 *        After you have stopped streaming, you can restart streaming by calling [startPush:](#VeLivePusher-startpush) or [startPushWithUrls:](#VeLivePusher-startpushwithurls).
 * @list VeLivePusher
 * @order 26
 */
- (void)stopPush;

/**
 * @locale zh
 * @type api
 * @brief 当前是否正在推流中，可用来查询推流器的当前状态。
 * @list VeLivePusher
 * @order 27
 * @return <br>
 *      是否正在推流。<br>
 *         - `YES`：正在推流中；
 *         - `NO`：已经停止推流。
 */
/**
 * @locale en
 * @type api
 * @brief Checks whether the streaming is currently ongoing. You can use this method to query the status of the live pusher.
 * @list VeLivePusher
 * @order 27
 * @return  <br>
 *      Whether the streaming is currently ongoing.<br>
 *          - `YES`: The streaming is currently ongoing;
 *          - `NO`: The streaming has stopped.
 */
- (BOOL)isPushing;

#pragma mark - 音视频采集
/**
 * @locale zh
 * @type api
 * @brief 开始视频采集。
 * @notes <br/>
 *        调用该接口后，可以通过调用接口 [stopVideoCapture](#VeLivePusher-stopvideocapture) 停止视频采集。
 * @list VeLivePusher
 * @order 11
 * @param type 视频采集类型，详细信息请参见 [VeLiveVideoCaptureType](155321#VeLiveVideoCaptureType)。
 */
/**
 * @locale en
 * @type api
 * @brief Starts video capture.
 * @param type The video capture type. See VeLiveVideoCaptureType{@link #VeLiveVideoCaptureType} for details.
 * @notes <br/>
 *        After calling this method, you can stop video capture by calling [stopVideoCapture](#VeLivePusher-stopvideocapture).
 * @list VeLivePusher
 * @order 11
 */
- (void)startVideoCapture:(VeLiveVideoCaptureType)type;

/**
 * @locale zh
 * @type api
 * @brief 停止视频采集。
 * @notes <br/>
 *         调用该接口后，可以通过调用接口 [startVideoCapture:](#VeLivePusher-startvideocapture) 开始视频采集。
 * @list VeLivePusher
 * @order 12
 */
/**
 * @locale en
 * @type api
 * @brief Stops video capture.
 * @notes <br/>
 *         After calling this method, you can start video capture by calling [startVideoCapture:](#VeLivePusher-startvideocapture).
 * @list VeLivePusher
 * @order 12
 */
- (void)stopVideoCapture;



/**
 * @locale zh
 * @type api
 * @brief 切换视频采集类型。
 * @notes <br/>
 *        该接口必须在调用接口 [startVideoCapture:](#VeLivePusher-startvideocapture) 后调用才能生效。
 * @list VeLivePusher
 * @order 13
 * @param type 视频采集类型，详细信息请参见 [VeLiveVideoCaptureType](155321#VeLiveVideoCaptureType)。
 */
/**
 * @locale en
 * @type api
 * @brief Switches the video capture type.
 * @notes <br/>
 *        This method must be called after [startVideoCapture:](#VeLivePusher-startvideocapture) is called.
 * @list VeLivePusher
 * @order 13
 * @param type The video capture type. See VeLiveVideoCaptureType{@link #VeLiveVideoCaptureType} for details.
 */
- (void)switchVideoCapture:(VeLiveVideoCaptureType)type;

/**
 * @locale zh
 * @type api
 * @brief 开始音频采集。
 * @notes <br/>
 *        调用该接口后，可以通过调用接口 [[stopAudioCapture](#VeLivePusher-stopaudiocapture) 停止音频采集。
 * @list VeLivePusher
 * @order 15
 * @param type 音频采集类型，详细信息请参见 [VeLiveAudioCaptureType](155321#VeLiveAudioCaptureType)。
 */
/**
 * @locale en
 * @type api
 * @brief Starts audio capture.
 * @param type The audio capture type. See VeLiveAudioCaptureType{@link #VeLiveAudioCaptureType} for details.
 * @notes <br/>
 *        After calling this method, you can stop audio capture by calling [stopAudioCapture](#VeLivePusher-stopaudiocapture).
 * @list VeLivePusher
 * @order 15
 */
- (void)startAudioCapture:(VeLiveAudioCaptureType)type;

/**
 * @locale zh
 * @type api
 * @brief 停止音频采集。
 * @notes <br/>
 *        调用该接口后，可以通过调用接口 [startAudioCapture:](#VeLivePusher-startaudiocapture) 开始音频采集。
 * @list VeLivePusher
 * @order 16
 */
/**
 * @locale en
 * @type api
 * @brief Stops audio capture.
 * @notes <br/>
 *        After calling this method, you can start audio capture by calling [startAudioCapture:](#VeLivePusher-startaudiocapture).
 * @list VeLivePusher
 * @order 16
 */
- (void)stopAudioCapture;

/**
 * @locale zh
 * @type api
 * @brief 切换音频采集类型。
 * @notes <br/>
 *        该接口必须在调用接口 [startAudioCapture:](#VeLivePusher-startaudiocapture) 后调用才能生效。
 * @list VeLivePusher
 * @order 17
 * @param type 音频采集类型，详细信息请参见 [VeLiveAudioCaptureType](155321#VeLiveAudioCaptureType)。
 */
/**
 * @locale en
 * @type api
 * @brief Switches audio capture type.
 * @param type The audio capture type. See VeLiveAudioCaptureType{@link #VeLiveAudioCaptureType} for details.
 * @notes <br/>
 *        This method must be called after [startAudioCapture:](#VeLivePusher-startaudiocapture) is called.
 * @list VeLivePusher
 * @order 17
 */
- (void)switchAudioCapture:(VeLiveAudioCaptureType)type;

/**
 * @locale zh
 * @type api
 * @brief 获取当前视频采集类型。
 * @list VeLivePusher
 * @order 14
 * @return <br>
 *      视频采集类型，详细信息请参见 VeLiveVideoCaptureType{@link #VeLiveVideoCaptureType}。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the current video capture type.
 * @list VeLivePusher
 * @order 14
 * @return <br/>
 *         The video capture type. See [VeLiveVideoCaptureType](docs-broadcast-sdk-for-ios-type-definition#VeLiveVideoCaptureType) for details.
 */
- (VeLiveVideoCaptureType)getCurrentVideoCaptureType;

/**
 * @locale zh
 * @type api
 * @brief 获取当前音频采集类型。
 * @list VeLivePusher
 * @order 18
 * @return <br>
 *      音频采集类型，详细信息请参见 VeLiveAudioCaptureType{@link #VeLiveAudioCaptureType}。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the current audio capture type.
 * @list VeLivePusher
 * @order 18
 * @return <br/>
 *         The audio capture type. See [VeLiveAudioCaptureType](docs-broadcast-sdk-for-ios-type-definition#VeLiveAudioCaptureType) for details.
 */
- (VeLiveAudioCaptureType)getCurrentAudioCaptureType;

/**
 * @locale zh
 * @type api
 * @brief 自定义静态图，适用于静态图推流采集类型。使用该接口时，需要将视频采集类型设置为 VeLiveVideoCaptureCustomImage，您可调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 方法，将 [VeLiveVideoCaptureType](155321#VeLiveVideoCaptureType) 设置为 VeLiveVideoCaptureCustomImage。
 * @list VeLivePusher
 * @order 19
 * @param image 静态图片，用于在静态图推流采集类型下设置静态图。
 */
/**
 * @locale en
 * @type api
 * @brief Sets a static image to push. When using this method, you must call [startVideoCapture:](#VeLivePusher-startvideocapture) and set [VeLiveVideoCaptureType](docs-broadcast-sdk-for-ios-type-definition#VeLiveVideoCaptureType) to `VeLiveVideoCaptureCustomImage`.
 * @list VeLivePusher
 * @order 19
 * @param image The static image to push.
 */
- (void)updateCustomImage:(UIImage *)image;

/**
 * @locale zh
 * @type api
 * @brief 设置静音。
 * @param mute 是否设置为静音。默认为 `NO`。<br>
 *             - `YES`：静音推流；
 *             - `NO`：正常推流。
 * @list VeLivePusher
 * @order 22
 */
/**
 * @locale en
 * @type api
 * @brief Sets whether to mute the stream.
 * @param mute Whether to mute the stream.<br>
 *              - `YES`: Mute;
 *              - `NO`: (Default) Do not mute.
 * @list VeLivePusher
 * @order 22
 */
- (void)setMute:(BOOL)mute;

/**
 * @locale zh
 * @type api
 * @brief 当前是否是静音状态。
 * @list VeLivePusher
 * @order 23
 * @return <br>
 *     - `YES`：当前是静音状态；
 *     - `NO`：当前非静音状态。
 */
/**
 * @locale en
 * @type api
 * @brief Checks whether the stream is muted.
 * @list VeLivePusher
 * @order 23
 * @return  <br>
 *      - `YES`: The stream is muted.
 *      - `NO`: The stream is not muted.
 */
- (BOOL)isMute;

#pragma mark -- 视频/音频质量
/**
 * @locale zh
 * @type api
 * @brief 设置推流视频编码参数。
 * @notes <br>
 *    该接口可在推流开始前或开始后调用。
 * @list VeLivePusher
 * @order 29
 * @param config 推流视频参数，支持设置推流视频分辨率、编码格式、目标码率和视频 GOP 大小等信息。详情请参见 [VeLiveVideoEncoderConfiguration](155321#VeLiveVideoEncoderConfiguration)。
 */
/**
 * @locale en
 * @type api
 * @brief Sets video encoding parameters for the pushed stream.
 * @param config The video encoding parameters, including the video resolution, encoding format, target bitrate, and GOP size. See VeLiveVideoEncoderConfiguration{@link #VeLiveVideoEncoderConfiguration} for details.
 * @notes  <br>
 *    This method can be called before or after live streaming starts.
 * @list VeLivePusher
 * @order 29
 */
- (void)setVideoEncoderConfiguration:(VeLiveVideoEncoderConfiguration *)config;

/**
 * @locale zh
 * @type api
 * @brief 设置推流音频编码参数。
 * @notes <br/>
 *        该接口需要在 [startPush:](#VeLivePusher-startpush) 或 [startPushWithUrls:](#VeLivePusher-startpushwithurls) 方法之前调用。
 * @list VeLivePusher
 * @order 28
 * @param config 推流音频编码参数，详情请参见 [VeLiveAudioEncoderConfiguration](155321#VeLiveAudioEncoderConfiguration)。
 */
/**
 * @locale en
 * @type api
 * @brief Sets audio encoding parameters for the pushed stream.
 * @param config The audio encoding parameters. See VeLiveAudioEncoderConfiguration{@link #VeLiveAudioEncoderConfiguration} for details.
 * @notes <br/>
 *        This method must be called before calling [startPush:](#VeLivePusher-startpush) or [startPushWithUrls:](#VeLivePusher-startpushwithurls).
 * @list VeLivePusher
 * @order 28
 */
- (void)setAudioEncoderConfiguration:(VeLiveAudioEncoderConfiguration *)config;

#pragma mark -- 录制文件

/**
 * @locale zh
 * @type api
 * @brief 开始本地文件录制。
 * @list VeLivePusher
 * @order 44
 * @param path 录制文件保存路径，不能为空。
 * @param config 文件录制设置，详情请参见 [VeLiveFileRecorderConfiguration](155321#VeLiveFileRecorderConfiguration)。
 * @param listener 本地文件录制的监听，详情请参见 [VeLiveFileRecordingListener](155319#VeLiveFileRecordingListener)。
 */
/**
 * @locale en
 * @type api
 * @brief Starts local recording.
 * @param path The directory for saving the recording file. You cannot leave this parameter empty.
 * @param config The recording configurations. See VeLiveFileRecorderConfiguration{@link #VeLiveFileRecorderConfiguration} for details.
 * @param listener The listener for recording events. See VeLiveFileRecordingListener{@link #VeLiveFileRecordingListener} for details.
 * @list VeLivePusher
 * @order 44
 */
- (void)startFileRecording:(NSString *)path config:(VeLiveFileRecorderConfiguration *)config listener:(id <VeLiveFileRecordingListener>)listener;

/**
 * @locale zh
 * @type api
 * @brief 停止本地文件录制。
 * @notes <br/>
 *        该接口需要在 [startFileRecording](#VeLivePusher-startfilerecording-config-listener) 方法之后调用。
 * @list VeLivePusher
 * @order 46
 */
/**
 * @locale en
 * @type api
 * @brief Stops local recording.
 * @notes <br/>
 *        This method must be called after calling [startFileRecording](#VeLivePusher-startfilerecording-config-listener).
 * @list VeLivePusher
 * @order 46
 */
- (void)stopFileRecording;

#pragma mark -- 高级设置

/**
 * @locale zh
 * @type api
 * @brief 获取相机设备管理对象 `VeLiveCameraDevice`。通过设备管理，您可以使用以下功能。
 *        - 控制闪光灯开关
 *        - 设置摄像头缩放比例
 *        - 设置自动对焦
 * @notes <br/>
 *        该接口需要在 [startVideoCapture:](#VeLivePusher-startvideocapture) 方法中设置 [VeLiveVideoCaptureType](155321#VeLiveVideoCaptureType) 为 `VeLiveVideoCaptureFrontCamera` 或 `VeLiveVideoCaptureBackCamera`。
 * @list VeLivePusher
 * @order 32
 * @return <br/>
 *          相机设备管理对象 [VeLiveCameraDevice](#VeLiveCameraDevice)。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the camera manager. With the camera manager, you can do the following:
 *         - Control the flashlight
 *         - Set the camera zoom
 *         - Set autofocus
 * @notes <br/>
 *        To use this method, you must first call [startVideoCapture:](#VeLivePusher-startvideocapture) and set [VeLiveVideoCaptureType](docs-broadcast-sdk-for-ios-type-definition#VeLiveVideoCaptureType) to `VeLiveVideoCaptureFrontCamera` or `VeLiveVideoCaptureBackCamera`.
 * @list VeLivePusher
 * @order 32
 * @return <br/>
 *          The camera manager. See [VeLiveCameraDevice](#VeLiveCameraDevice) for details.
 */
- (VeLiveCameraDevice *)getCameraDevice;

/**
 * @locale zh
 * @type api
 * @brief 获取音频模块管理对象。
 * @notes <br/>
 *        该接口需要在 [startAudioCapture:](#VeLivePusher-startaudiocapture) 方法中设置 [VeLiveAudioCaptureType](155321#VeLiveAudioCaptureType) 为 `VeLiveAudioCaptureMicrophone`。
 * @list VeLivePusher
 * @order 33
 * @return <br/>
 *         音频模块管理对象 [VeLiveAudioDevice](#VeLiveAudioDevice)。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the audio device manager.
 * @notes <br/>
 *        To use this method, you must first call [startAudioCapture:](#VeLivePusher-startaudiocapture) and set [VeLiveAudioCaptureType](docs-broadcast-sdk-for-ios-type-definition#VeLiveAudioCaptureType) to `VeLiveAudioCaptureMicrophone`.
 * @list VeLivePusher
 * @order 33
 * @return <br/>
 *         The audio device manager. See [VeLiveAudioDevice](#VeLiveAudioDevice) for details.
 */
- (VeLiveAudioDevice *)getAudioDevice;

/**
 * @locale zh
 * @type api
 * @brief 获取混流管理对象。
 * @list VeLivePusher
 * @order 30
 * @return <br/>
 *         混流管理对象 [VeLiveMixerManager](#VeLiveMixerManager)。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the audio and video mixer.
 * @list VeLivePusher
 * @order 30
 * @return <br/>
 *         The audio and video mixer. See [VeLiveMixerManager](#VeLiveMixerManager) for details.
 */
- (VeLiveMixerManager *)getMixerManager;

/**
 * @locale zh
 * @type api
 * @brief 获取视频特效管理对象 `VeLiveVideoEffectManager`。通过视频特效管理，您可以使用以下功能。
 *        - 设置美颜
 *        - 设置特效
 *        - 设置素材
 *        - 设置贴纸
 *        - 设置滤镜
 * @notes <br/>
 *        该接口需要集成智能美化特效 SDK 后才能使用。
 * @list VeLivePusher
 * @order 31
 * @return <br/>
 *         视频特效管理对象 [VeLiveVideoEffectManager](#VeLiveVideoEffectManager)。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the special effects manager. With the special effects manager, you can do the following:
 *         - Set beauty AR
 *         - Set special effects
 *         - Set materials
 *         - Set stickers
 *         - Set filters
 * @notes  <br>
 *    You must first integrate the BytePlus Effects SDK before calling this method.
 * @list VeLivePusher
 * @order 31
 * @return <br/>
 *         The special effects manager. See [VeLiveVideoEffectManager](#VeLiveVideoEffectManager) for details.
 */
- (VeLiveVideoEffectManager *)getVideoEffectManager;

/**
 * @locale zh
 * @type api
 * @brief 创建播放器。
 * @list VeLivePusher
 * @order 3
 * @return <br/>
 *         播放器管理对象 [VeLiveMediaPlayer](#VeLiveMediaPlayer)。
 */
/**
 * @locale en
 * @type api
 * @brief Creates the media player.
 * @list VeLivePusher
 * @order 3
 * @return <br/>
 *         The media player. See [VeLiveMediaPlayer](#VeLiveMediaPlayer) for details.
 */
- (VeLiveMediaPlayer *)createPlayer;

/**
 * @locale zh
 * @type api
 * @brief 自定义视频处理。
 * @param filter 视频帧滤镜对象 VeLiveVideoFrameFilter{@link #VeLiveVideoFrameFilter}。
 * @list VeLivePusher
 * @order 36
 */
/**
 * @locale en
 * @type api
 * @brief Sets a protocol for custom video processing.
 * @param filter The protocol for custom video processing. See VeLiveVideoFrameFilter{@link #VeLiveVideoFrameFilter} for details.
 * @list VeLivePusher
 * @order 36
 */
- (void)setVideoFrameFilter:(nullable id <VeLiveVideoFrameFilter>)filter;

/**
 * @locale zh
 * @type api
 * @brief 自定义音频处理。
 * @param filter 音频帧滤镜对象 VeLiveAudioFrameFilter{@link #VeLiveAudioFrameFilter}。
 * @list VeLivePusher
 * @order 40
 */
/**
 * @locale en
 * @type api
 * @brief Sets custom audio processing.
 * @param filter The audio filter. See VeLiveAudioFrameFilter{@link #VeLiveAudioFrameFilter} for details.
 * @list VeLivePusher
 * @order 40
 */
- (void)setAudioFrameFilter:(nullable id <VeLiveAudioFrameFilter>)filter;

/**
 * @locale zh
 * @type api
 * @brief 设置推流视频帧朝向。默认为竖屏推流。
 * @list VeLivePusher
 * @param orientation 视频帧朝向。
 * @order 9
 */
/**
 * @locale en
 * @type api
 * @brief Sets the orientation of the pushed video frame. The default orientation is portrait.
 * @list VeLivePusher
 * @param orientation The orientation of the pushed video frame.
 * @order 9
 */
- (void)setOrientation:(UIInterfaceOrientation)orientation;

/**
 * @locale zh
 * @type api
 * @brief 设置推流水印。
 * @list VeLivePusher
 * @order 35
 * @param image 水印图片。取值为 null 时，表示禁用水印。
 * @param x 水印的水平偏移量，即水印图片相对视频流左上角的横向偏移与视频流宽度的比值，取值范围为 [0.0,1.0]。
 * @param y 水印的垂直偏移量，即水印图片相对视频流左上角的纵向偏移与视频流高度的比值，取值范围为 [0.0,1.0]。
 * @param scale 水印图片的缩放比例，取值范围为 [0.0,1.0]。
 * @return <br>
 *     - `0`：水印设置成功；
 *     - `<0`：水印设置失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets a watermark for the pushed stream.
 * @param image The watermark image. Setting it to null means disabling watermarking.
 * @param x The horizontal offset of the watermark, which represents the ratio of the distance between the left edge of the watermark and the left edge of the video to the width of the video. The value range is [0.0,1.0].
 * @param y The vertical offset of the watermark, which represents the ratio of the distance between the top edge of the watermark and the top edge of the video to the height of the video. The value range is [0.0,1.0].
 * @param scale The uniform scaling of the watermark. The value range is [0.0,1.0].
 * @list VeLivePusher
 * @order 35
 * @return  <br>
 *     - `0`: Success;
 *     - `<0`: Failure.
 */
- (int)setWatermark:(nullable UIImage *)image x:(float)x y:(float)y scale:(float)scale;

/**
 * @locale zh
 * @type api
 * @brief 视频截图。
 * @list VeLivePusher
 * @order 34
 * @param listener 截图监听对象，详情请参见 [VeLiveSnapshotListener](155319#VeLiveSnapshotListener)。
 */
/**
 * @locale en
 * @type api
 * @brief Takes a screenshot.
 * @param listener The listener for the screenshot. See VeLiveSnapshotListener{@link #VeLiveSnapshotListener} for details.
 * @list VeLivePusher
 * @order 34
 */
- (void)snapshot:(id <VeLiveSnapshotListener>)listener;

/**
 * @locale zh
 * @type api
 * @brief 通过视频帧发送 SEI 消息。
 * @notes <br/>
 *        - 该接口需要在调用 [startPush:](#VeLivePusher-startpush) 或 [startPushWithUrls:](#VeLivePusher-startpushwithurls) 方法之后调用。
 *        - 在调用本接口发送 SEI 消息时，必须确保当前有可用的视频帧：
 *            - 使用外部设备或源采集视频时，如果应用切换到后台，您需要自行管理视频帧的生成或获取，或调用 `switchVideoCapture()`，将采集类型切换为 `VeLiveVideoCaptureCustomImage`、`VeLiveVideoCaptureLastFrame` 或 `VeLiveVideoCaptureDummyFrame`，以确保 SEI 消息能够正常发送。
 *            - 使用前置或后置摄像头采集视频时，如果应用切换到后台，需要调用 `switchVideoCapture()`，并将采集类型切换为 `VeLiveVideoCaptureCustomImage`、`VeLiveVideoCaptureLastFrame` 或 `VeLiveVideoCaptureDummyFrame`，以保证 SEI 消息的发送。
 * @list VeLivePusher
 * @order 41
 * @param key SEI 消息为 JSON 格式的字符串。此参数为 JSON 结构中的 Key。
 * @param value SEI 消息为 JSON 格式的字符串。此参数为 JSON 结构中的 Value。
 * @param repeat 消息发送重复的次数。例如，`repeat` 取值为 20，`isKeyFrame` 取值为 YES，则会在调用该方法后连续 20 个关键帧中添加 SEI 消息。
 * @param isKeyFrame 是否仅在关键帧中包含 SEI 消息。<br>
 *        - `YES`：仅在关键帧中包含；
 *        - `NO`：所有帧中均包含。
 * @param allowsCovered 是否允许覆盖。<br>
 *        - `YES`：允许；
 *        - `NO`：不允许。
 * @return <br>
 *     - `0`：成功；
 *     - `<0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sends an SEI message through the video frame. The SEI messages are strings in JSON format.
 * @param key The JSON key.
 * @param value The JSON value.
 * @param repeat The number of times the message is sent. For example, if you set `repeat` to `20` and set `isKeyFrame` to `YES`, the SDK will add the SEI message to 20 consecutive key frames starting from the time the method is called.
 * @param isKeyFrame Whether to add the SEI message to key frames only. <br>
 *         - `YES`: Add the SEI message to key frames only.
 *         - `NO`: Add the SEI message to all types of frames.
 * @param allowsCovered Whether to allow overwriting. <br>
 *         - `YES`: Allow overwriting.
 *         - `NO`: Do not allow overwriting.
 * @notes <br/>
 *        - This method must be called after calling [startPush:](#VeLivePusher-startpush) or [startPushWithUrls:](#VeLivePusher-startpushwithurls).
 *        - When calling this method to send SEI messages, you must ensure that a valid video frame is available:
 *            - When capturing video from an external device or source: If the application switches to the background, you need to manage the generation or retrieval of video frames manually, or call `switchVideoCapture()` to change the capture type to `VeLiveVideoCaptureCustomImage`, `VeLiveVideoCaptureLastFrame`, or `VeLiveVideoCaptureDummyFrame` to ensure the SEI message is sent properly.
 *            - When capturing video using the front or rear camera: If the application switches to the background, you need to call `switchVideoCapture()` and set the capture type to `VeLiveVideoCaptureCustomImage`, `VeLiveVideoCaptureLastFrame`, or `VeLiveVideoCaptureDummyFrame` to ensure the SEI message is sent.
 * @list VeLivePusher
 * @order 41
 * @return  <br>
 *      - `0`: Success;
 *      - `<0`: Failure.
 */
- (int)sendSeiMessage:(NSString *)key value:(nullable id)value repeat:(int)repeat isKeyFrame:(BOOL)isKeyFrame allowsCovered:(BOOL)allowsCovered;

/**
 * @locale zh
 * @type api
 * @brief 推送外部视频帧数据。
 * @notes <br/>
 *        该接口需要在 [startVideoCapture:](#VeLivePusher-startvideocapture) 方法中设置 [VeLiveVideoCaptureType](155321#VeLiveVideoCaptureType) 为 VeLiveVideoCaptureExternal。
 * @list VeLivePusher
 * @order 37
 * @param frame 视频帧的数据信息，详情请参见 [VeLiveVideoFrame](155321#VeLiveVideoFrame)。
 * @return <br>
 *     - `0`：成功；
 *     - `<0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Pushes an external video frame.
 * @notes <br/>
 *        Before calling this method, you must first call [startVideoCapture:](#VeLivePusher-startvideocapture) and set [VeLiveVideoCaptureType](docs-broadcast-sdk-for-ios-type-definition#VeLiveVideoCaptureType) to `VeLiveVideoCaptureExternal`.
 * @list VeLivePusher
 * @order 37
 * @param frame The external video frame. See VeLiveVideoFrame{@link #VeLiveVideoFrame} for details.
 * @return  <br>
 *      - `0`: Success;
 *      - `<0`: Failure.
 */
- (int)pushExternalVideoFrame:(VeLiveVideoFrame *)frame;

/**
 * @locale zh
 * @type api
 * @brief 推送外部视频编码数据。
 * @notes <br/>
 *        该接口需要在 [startVideoCapture:](#VeLivePusher-startvideocapture) 方法中设置 [VeLiveVideoCaptureType](155321#VeLiveVideoCaptureType) 为 VeLiveVideoCaptureFrontCamera 或 VeLiveVideoCaptureExternal。
 * @list VeLivePusher
 * @order 38
 * @param encodeFrame 视频编码帧的数据信息，详情请参见 [VeLiveVideoEncodeFrame](155321#VeLiveVideoEncodeFrame)。
 * @return <br>
 *     - `0`：成功；
 *     - `<0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Pushes an external encoded video frame.
 * @notes <br/>
 *        Before calling this method, you must first call [startVideoCapture:](#VeLivePusher-startvideocapture) and set [VeLiveVideoCaptureType](docs-broadcast-sdk-for-ios-type-definition#VeLiveVideoCaptureType) to `VeLiveVideoCaptureFrontCamera` or `VeLiveVideoCaptureExternal`.
 * @list VeLivePusher
 * @order 38
 * @param encodeFrame The external encoded video frame. See VeLiveVideoEncodeFrame{@link #VeLiveVideoEncodeFrame} for details.
 * @return  <br>
 *      - `0`: Success;
 *      - `<0`: Failure.
 */
- (int)pushExternalVideoEncodeFrame:(VeLiveVideoEncodeFrame *)encodeFrame;

/**
 * @locale zh
 * @type api
 * @brief 推送外部音频帧数据。
 * @notes <br/>
 *        该接口需要在 [startAudioCapture:](#VeLivePusher-startaudiocapture) 方法中设置 [VeLiveAudioCaptureType](155321#VeLiveAudioCaptureType) 为 VeLiveAudioCaptureExternal。
 * @list VeLivePusher
 * @order 39
 * @param frame 外部音频数据。详情请参见 [VeLiveAudioFrame](155321#VeLiveAudioFrame)。
 * @return <br>
 *      - `0`：成功；
 *      - `<0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Pushes an external audio frame.
 * @param frame The external audio frame. See VeLiveAudioFrame{@link #VeLiveAudioFrame} for details.
 * @notes <br/>
 *        To use this method, you must first call [startAudioCapture:](#VeLivePusher-startaudiocapture) and set [VeLiveAudioCaptureType](docs-broadcast-sdk-for-ios-type-definition#VeLiveAudioCaptureType) to `VeLiveAudioCaptureExternal`.
 * @list VeLivePusher
 * @order 39
 * @return  <br>
 *       - `0`: Success;
 *       - `<0`: Failure.
 */
- (int)pushExternalAudioFrame:(VeLiveAudioFrame *)frame;

/**
 * @locale zh
 * @type api
 * @brief 高级配置。您可通过提交工单联系[技术支持](https://console.volcengine.com/workorder/create?step=3&SubProductID=P00000076)，了解配置方法。
 * @list VeLivePusher
 * @order 42
 * @param key 推流高级配置为 JSON 格式的字符串，此参数为 JSON 结构中的 Key。
 * @param value 推流高级配置为 JSON 格式的字符串，此参数为 JSON 结构中的 Value。建议传入 NSDictionary 或者 NSString 对象。
 * @return <br>
 *     - `0`：成功；
 *     - `-1`：失败，参数错误。
 */
/**
 * @locale en
 * @type api
 * @brief Set advanced configurations. You can [create a ticket](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) to contact BytePlus technical support for more information about how to use this method.
 * @param key The JSON key.
 * @param value The JSON value. We recommend that you set it to an NSDictionary or NSString object.
 * @list VeLivePusher
 * @order 42
 * @return  <br>
 *      - `0`: Success;
 *      - `-1`: Failure.
 */
- (int)setProperty:(NSString *)key value:(id)value;

/**
 * @locale zh
 * @type api
 * @brief 强制请求 IDR 帧，发起请求以编码一个新的 IDR 帧。
 * @notes <br/>
 *        该接口需要在调用 [startPush:](#VeLivePusher-startpush) 或 [startPushWithUrls:](#VeLivePusher-startpushwithurls) 方法之后调用。
 * @list VeLivePusher
 * @order 49
 */
/**
 * @locale en
 * @type api
 * @brief Request to encode a new IDR frame.
 * @notes <br/>
 *        This method must be called after calling [startPush:](#VeLivePusher-startpush) or [startPushWithUrls:](#VeLivePusher-startpushwithurls).
 * @list VeLivePusher
 * @order 49
 */
- (void)requestIDRFrame;

/**
 * @locale zh
 * @type api
 * @brief 设置 opengl 的版本号，默认值为 `3`。
 * @param version opengl 版本号，支持的取值包括 `2` 和 `3`，分别对应 OpenGL 2.0 和 3.0 版本。
 * @list VeLivePusher
 * @order 47
 */
/**
 * @locale en
 * @type api
 * @brief Sets the version number of OpenGL.
 * @param version The version number of OpenGL. Supported values include `2` and `3`， which correspond to OpenGL 2.0 and 3.0 respectively. The default value is `3`.
 * @list VeLivePusher
 * @order 47
 */
- (void)setEGLVersion:(int)version;

/**
 * @locale zh
 * @type api
 * @brief 获取 EAGL 的上下文，这是在多线程环境下用于共享的上下文。
 * @list VeLivePusher
 * @order 48
 * @return <br>
 *    EAGL 的上下文。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the context of EAGL. This context is shared across threads.
 * @list VeLivePusher
 * @order 48
 * @return  <br>
 *    The EAGL context.
 */
- (EAGLContext *)getEGLContext;

#pragma mark -- 日志设置及其他
/**
 * @locale zh
 * @type api
 * @hidden
 * @brief 获取当前 SDK 版本号。
 * @order 47
 * @return <br>
 *    当前 SDK 版本号。
 */
/**
 * @locale en
 * @type api
 * @hidden
 * @brief Gets the version number of the current SDK.
 * @order 47
 * @return  <br>
 *    The version number of the current SDK.
 */
+ (NSString *)getVersion;

/**
 * @locale zh
 * @hidden
 * @type api
 * @brief 设置打印日志的级别。
 * @param logConfig 日志级别，默认值为 `VeLivePusherLogLevelInfo`。详情请参见 [VeLivePusherLogLevel](155321#VeLivePusherLogLevel)。
 */
/**
 * @locale en
 * @hidden
 * @type api
 * @brief Sets the output log level.
 * @param logConfig The log level. See [VeLivePusherLogLevel](broadcast-sdk-for-ios-type-definition#VeLivePusherLogLevel) for details. The default value is `VeLivePusherLogLevelInfo`.
 */
+ (BOOL)setLogConfig:(nonnull VeLivePusherLogConfig *)logConfig;

/**
 * @locale zh
 * @type api
 * @brief 设置输出到控制台的日志等级。
 * @list VeLivePusher
 * @order 50
 * @param level 输出的日志级别，默认值为 `VeLivePusherLogLevelNone`，表示关闭日志。级别详情请参见 [VeLivePusherLogLevel](155321#VeLivePusherLogLevel)。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the log level sent to the console.
 * @param level The log level. See [VeLivePusherLogLevel](broadcast-sdk-for-ios-type-definition#VeLivePusherLogLevel) for details. The default value is `VeLivePusherLogLevelNone`, which means turning off logging.
 * @list VeLivePusher
 * @order 50
 */
+ (void)setLogLevel:(VeLivePusherLogLevel)level;
@end

NS_ASSUME_NONNULL_END
