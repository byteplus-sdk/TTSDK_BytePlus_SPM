//
//  TTVideoEngine+PictureInPicture.h
//  Pods
//
//  Created by Liuke on 2026/6/18.
//

#import "TTVideoEngine.h"
#import <AVKit/AVKit.h>

/**
 * @locale zh
 * @type api
 * @brief TTVideoEngine 画中画 (Picture in Picture) 扩展。
 * @notes 使用前需要满足以下条件：<br>
 *        - 设备及系统版本支持画中画（iOS 15.0+，并且 +isPictureInPictureSupported 返回 YES）。<br>
 *        - App 的 Background Modes 已勾选 "Audio, AirPlay, and Picture in Picture"。<br>
 *        - AVAudioSession 的 category 设置为 AVAudioSessionCategoryPlayback。<br>
 *        典型流程：先调用 +isPictureInPictureSupported 检查能力，再设置 enablePictureInPicture = YES，最后通过 -startPictureInPicture / -stopPictureInPicture 进入或退出画中画。
 */
/**
 * @locale en
 * @brief Picture in Picture extension for TTVideoEngine.
 * @notes Prerequisites for use:<br>
 *        - The device and system version must support Picture in Picture (iOS 15.0+, and +isPictureInPictureSupported returns YES).<br>
 *        - The app's Background Modes must include "Audio, AirPlay, and Picture in Picture".<br>
 *        - AVAudioSession category must be set to AVAudioSessionCategoryPlayback.<br>
 *        Typical workflow: call +isPictureInPictureSupported to check capability, then set enablePictureInPicture = YES, and finally call -startPictureInPicture / -stopPictureInPicture to enter or exit Picture in Picture.
 */
@interface TTVideoEngine (PictureInPicture)

/**
 * @locale zh
 * @brief 设置是否开启画中画能力。
 *        - YES：引擎会创建并初始化内部的画中画管理器，并把当前视频帧投递给系统画中画通道。<br>
 *        - NO：（默认）关闭画中画能力。
 */
/**
 * @locale en
 * @brief Whether to enable Picture in Picture.
 *        - YES: The engine creates and initializes the internal Picture in Picture manager, and forwards the current video frames to the system Picture in Picture pipeline.<br>
 *        - NO: (default) Disables Picture in Picture. 
 */
@property (nonatomic, assign) BOOL enablePictureInPicture;

/**
 * @locale zh
 * @brief 设置画中画是否要求线性播放 (requiresLinearPlayback)。
 *        - YES：（默认）系统画中画悬浮窗中的快进/快退控件会被隐藏，用户无法跳转播放进度。<br>
 *        - NO：系统会展示标准的快进/快退播放控制按钮。
 */
/**
 * @locale en
 * @brief Whether Picture in Picture requires linear playback (requiresLinearPlayback).
 *        - YES: (default) The fast-forward and rewind controls in the system Picture in Picture floating window are hidden. Users cannot seek.<br>
 *        - NO: Standard playback control buttons are shown.
 */
@property (nonatomic, assign) BOOL pictureInPictureRequiresLinearPlayback;

/**
 * @locale zh
 * @type api
 * @brief 是否允许在 App 切到后台时自动启动画中画。仅在 iOS 14.2 及以上版本生效。
 * @note 设置为 YES 后，需要在切后台前持续向播放器渲染帧，且 AVAudioSession 处于 active 状态，系统才会自动启动画中画。默认值为 YES。
 */
/**
 * @locale en
 * @type api
 * @brief Whether Picture-in-Picture can start automatically when the app moves to the background. Only effective on iOS 14.2 and above.
 * @note When set to YES, frames must be continuously rendered before backgrounding and the AVAudioSession must be active for the system to automatically start PiP. The default value is YES.
 */
@property (nonatomic, assign) BOOL canStartPictureInPictureAutomaticallyFromInline;

/**
 * @locale zh
 * @brief 获取内部承载画中画能力的 AVPictureInPictureController 实例。
 * @notes 仅在 iOS 15.0+ 且画中画已被初始化后返回非空值；
 */
/**
 * @locale en
 * @brief The internal AVPictureInPictureController instance that powers Picture in Picture.
 * @notes Returns a non-null value only on iOS 15.0+ and after Picture in Picture has been initialized.
 */
@property (nonatomic, strong, readonly, nullable) AVPictureInPictureController *avPictureInPictureController;

/**
 * @locale zh
 * @brief 设置画中画控制器代理。
 * @notes 用于接收 AVPictureInPictureControllerDelegate 中定义的事件回调，例如画中画即将开始 / 已开始 / 即将停止 / 已停止等。内部使用弱引用持有，外部需保证 delegate 的生命周期。
 */
/**
 * @locale en
 * @brief The Picture in Picture controller delegate.
 * @notes Receives callbacks defined in AVPictureInPictureControllerDelegate, such as Picture in Picture will / did start / stop. The delegate is held weakly; the caller must keep it alive.
 */
@property (nonatomic, weak, nullable) id<AVPictureInPictureControllerDelegate> pictureInPictureDelegate;

/**
 * @locale zh
 * @brief 设置画中画播放控制代理。
 * @notes 用于接收 AVPictureInPictureSampleBufferPlaybackDelegate 的回调，例如 setPlaying:, skipByInterval:, timeRangeForPlayback: 等。SDK 内部提供默认实现；当外部实现了对应方法时，会以转发的方式优先回调外部实现。
 */
/**
 * @locale en
 * @brief The Picture in Picture playback delegate.
 * @notes Receives callbacks of AVPictureInPictureSampleBufferPlaybackDelegate, such as setPlaying:, skipByInterval:, and timeRangeForPlayback:. The SDK provides a default implementation; if a method is implemented by the external delegate, the call is forwarded to it first.
 */
@property (nonatomic, weak, nullable) id<AVPictureInPictureSampleBufferPlaybackDelegate> pictureInPicturePlaybackDelegate;

/**
 * @locale zh
 * @type api
 * @brief 查询当前设备及系统环境是否支持画中画。
 * @return - YES: 支持。<br>
 *         - NO: 不支持（iOS 版本过低或机型不支持）。
 */
/**
 * @locale en
 * @brief Query whether the current device and system environment support Picture in Picture.
 * @return - YES: Supported.<br>
 *         - NO: Not supported (iOS version is too low or the device does not support it).
 */
+ (BOOL)isPictureInPictureSupported;

/**
 * @locale zh
 * @type api
 * @brief 查询当前是否正处于画中画状态。
 * @return - YES: 画中画已开启（悬浮窗正在显示）。<br>
 *         - NO: 未开启。
 */
/**
 * @locale en
 * @brief Query whether Picture in Picture is currently active.
 * @return - YES: Picture in Picture is active (the floating window is visible).<br>
 *         - NO: Not active.
 */
+ (BOOL)isPictureInPictureStarted;

/**
 * @locale zh
 * @type api
 * @brief 主动进入画中画。
 * @notes 调用前需要先把 enablePictureInPicture 设置为 YES，否则不会生效。实际能否成功进入还受系统状态影响（例如 App 是否在前台、设备是否支持等）。
 */
/**
 * @locale en
 * @brief Start Picture in Picture programmatically.
 * @notes enablePictureInPicture must be set to YES first, otherwise this call has no effect. Whether Picture in Picture actually starts also depends on system state (such as whether the app is in the foreground and whether the device supports it).
 */
- (void)startPictureInPicture;

/**
 * @locale zh
 * @type api
 * @brief 主动退出画中画。
 * @notes 调用后系统画中画悬浮窗会关闭，画中画状态结束。
 */
/**
 * @locale en
 * @brief Stop Picture in Picture programmatically.
 * @notes The system Picture in Picture floating window closes and Picture in Picture state ends.
 */
- (void)stopPictureInPicture;

/**
 * @locale zh
 * @type api
 * @brief 更新画中画的播放状态，触发 AVPictureInPictureController 重新查询播放状态相关代理方法。
 */
/**
 * @locale en
 * @type api
 * @brief Update the PiP playback state, triggering AVPictureInPictureController to re-query playback state delegate methods.
 */
- (void)invalidatePictureInPicturePlaybackState;

@end
