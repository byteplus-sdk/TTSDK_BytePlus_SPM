
/**
 Copyright (c) 2023 The VeLivePlayer project authors. All Rights Reserved.
 @brief VeLivePlayer
*/

#import "VeLivePlayer.h"

/**
 * @locale zh
 * @type api
 * @brief 直播播放器的超分与锐化能力。
 */
/**
 * @locale en
 * @type api
 * @brief Super resolution and sharpening capability for the live player.
 */
@interface TVLManager (SuperResolution)

/**
 * @locale zh
 * @type api
 * @brief 设置是否开启超分。
 * @notes 
 *        - 在收到首帧回调后，调用该方法开启超分。
 *        - 支持在播放中调用该接口，开启或关闭超分。
 *        - 如果机型、分辨率和帧率不符合限制，将无法开启超分，并触发 [onStreamFailedOpenSuperResolution:error:](188119#VeLivePlayerObserver-onstreamfailedopensuperresolution-error) 回调。
 * @list playerMethod
 * @order 22
 * @param enable 是否开启，默认值为 `NO`。<br>
 *                        - `YES`：开启；
 *                        - `NO`：关闭。
 */
/**
 * @locale en
 * @type api
 * @brief Enables or disables super resolution.
 * @notes <br/>
 *        - Call this method after receiving the onFirstVideoFrameRender:isFirstFrame:{@link #VeLivePlayerObserver#onFirstVideoFrameRender:isFirstFrame:} callback, or during playback.
 *        - Support calling this method during playback to turn on or off super-resolution.
 *        - If the SDK fails to enable super resolution due to device model, video resolution or frame rate, you will receive the [onStreamFailedOpenSuperResolution:error:](docs-player-sdk-for-ios-callback#VeLivePlayerObserver-onstreamfailedopensuperresolution-error).
 * @list playerMethod
 * @order 22
 * @param enable Whether to enable super resolution. The default value is `NO`. <br>
 *        - `YES`: Turn on;
 *        - `NO`: Turn off.
 */
- (void)setEnableSuperResolution:(BOOL)enable;

/**
 * @locale zh
 * @brief 设置是否开启视频锐化。开启后，可以使视频中的边缘和细节更加突出，使画面看起来更加清晰和生动。
 * @list playerMethod
 * @param enable 是否开启视频锐化。默认值为 `NO`。取值如下：
 *        - `YES`：开启；
 *        - `NO`：关闭。
 */
/**
 * @locale en
 * @brief Sets whether to enable video sharpening. If enabled, the edges and details in the video become more pronounced, making the visuals appear clearer and more vivid.
 * @list playerMethod
 * @param enable Whether to enable video sharpening. The default value is `NO`. Valid values:
 *        - `YES`: Enable.
 *        - `NO`: Disable.
 */
- (void)setEnableSharpen:(BOOL)enable;

@end
