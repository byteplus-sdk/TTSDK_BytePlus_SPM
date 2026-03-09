//
//  TTVideoEngineVideoModelSource.h
//  TTVideoEngine
//
//  Created by sjc on 6.2.23.
//

#import <Foundation/Foundation.h>
#import "TTVideoEngineMediaSource.h"
#import "TTVideoEngineModel.h"
#import "TTVideoEngine+SubTitle.h"

NS_ASSUME_NONNULL_BEGIN

/**
 * @locale zh
 * @type keytype
 * @hidden
 * @brief VideoModel 播放源。
 */
/**
 * @locale en
 * @type keytype
 * @hidden
 * @brief VideoModel play source。
 */
@interface TTVideoEngineVideoModelSource : NSObject <TTVideoEngineMediaSource>

/**
 * @locale zh
 * @brief 视频id。
 */
/**
 * @locale en
 * @brief video id。
 */
@property (nonatomic, copy) NSString *vid;

/**
 * @locale zh
 * @brief 设置视频分辨率，详见 [TTVideoEngineResolutionType](803941#TTVideoEngineResolutionType) 。
 */
/**
 * @locale en
 * @brief resolution type
 */
@property (nonatomic, assign) TTVideoEngineResolutionType resolution;

/**
 * @locale zh
 * @brief 设置组装完成的 videoModel
 */
/**
 * @locale en
 * @brief video model
 */
@property (nonatomic, strong) TTVideoEngineModel *videoModel;

/**
 * @locale zh
 * @brief 获取预加载档位，默认使用 resolution 设置的值，如果业务播放过程中切换档位，可以使用该回调同步修改预加载档位。
 */
/**
 * @locale en
 * @brief Get the preloaded resolution, the value set by resolution is used by default. If the resolution is switched during business playback, this callback can be used to synchronize and modify the preloaded resolution.
 */
@property (nonatomic, strong, nullable) TTVideoEngineResolutionType (^preloadVideoResolution)(void);

/**
 * @locale zh
 * @brief 字幕Id。
 */
/**
 * @locale en
 * @brief subtitle id.
 */
@property (nonatomic, assign) NSInteger subtitleId;

/**
 * @locale zh
 * @brief 字幕源。
 */
/**
 * @locale en
 * @brief subtitle info
 */
@property (nonatomic, strong, nullable) TTVideoEngineSubDecInfoModel *subtitleInfoModel;

/**
 * @locale zh
 * @brief 播放或预加载的自定义 headers。
 */
/**
 * @locale en
 * @brief play or preload headers.
 */
@property (nonatomic, strong, nullable) NSDictionary<NSString *, NSString *> *customHeaders;

/**
 * @locale zh
 * @brief 初始化 VideoModel 播放源。
 * @param vid 视频 Id。
 * @param resolution 视频分辨率。
 */
/**
 * @locale en
 * @brief Designated initializer.
 * @param vid video id.
 * @param resolution resolution type.
 * @return TTVideoEngineVideoModelSource instance
 */
- (instancetype)initWithVid:(NSString *)vid
                 resolution:(TTVideoEngineResolutionType)resolution;

/**
 * @locale zh
 * @brief 初始化 VideoModel 播放源。
 * @param vid 视频 Id。
 * @param resolution 视频分辨率。
 * @param videoModel 视频 VideoModel 源。
 */
/**
 * @locale en
 * @brief Designated initializer.
 * @param vid video id.
 * @param resolution resolution type.
 * @param videoModel video model play source.
 * @return TTVideoEngineVideoModelSource instance
 */
- (instancetype)initWithVid:(NSString *)vid
                 resolution:(TTVideoEngineResolutionType)resolution
                 videoModel:(TTVideoEngineModel *)videoModel;

@end

NS_ASSUME_NONNULL_END
