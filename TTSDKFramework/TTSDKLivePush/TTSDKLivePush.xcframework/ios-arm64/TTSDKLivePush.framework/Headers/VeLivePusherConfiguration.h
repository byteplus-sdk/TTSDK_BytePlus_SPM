/*
 * Copyright (c) 2020 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher Config
*/

#import <Foundation/Foundation.h>
#import "VeLivePusherDef.h"

@class VeLiveVideoCaptureConfiguration;
@class VeLiveAudioCaptureConfiguration;

NS_ASSUME_NONNULL_BEGIN

/**
 * @locale zh
 * @type keytype
 * @brief 推流引擎初始化配置。
 */
/**
 * @locale en
 * @type keytype
 * @brief The initial configurations for the live pusher.
 */
@interface VeLivePusherConfiguration : NSObject

/**
 * @locale zh
 * @brief 视频采集参数设置，用于调整和设置视频采集相关的参数。详情请参见 [VeLiveVideoCaptureConfiguration](#VeLiveVideoCaptureConfiguration)。
 */
/**
 * @locale en
 * @brief The video capture configurations. See [VeLiveVideoCaptureConfiguration](#VeLiveVideoCaptureConfiguration) for details.
 */
@property (nonatomic, strong, nullable) VeLiveVideoCaptureConfiguration *videoCaptureConfig;

/**
 * @locale zh
 * @brief 音频采集参数设置，用于调整和设置音频采集相关的参数。详情请参见 [VeLiveAudioCaptureConfiguration](#VeLiveAudioCaptureConfiguration)。
 */
/**
 * @locale en
 * @brief The audio capture configurations. See [VeLiveAudioCaptureConfiguration](#VeLiveAudioCaptureConfiguration) for details.
 */
@property (nonatomic, strong, nullable) VeLiveAudioCaptureConfiguration *audioCaptureConfig;

/**
 * @locale zh
 * @brief 推流失败后，尝试重连的时间间隔。单位为 s，默认值为 `5`。
 */
/**
 * @locale en
 * @brief The time interval between each attempt to reconnect, in seconds. The default value is `5`.
 */
@property (nonatomic, assign) int reconnectIntervalSeconds;

/**
 * @locale zh
 * @brief 推流失败后，尝试重连的次数。默认值为 `3`。
 */
/**
 * @locale en
 * @brief The number of attempts to reconnect after the initial attempt fails. The default value is `3`.
 */
@property (nonatomic, assign) int reconnectCount;

/**
 * @locale zh
 * @brief 设置扩展参数，用于实现某些特殊功能或配置，默认不需要设置。
 */
/**
 * @locale en
 * @brief Advanced parameters. You can leave this parameter empty.
 */
@property (nonatomic, strong) NSDictionary *extraParameters;

@end

/**
 * @locale zh
 * @type keytype
 * @brief 视频采集相关配置。
 */
/**
 * @locale en
 * @type keytype
 * @brief The video capture configurations.
 */
@interface VeLiveVideoCaptureConfiguration : NSObject
/**
 * @locale zh
 * @brief 视频采集宽度，单位为 px，默认值为 `720`。
 */
/**
 * @locale en
 * @brief The width of the captured video, in pixels. The default value is `720`.
 */
@property (nonatomic, assign) int width;

/**
 * @locale zh
 * @brief 视频采集高度，单位为 px，默认值为 `1280`。
 */
/**
 * @locale en
 * @brief The height of the captured video, in pixels. The default value is `1280`.
 */
@property (nonatomic, assign) int height;

/**
 * @locale zh
 * @brief 视频采集帧率，单位为 fps，默认值为 `15`。
 */
/**
 * @locale en
 * @brief The captured frame rate, in fps. The default value is `15`.
 */
@property (nonatomic, assign) int fps;

/**
 * @locale zh
 * @brief 视频采集帧类型，默认为 `kCVPixelFormatType_420YpCbCr8BiPlanarFullRange`。
 * @note 支持以下视频帧类型：
 *       - kCVPixelFormatType_32BGRA
 *       - kCVPixelFormatType_420YpCbCr8BiPlanarFullRange
 *       - kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange
 *       - kCVPixelFormatType_420YpCbCr10BiPlanarVideoRange
 */
/**
 * @locale en
 * @brief The pixel format. The default format is `kCVPixelFormatType_420YpCbCr8BiPlanarFullRange`.
 * @note The following formats are supported:
 *       - kCVPixelFormatType_32BGRA
 *       - kCVPixelFormatType_420YpCbCr8BiPlanarFullRange
 *       - kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange
 *       - kCVPixelFormatType_420YpCbCr10BiPlanarVideoRange
 */
@property (nonatomic, assign) OSType pixelFormat;

/**
 * @locale zh
* @type api
 * @brief 前置摄像头采集时，是否默认为镜像状态。默认值为 `YES`。取值如下：
 * - `YES`：镜像状态。
 * - `NO`：非镜像状态。
 */
/**
 * @locale en
 * @type api
 * @brief Whether the front camera captures in mirror mode by default. The default value is `YES`. Valid values:
 * - `YES`: In mirror mode.
 * - `NO`: In non-mirror mode.
 */
@property (nonatomic, assign) BOOL isDefaultFrontCameraMirrored;
@end

/**
 * @locale zh
 * @type keytype
 * @brief 音频采集相关配置。
 */
/**
 * @locale en
 * @type keytype
 * @brief The audio capture configurations.
 */
@interface VeLiveAudioCaptureConfiguration : NSObject
/**
 * @locale zh
 * @brief 音频采样率，默认值为 `VeLiveAudioSampleRate44100`，详情请参见 [VeLiveAudioSampleRate](#VeLiveAudioSampleRate)。
 */
/**
 * @locale en
 * @brief The sample rate. See [VeLiveAudioSampleRate](#VeLiveAudioSampleRate) for details. The default value is `VeLiveAudioSampleRate44100`.
 */
@property (nonatomic, assign) VeLiveAudioSampleRate sampleRate;

/**
 * @locale zh
 * @brief 音频采集声道数，默认值为 `VeLiveAudioChannelStereo`，详情请参见 [VeLiveAudioChannel](#VeLiveAudioChannel)。
 */
/**
 * @locale en
 * @brief The number of audio channels. See [VeLiveAudioChannel](#VeLiveAudioChannel) for details. The default value is `VeLiveAudioChannelStereo`.
 */
@property (nonatomic, assign) VeLiveAudioChannel channel;

@end

NS_ASSUME_NONNULL_END
