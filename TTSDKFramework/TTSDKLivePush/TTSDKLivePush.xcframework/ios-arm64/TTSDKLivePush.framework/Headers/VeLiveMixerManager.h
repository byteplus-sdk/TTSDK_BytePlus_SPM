/*
 * Copyright (c) 2022 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher Mixer Manager
*/

#import <Foundation/Foundation.h>
#import "VeLivePusherDef.h"

/**
 * @locale zh
 * @type keytype
 * @brief 视频混流设置。包含视频流 ID、位置、大小、透明度、层级和渲染模式等属性。
 */
/**
 * @locale en
 * @type keytype
 * @brief Video mixing configurations, including video stream ID, position, size, transparency, and other properties.
 */
@interface VeLiveMixVideoLayout : NSObject

/**
 * @locale zh
 * @brief 视频流 ID，唯一标识，用于区分不同的视频流。
 */
/**
 * @locale en
 * @brief The unique identifier for a video stream.
 */
@property (nonatomic, assign) int streamId;

/**
 * @locale zh
 * @brief 视频流对应区域左上角的横坐标，该坐标是相对整体画面的归一化比例，取值的范围为 [0.0,1.0]。
 */
/**
 * @locale en
 * @brief The horizontal offset, which represents the ratio of the distance between the left edge of the video and the left edge of the screen to the width of the screen. The value range is [0.0,1.0], where `0.0` indicates the left edge and `1.0` indicates the right edge.
 */
@property (nonatomic, assign) float x;

/**
 * @locale zh
 * @brief 视频流对应区域左上角的纵坐标，该坐标是相对整体画面的归一化比例，取值的范围为 [0.0,1.0]。
 */
/**
 * @locale en
 * @brief The vertical offset, which represents the ratio of the distance between the top edge of the video and the top edge of the screen to the height of the screen. The value range is [0.0,1.0], where `0.0` indicates the top edge and `1.0` indicates the bottom edge.
 */
@property (nonatomic, assign) float y;

/**
 * @locale zh
 * @brief 视频流对应区域宽度，该宽度是相对整体画面的归一化比例，取值的范围为 [0.0,1.0]。
 */
/**
 * @locale en
 * @brief The ratio of the video width to the screen width. The value range is [0.0,1.0], where `1.0` indicates that the video occupies the entire screen width.
 */
@property (nonatomic, assign) float width;

/**
 * @locale zh
 * @brief 视频流对应区域高度，该高度是相对整体画面的归一化比例，取值的范围为 [0.0,1.0]。
 */
/**
 * @locale en
 * @brief The ratio of the video height to the screen height. The value range is [0.0,1.0], where `1.0` indicates that the video occupies the entire screen height.
 */
@property (nonatomic, assign) float height;

/**
 * @locale zh
 * @brief 视频流在混流中的透明度，取值范围为 [0.0,1.0]，取值 `0.0` 表示全透明，取值 `1.0` 表示不透明。
 */
/**
 * @locale en
 * @brief The video transparency. The value range is [0.0, 1.0], where `0.0` indicates full transparency and `1.0` indicates full opacity.
 */
@property (nonatomic, assign) float alpha;

/**
 * @locale zh
 * @brief 视频流在混流中的层级。取值范围为 [0,100]，取值 `0` 表示最底层，取值越大，层级越高。
 */
/**
 * @locale en
 * @brief The level of video within the final mixed video. The value range is [0,100], where `0` represents the bottom layer. The higher the value, the higher the level of the video in the final output.
 */
@property (nonatomic, assign) int zOrder;

/**
 * @locale zh
 * @brief 视频流的渲染模式。详情请参见 [VeLivePusherRenderMode](#VeLivePusherRenderMode)。
 */
/**
 * @locale en
 * @brief The render mode of the video. See [VeLivePusherRenderMode](#VeLivePusherRenderMode) for details.
 */
@property (nonatomic, assign) VeLivePusherRenderMode renderMode;

/** @locale zh
 * @brief 是否保留视频流原 Alpha 通道值，默认为保留，当 [alpha](#VeLiveMixVideoLayout-alpha) 取值在 [0.0, 1.0] 之间时，则忽略该配置。<br/>
 *        <br/>
 *        - `YES`：保留；
 *        - `NO`：不保留。
 */
/**
 * @locale en
 * @brief Whether to retain the original Alpha channel value of the video stream. The default is retain. When the value of [alpha](#VeLiveMixVideoLayout-alpha) is within the range of [0.0, 1.0], this configuration is ignored.<br/>
 *        <br/>
 *        - `YES`: Retain;
 *        - `NO`: Do not retain.
 */
@property (nonatomic, assign) BOOL enableAlpha;
/**
 * @locale zh
 * @brief 是否在本地预览画面中显示该视频流。默认值为 `NO`。
 * - `YES`：显示。
 * - `NO`：不显示。
 */
/**
 * @locale en
 * @brief Whether to display the video stream in the local preview. The default value is `NO`.
 * - `YES`: Display.
 * - `NO`: Do not display.
 */
@property (nonatomic, assign) BOOL enablePreview;

/**
 * @locale zh
 * @brief 是否将该视频流混入推向远端的视频流中。默认值为 `YES`。
 * - `YES`：混入。
 * - `NO`：不混入。远端用户将看不到该视频流。
 */
/**
 * @locale en
 * @brief Whether to mix this video stream into the stream pushed to the remote end. The default value is `YES`.
 * - `YES`: Mix.
 * - `NO`: Do not mix. Remote users will not see this video stream.
 */
@property (nonatomic, assign) BOOL enableStream;

@end

/**
 * @locale zh
 * @type keytype
 * @brief 音频混流设置。包含音频流 ID 属性。
 */
/**
 * @locale en
 * @type keytype
 * @brief Audio mixing configurations.
 */
@interface VeLiveMixAudioLayout : NSObject
/**
 * @locale zh
 * @brief 音频流 ID，唯一标识，用于区分不同的音频流。
 */
/**
 * @locale en
 * @brief The unique identifier for an audio stream.
 */
@property (nonatomic, assign) int streamId;

/**
 * @locale zh
 * @type api
 * @brief 混流音频的音量，范围为 [0.0,4.0]。当你将 [VeLiveAudioMixType](#VeLiveAudioMixType) 设置为 `VeLiveAudioMixPlayAndPush` 时，该属性同时控制混流音频在拉流端和本地的播放音量。
 */
/**
 * @locale en
 * @type api
 * @brief The volume of the mixed audio stream. The value range is [0.0,4.0]. If you set [VeLiveAudioMixType](#VeLiveAudioMixType) to `VeLiveAudioMixPlayAndPush`, this property takes effect on both the host and the audience sides.
 */
@property (nonatomic, assign) float volume;
@end

/**
 * @locale zh
 * @type keytype
 * @brief 音视频混流布局。包含了视频混流布局、音频混流布局和画布背景色等属性。
 */
/**
 * @locale en
 * @type keytype
 * @brief The configurations for audio and video mixing.
 */
@interface VeLiveStreamMixDescription : NSObject

/**
 * @locale zh
 * @brief 视频混流布局设置的数组，其中每个元素代表一路视频流的布局。详情请参见 [VeLiveMixVideoLayout](#VeLiveMixVideoLayout)。
 */
/**
 * @locale en
 * @brief An array of video mixing configurations, where each array element represents the mixing configurations of a video stream. See [VeLiveMixVideoLayout](#VeLiveMixVideoLayout) for details.
 */
@property (nonatomic, copy) NSArray<VeLiveMixVideoLayout*> *mixVideoStreams;

/**
 * @locale zh
 * @brief 音频混流设置的数组，其中每个元素代表一路音频流的。详情请参见 [VeLiveMixAudioLayout](#VeLiveMixAudioLayout)。
 */
/**
 * @locale en
 * @brief An array of audio mixing configurations, where each array element represents the mixing configurations of an audio stream. See [VeLiveMixAudioLayout](#VeLiveMixAudioLayout) for details.
 */
@property (nonatomic, copy) NSArray<VeLiveMixAudioLayout*> *mixAudioStreams;

/**
 * @locale zh
 * @brief 视频混流画布的背景色设置，采用 #RRGGBB 格式。
 */
/**
 * @locale en
 * @brief The background color of the mixed video, in  #RRGGBB format.
 */

@property (nonatomic, copy) NSString *backgroundColor;

@end

/**
 * @locale zh
 * @type keytype
 * @brief 音频混流类型。
 */
/**
 * @locale en
 * @type keytype
 * @brief The audio mixing type.
 */
typedef NS_ENUM(NSInteger, VeLiveAudioMixType) {
    /**
     * @locale zh
     * @brief 拉流端可以听到混音效果，本地无法听到。
     */
    /**
     * @locale en
     * @brief The audience can hear the mixed audio, but the host cannot.
     */
    VeLiveAudioMixPush,
    /**
     * @locale zh
     * @brief 拉流端和本地都可以听到混音效果。
     */
    /**
     * @locale en
     * @brief Both the host and audience can hear the mixed audio.
     */
    VeLiveAudioMixPlayAndPush
};

/**
 * @locale zh
 * @type api
 * @brief 音视频混流器管理对象。支持添加/移除音视频流、发送自定义音视频帧、更新混流布局等。
 */
/**
 * @locale en
 * @type api
 * @brief The audio and video mixer.
 */
@interface VeLiveMixerManager : NSObject

/**
 * @locale zh
 * @type api
 * @brief 添加一路需要混流的视频流到混流器中。
 * @list VeLiveMixerManager
 * @order 1
 * @return <br>
 *     视频流 ID。
 */
/**
 * @locale en
 * @type api
 * @brief Adds a video stream to the mixer.
 * @list VeLiveMixerManager
 * @order 1
 * @return  <br>
 *     The video stream ID.
 */
- (int)addVideoStream;

/**
 * @locale zh
 * @type api
 * @brief 从混流器中移除一路非主路的视频流。
 * @list VeLiveMixerManager
 * @order 4
 * @param streamId 需要移除的非主路视频流 ID。
 */
/**
 * @locale en
 * @type api
 * @brief Removes a non-primary video stream from the mixer.
 * @param streamId The ID of the video stream to remove.
 * @list VeLiveMixerManager
 * @order 4
 */
- (void)removeVideoStream:(int)streamId;

/**
 * @locale zh
 * @type api
 * @brief 添加一路音频流到混流器中。
 * @list VeLiveMixerManager
 * @order 2
 * @return <br>
 *     音频流 ID。
 */
/**
 * @locale en
 * @type api
 * @brief Adds an audio stream to the mixer.
 * @list VeLiveMixerManager
 * @order 2
 * @return  <br>
 *     The audio stream ID.
 */
- (int)addAudioStream;

/**
 * @locale zh
 * @type api
 * @brief 添加一路音频流到混流器中，并指定混流类型。
 * @param type 混流类型，详情请参见 [VeLiveAudioMixType](155321#VeLiveAudioMixType)。
 * @list VeLiveMixerManager
 * @order 3
 * @return <br>
 *     音频流 ID。
 */
/**
 * @locale en
 * @type api
 * @brief Adds an audio stream to the mixer, and sets the mixing type.
 * @param type The mixing type. See VeLiveAudioMixType{@link #VeLiveAudioMixType} for details.
 * @list VeLiveMixerManager
 * @order 3
 * @return  <br>
 *     The audio stream ID.
 */
- (int)addAudioStream:(VeLiveAudioMixType)type;

/**
 * @locale zh
 * @type api
 * @brief 从混流器中移除一路非主路的音频流。
 * @list VeLiveMixerManager
 * @order 5
 * @param streamId 需要移除的非主路音频流 ID。
 */
/**
 * @locale en
 * @type api
 * @brief Removes a non-primary audio stream from the mixer.
 * @param streamId The ID of the audio stream to remove.
 * @list VeLiveMixerManager
 * @order 5
 */
- (void)removeAudioStream:(int)streamId;

/**
 * @locale zh
 * @type api
 * @brief 设置指定混流音频的音量。当你将 VeLiveAudioMixType{@link #VeLiveAudioMixType} 设置为 `VeLiveAudioMixPlayAndPush` 时，该方法同时控制该路音频在拉流端和本地的播放音量。
 * @list VeLiveMixerManager
 * @order 6
 * @param streamId 非主路音频流 ID。
 * @param volume 音量大小，范围为 [0.0,4.0]。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the volume of a non-primary audio stream. If you set VeLiveAudioMixType{@link #VeLiveAudioMixType} to `VeLiveAudioMixPlayAndPush`, this method takes effect on both the host and the audience sides.
 * @param streamId The audio stream ID.
 * @param volume The audio volume. The value range is [0.0,4.0].
 * @list VeLiveMixerManager
 * @order 6
 */
- (void)setAudioStream:(int)streamId volume:(float)volume;

/**
 * @locale zh
 * @type api
 * @brief 获取主路视频流 ID。
 * @list VeLiveMixerManager
 * @order 7
 */
/**
 * @locale en
 * @type api
 * @brief Gets the ID of the primary video stream.
 * @list VeLiveMixerManager
 * @order 8
 */
- (int)getOriginVideoStream;

/**
 * @locale zh
 * @type api
 * @brief 获取主路音频流 ID。
 * @list VeLiveMixerManager
 * @order 8
 */
/**
 * @locale en
 * @type api
 * @brief Gets the ID of the primary audio stream.
 * @list VeLiveMixerManager
 * @order 9
 */
- (int)getOriginAudioStream;

/**
 * @locale zh
 * @type api
 * @brief 获取屏幕推流 App 的音频流 ID。
 * @list VeLiveMixerManager
 * @order 9
 */
/**
 * @locale en
 * @list VeLiveMixerManager
 * @brief Gets the audio stream ID of the screen streaming App.
 * @order 7
 */
- (int)getAppAudioStream;

/**
 * @locale zh
 * @type api
 * @list VeLiveMixerManager
 * @order 10
 * @brief 发送指定混流 ID 的自定义视频帧数据。
 * @param frame 自定义的视频帧，详情请参见 [VeLiveVideoFrame](155321#VeLiveVideoFrame)。
 * @param streamId 需要混流的视频流 ID。
 */
/**
 * @locale en
 * @type api
 * @list VeLiveMixerManager
 * @order 10
 * @brief Sends a custom video frame with a specified stream ID.
 * @param frame The custom video frame. See VeLiveVideoFrame{@link #VeLiveVideoFrame} for details.
 * @param streamId The ID of the video stream to mix.
 */
- (void)sendCustomVideoFrame:(VeLiveVideoFrame *)frame streamId:(int)streamId;

/**
 * @locale zh
 * @type api
 * @list VeLiveMixerManager
 * @order 11
 * @brief 发送指定混流 ID 的自定义音频帧数据。
 * @param frame 自定义的音频帧，详情请参见 [VeLiveAudioFrame](155321#VeLiveAudioFrame)。
 * @param streamId 混流的音频流 ID。
 */
/**
 * @locale en
 * @type api
 * @list VeLiveMixerManager
 * @order 11
 * @brief Sends a custom audio frame with a specified stream ID.
 * @param frame The custom audio frame. See VeLiveAudioFrame{@link #VeLiveAudioFrame} for details.
 * @param streamId The ID of the audio stream to mix.
 */
- (void)sendCustomAudioFrame:(VeLiveAudioFrame *)frame streamId:(int)streamId;

/**
 * @locale zh
 * @type api
 * @brief 更新音视频混流的布局。
 * @list VeLiveMixerManager
 * @order 12
 * @param mixDescription 新的音视频混流布局，详情请参见 [VeLiveStreamMixDescription](155321#VeLiveStreamMixDescription)。
 */
/**
 * @locale en
 * @type api
 * @brief Updates the configurations for audio and video mixing.
 * @param mixDescription The updated configurations for audio and video mixing. See VeLiveStreamMixDescription{@link #VeLiveStreamMixDescription} for details.
 * @list VeLiveMixerManager
 * @order 12
 */
- (void)updateStreamMixDescription:(VeLiveStreamMixDescription *)mixDescription;

@end
