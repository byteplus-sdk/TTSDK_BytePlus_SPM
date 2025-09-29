/*
 * Copyright (c) 2022 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher Audio Effect Manager
*/

#import <Foundation/Foundation.h>


@class VeLiveVideoFrame;
@class VeLiveAudioFrame;

NS_ASSUME_NONNULL_BEGIN

/**
 * @locale zh
 * @type callback
 * @brief 播放器音视频帧回调。通过该回调，您可以获取音频和视频帧的数据。
 */
/**
 * @locale en
 * @type callback
 * @brief Listener for audio and video frames of the media player.
 */
@protocol VeLiveMediaPlayerFrameListener <NSObject>

/**
 * @locale zh
 * @type callback
 * @brief 播放器视频帧回调。当完成一个新的视频帧的解码后，触发该回调。
 * @param videoFrame 视频帧数据，包含了帧的时间戳和格式等信息，详情请参见 [VeLiveVideoFrame](155321#VeLiveVideoFrame)。
 * @list PusherCallback
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the media player decodes a video frame.
 * @param videoFrame The video frame data, including the timestamp, pixel format, and other information. See [VeLiveVideoFrame](broadcast-sdk-for-ios-type-definition#VeLiveVideoFrame) for details.
 * @list PusherCallback
 */
- (void)onVideoFrame:(VeLiveVideoFrame *)videoFrame;

/**
 * @locale zh
 * @type callback
 * @brief 播放器音频帧回调。
 * @param audioFrame 音频帧，详情请参见 [VeLiveAudioFrame](155321#VeLiveAudioFrame)。
 * @list PusherCallback
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the media player decodes an audio frame.
 * @param audioFrame The audio frame data. See [VeLiveAudioFrame](broadcast-sdk-for-ios-type-definition#VeLiveAudioFrame) for details.
 * @list PusherCallback
 */
- (void)onAudioFrame:(VeLiveAudioFrame *)audioFrame;
@end

/**
 * @locale zh
 * @type callback
 * @brief 播放器播放回调。通过该回调，您可以获取与播放相关的事件和通知。
 */
/**
 * @locale en
 * @type callback
 * @brief Listener for playback-related events of the media player.
 */
@protocol VeLiveMediaPlayerListener <NSObject>

/**
 * @locale zh
 * @type callback
 * @brief 开始播放的回调。
 * @list PusherCallback
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the playback starts.
 * @list PusherCallback
 */
- (void)onStart;

/**
 * @locale zh
 * @type callback
 * @brief 播放进度的回调，每 100ms 触发一次。
 * @param timeMS 播放进度，单位为 ms。
 * @list PusherCallback
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs every 100 ms to report the playback progress.
 * @param timeMS The playback progress, in milliseconds.
 * @list PusherCallback
 */
- (void)onProgress:(long)timeMS;

/**
 * @locale zh
 * @type callback
 * @brief 停止播放的回调。
 * @list PusherCallback
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when the playback stops.
 * @list PusherCallback
 */
- (void)onStop;

/**
 * @locale zh
 * @type callback
 * @brief 返错误状态的回调。
 * @param error 错误消息。
 * @list PusherCallback
 */
/**
 * @locale en
 * @type callback
 * @brief Occurs when an error occurs in the media player.
 * @param error The error message.
 * @list PusherCallback
 */
- (void)onError:(NSError *)error;
@end

/**
 * @locale zh
 * @type api
 * @brief 媒体播放器对象。
 */
/**
 * @locale en
 * @type api
 * @brief The media player.
 */
@interface VeLiveMediaPlayer : NSObject

/**
 * @locale zh
 * @type api
 * @brief 设置文件路径。支持的文件格式包括 MP3、AAC、M4A、WAV。
 * @list VeLiveMediaPlayer
 * @order 1
 * @param url 文件路径。
 * @return <br>
 *        - `0`：成功；
 *        - `≠0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the file path. Supported file formats include MP3, AAC, M4A, and WAV.
 * @param url The file path.
 * @list VeLiveMediaPlayer
 * @order 1
 * @return - `0`: Success;
 *         - `≠0`: Failure.
 */
- (int)prepare:(NSString *)url;

/**
 * @locale zh
 * @type api
 * @brief 销毁播放器实例。
 * @list VeLiveMediaPlayer
 * @order 3
 */
/**
 * @locale en
 * @type api
 * @brief Destroys the media player instance.
 * @list VeLiveMediaPlayer
 * @order 3
 */
- (void)destroy;

/**
 * @locale zh
 * @type api
 * @brief 设置播放状态的监听。
 * @notes 重复调用本方法，仅最后一次调用生效。
 * @list VeLiveMediaPlayer
 * @order 4
 * @param listener 播放状态监听。详情请参见 [VeLiveMediaPlayerListener](155319#VeLiveMediaPlayerListener)。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the observer for playback statuses.
 * @param listener The observer that listens for playback statuses. See [VeLiveMediaPlayerListener](broadcast-sdk-for-ios-callback#VeLiveMediaPlayerListener) for details.
 * @notes If you make multiple calls to this method, only the last call takes effect.
 * @list VeLiveMediaPlayer
 * @order 4
 */
- (void)setListener:(nullable id <VeLiveMediaPlayerListener>)listener;

/**
 * @locale zh
 * @type api
 * @brief 设置音视频帧回调的监听。
 * @notes <br>
 *      重复调用本方法，仅最后一次调用生效。
 * @list VeLiveMediaPlayer
 * @order 5
 * @param listener 音视频帧回调监听。详情请参见 [VeLiveMediaPlayerFrameListener](155319#VeLiveMediaPlayerFrameListener)。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the observer for audio and video frames.
 * @param listener The observer that listens for audio and video frames. See [VeLiveMediaPlayerFrameListener](broadcast-sdk-for-ios-callback#VeLiveMediaPlayerFrameListener) for details.
 * @notes  <br>
 *      If you make multiple calls to this method, only the last call takes effect.
 * @list VeLiveMediaPlayer
 * @order 5
 */
- (void)setFrameListener:(nullable id <VeLiveMediaPlayerFrameListener>)listener;

/**
 * @locale zh
 * @type api
 * @brief 开启/关闭音频是否混音到直播流。
 * @param enable 开启/关闭，默认为 `NO`。 <br>
 *        - `YES`：开启；
 *        - `NO`：关闭。
 * @list VeLiveMediaPlayer
 * @order 6
 */
/**
 * @locale en
 * @type api
 * @brief Enables or disables mixing the audio to the live stream.
 * @param enable Whether to enable or disable mixing the audio to the live stream. <br>
 *         - `YES`: Enable;
 *         - `NO`: (Default) Disable.
 * @list VeLiveMediaPlayer
 * @order 6
 */
- (void)enableMixer:(BOOL)enable;

/**
 * @locale zh
 * @type api
 * @brief 开启/关闭自动音量均衡。
 * @list VeLiveMediaPlayer
 * @order 7
 * @param sourceLufs 源响度。
 * @param targetLufs 目标响度。
 */
/**
 * @locale en
 * @type api
 * @brief Enables or disables automatic volume equalization.
 * @param sourceLufs The source volume.
 * @param target The target volume.
 * @list VeLiveMediaPlayer
 * @order 7
 * @param targetLufs The target volume.
 */
- (void)enableAutoEq:(float)sourceLufs targetLufs:(float)targetLufs;

/**
 * @locale zh
 * @type api
 * @brief 支持 MP4 格式的视频渲染。
 * @param view 渲染视图。
 * @list Pusher
 * @order 93
 */
/**
 * @locale en
 * @type api
 * @brief Sets the view for rendering the video. Supports MP4 format.
 * @param view The view used by the media player to render video.
 * @list Pusher
 * @order 93
 */
- (void)setRenderView:(UIView *)view;

/**
 * @locale zh
 * @type api
 * @brief 设置是否循环播放。
 * @param enable 是否循环播放。默认为 `NO`。<br>
 *               - `YES`：循环播放；
 *               - `NO`：不循环播放。
 * @list VeLiveMediaPlayer
 * @order 8
 */
/**
 * @locale en
 * @type api
 * @brief Sets whether to loop the media file.
 * @param enable Whether to loop the media file. <br>
 *                - `YES`: Loop.
 *                - `NO`: (Default) Do not loop.
 * @list VeLiveMediaPlayer
 * @order 8
 */
- (void)enableBGMLoop:(BOOL)enable;

/**
 * @locale zh
 * @type api
 * @brief 开始播放。
 * @notes <br/>
 *        - 需要在调用 [prepare:](#VeLiveMediaPlayer-prepare) 设置文件路径后，调用本方法；
 *        - 此方法为异步操作。当 SDK 收到开始播放 [onStart](155319#VeLiveMediaPlayerListener-onstart) 的回调后，开始播放。
 * @list VeLiveMediaPlayer
 * @order 9
 * @return <br>
 *        - `0`：成功；
 *        - `≠0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Starts playback.
 * @notes <br/>
 *        - This method must be called after you call [prepare:](#VeLiveMediaPlayer-prepare) to set the file path.
 *        - This method is an asynchronous operation. The media player starts playback when the [onStart](docs-broadcast-sdk-for-ios-callback#VeLiveMediaPlayerListener-onstart) callback is triggered.
 * @list VeLiveMediaPlayer
 * @order 9
 * @return  <br>
 *         - `0`: Success;
 *         - `≠0`: Failure.
 */
- (int)start;

/**
 * @locale zh
 * @type api
 * @brief 停止播放。
 * @notes <br/>
 *        需要在调用 [start](#VeLiveMediaPlayer-start) 开始播放后，调用本方法。
 * @list VeLiveMediaPlayer
 * @order 10
 * @return <br>
 *        - `0`：成功；
 *        - `≠0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Stops playback.
 * @notes <br/>
 *        This method must be called after you call [start](#VeLiveMediaPlayer-start) to start playback.
 * @list VeLiveMediaPlayer
 * @order 10
 * @return  <br>
 *         - `0`: Success;
 *         - `≠0`: Failure.
 */
- (int)stop;

/**
 * @locale zh
 * @type api
 * @brief 暂停播放。
 * @notes <br/>
 *        需要在调用 [start](#VeLiveMediaPlayer-start) 开始播放后，调用本方法。
 * @list VeLiveMediaPlayer
 * @order 11
 */
/**
 * @locale en
 * @type api
 * @brief Pauses playback.
 * @notes <br/>
 *        This method must be called after you call [start](#VeLiveMediaPlayer-start) to start playback.
 * @list VeLiveMediaPlayer
 * @order 11
 */
- (void)pause;

/**
 * @locale zh
 * @type api
 * @brief 恢复播放。
 * @notes <br/>
 *        需要在调用 [pause](#VeLiveMediaPlayer-pause) 暂停播放后，调用本方法。
 * @list VeLiveMediaPlayer
 * @order 12
 */
/**
 * @locale en
 * @type api
 * @brief Resumes playback.
 * @notes <br/>
 *        This method must be called after you call [pause](#VeLiveMediaPlayer-pause) to pause playback.
 * @list VeLiveMediaPlayer
 * @order 12
 */
- (void)resume;

/**
 * @locale zh
 * @type api
 * @brief 设置播放进度。
 * @list VeLiveMediaPlayer
 * @order 13
 * @param pos 播放时间，单位为 ms。
 * @return <br>
 *        - `0`：成功；
 *        - `≠0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the playback progress.
 * @param pos The playback progress, in milliseconds.
 * @list VeLiveMediaPlayer
 * @order 13
 * @return  <br>
 *         - `0`: Success;
 *         - `≠0`: Failure.
 */
- (int)seek:(long)pos;

/**
 * @locale zh
 * @type api
 * @brief 获取文件的总时长，单位为 ms。
 * @notes <br/>
 *        需要在调用 [start](#VeLiveMediaPlayer-start) 开始播放后，调用本方法。
 * @list VeLiveMediaPlayer
 * @order 2
 * @return <br>
 *     - `>0`：成功，音频文件时长；
 *     - `≤0`：失败。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the duration of the media file.
 * @notes <br/>
 *        This method must be called after you call [start](#VeLiveMediaPlayer-start) to start playback.
 * @list VeLiveMediaPlayer
 * @order 2
 * @return  <br>
 *      - `>0`: The duration of the media file, in milliseconds.
 *      - `≤0`: Failure.
 */
- (long)getDuration;

/**
 * @locale zh
 * @type api
 * @brief 设置播放音频的音量。
 * @list VeLiveMediaPlayer
 * @order 14
 * @param volume 播放音频音量，取值范围为 [0.0,4.0]。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the playback volume.
 * @param volume The playback volume. The value range is [0.0, 4.0].
 * @list VeLiveMediaPlayer
 * @order 14
 */
- (void)setBGMVolume:(float)volume;

/**
 * @locale zh
 * @type api
 * @brief 设置音频采集音量。
 * @notes <br/>
 *        需要在调用 [start](#VeLiveMediaPlayer-start) 开始播放背景音乐后，调用本方法。
 * @list VeLiveMediaPlayer
 * @order 15
 * @param volume 音频采集音量，取值范围为 [0.0,4.0]。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the audio capture volume.
 * @param volume The audio capture volume. The value range is [0.0, 4.0].
 * @notes <br/>
 *        This method must be called after you call [start](#VeLiveMediaPlayer-start) to start playing background music.
 * @list VeLiveMediaPlayer
 * @order 15
 */
- (void)setVoiceVolume:(float)volume;

@end

NS_ASSUME_NONNULL_END
