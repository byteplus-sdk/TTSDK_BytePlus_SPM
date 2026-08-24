
/**
 Copyright (c) 2023 The VeLivePlayer project authors. All Rights Reserved.
 @brief VeLivePlayerStream
*/
#import "VeLivePlayerDef.h"
NS_ASSUME_NONNULL_BEGIN
/**
 * @locale zh
 * @type keytype
 * @brief 流地址信息。
 */
/**
 * @locale en
 * @type keytype
 * @brief The information about a pull stream address.
 */
@interface VeLivePlayerStream : NSObject

/**
 * @locale zh
 * @brief 播放地址。
 */
/**
 * @locale en
 * @brief The pull stream address.
 */
@property (nonatomic, copy, nonnull) NSString *url;

/**
 * @locale zh
 * @brief 清晰度档位，详情请参见 [VeLivePlayerResolution](#VeLivePlayerResolution)。
 */
/**
 * @locale en
 * @brief The resolution. See [VeLivePlayerResolution](#VeLivePlayerResolution) for details.
 */
@property (nonatomic, assign) VeLivePlayerResolution resolution;

/**
 * @locale zh
 * @brief 播放码率，单位为 bps。
 */
/**
 * @locale en
 * @brief The playback bitrate, in bps.
 */
@property (nonatomic, assign) int bitrate;

/**
 * @locale zh
 * @brief 传输协议，详情请参见 [VeLivePlayerProtocol](#VeLivePlayerProtocol)。
 */
/**
 * @locale en
 * @brief The transmission protocol. See [VeLivePlayerProtocol](#VeLivePlayerProtocol) for details.
 */
@property (nonatomic, assign) VeLivePlayerProtocol protocol;

/**
 * @locale zh
 * @brief 播放格式，详情请参见 [VeLivePlayerFormat](#VeLivePlayerFormat)。
 */
/**
 * @locale en
 * @brief The video format. See [VeLivePlayerFormat](#VeLivePlayerFormat) for details.
 */
@property (nonatomic, assign) VeLivePlayerFormat format;

/**
 * @locale zh
 * @brief 播放流类型为主路或备路，详情请参见 [VeLivePlayerStreamType](188121#VeLivePlayerStreamType)。
 */
/**
 * @locale en
 * @brief Whether the stream is a primary or a backup stream. See [VeLivePlayerStreamType](#VeLivePlayerStreamType) for details.
 */
@property (nonatomic, assign) VeLivePlayerStreamType type;

/**
 * @locale zh
 * @brief 流的优先级。取值必须为 `0`（默认值）或正整数。取值越大，优先级越高。
 */
/**
 * @locale en
 * @brief The priority of the stream. The value must be `0` (default) or a positive integer. A larger value indicates a higher priority.
 */
 @property (nonatomic, assign) NSUInteger priority;

/**
 * @locale zh
 * @brief 流的最大重试次数，即总播放尝试次数（包含首次尝试）。例如，若取值为 `3`，则在首次播放失败后，播放器最多会再重试 2 次。取值如下：
 * - `-1`（默认值）：使用 `VeLivePlayerConfiguration` 中 retryMaxCount{@link #VeLivePlayerConfiguration#retryMaxCount} 的取值。
 * - `0`：不会尝试播放当前流。
 * - `> 0`：具体次数。
 */
/**
 * @locale en
 * @brief The maximum number of retry attempts for the stream, representing the total number of playback attempts (including the initial attempt). For example, a value of `3` means the player will retry at most 2 times after the initial failure. Valid values:
 * - `-1` (Default): Use the retryMaxCount{@link #VeLivePlayerConfiguration#retryMaxCount} value in `VeLivePlayerConfiguration`.
 * - `0`: Do not attempt to play this stream.
 * - `> 0`: The specific total number of attempts.
 */
@property (nonatomic, assign) NSInteger retryMaxCount;

/**
 * @locale zh
 * @brief 重试时间间隔。单位为 ms，默认值为 `-1`。若取值为 `-1`，则使用 `VeLivePlayerConfiguration` 中 retryIntervalTimeMs{@link #VeLivePlayerConfiguration#retryIntervalTimeMs} 的取值。
 */
/**
 * @locale en
 * @brief The retry interval, in ms. The default value is `-1`. If the value is `-1`, the player uses the retryIntervalTimeMs{@link #VeLivePlayerConfiguration#retryIntervalTimeMs} value in `VeLivePlayerConfiguration`.
 */
@property (nonatomic, assign) NSInteger retryIntervalTimeMs;

/**
 * @locale zh
 * @brief 单路直播流配置初始化方法。
 */
/**
 * @locale en
 * @brief Initializes a pull stream address.
 */
- (instancetype)init;

@end
NS_ASSUME_NONNULL_END
