//
//  TVLManager+VideoProcessing.h
//  TTVideoLive
//
//  Created by chenzhaojie on 2020/7/31.
//

#import "TVLManager.h"

NS_ASSUME_NONNULL_BEGIN

@interface TVLFilterItem : NSObject

/**
 lut image
 */
@property (nonatomic, assign, nullable)CGImageRef image;

/**
 lut image name
 */
@property (nonatomic, assign, nullable)NSString *imageName;

/**
 hdr lut image
 */
@property (nonatomic, assign, nullable)CGImageRef hdrImage;

/**
 hdr lut image name
 */
@property (nonatomic, assign, nullable)NSString *hdrImageName;

@end

@interface TVLManager (VideoProcessing)

@property (nonatomic, assign) BOOL shouldForbidVideoProcess;

@property (nonatomic, assign) BOOL enableVideoProcess;

/**
 enable or disable video sharpen by user, default true
 */
@property (nonatomic, assign) BOOL enableVideoSharpen;

/**
 add filter base image
*/
- (void)addFliter:(CGImageRef _Nullable)image imageName:(NSString * _Nullable)imageName DEPRECATED_MSG_ATTRIBUTE("Will be deprecated");
- (void)addFilter:(TVLFilterItem* _Nonnull)filterItem;

/**
 setup filter used in live reuse scene
 */
- (void)setupFilter;

/**
 open filter with index, initial need to be 0
*/
- (void)enableFilter:(BOOL)enable fliterIndex:(int)index DEPRECATED_MSG_ATTRIBUTE("Will be deprecated");
- (void)enableFilter:(BOOL)enable filterIndex:(int)index;

/**
 change the strength on now used filter
*/
- (void)adjustFilterStrength:(float)strength fliterIndex:(int)index DEPRECATED_MSG_ATTRIBUTE("Will be deprecated");
- (void)adjustFilterStrength:(float)strength filterIndex:(int)index;

- (void)setEffectParams:(NSDictionary* _Nonnull)params;

- (void)setRoiBMFSR:(BOOL)enable xInRate:(float)xInRate yInRate:(float)yInRate wInRate:(float)wInRate hInRate:(float)hInRate yColor:(int)yColor uColor:(int)uColor vColor:(int)vColor;

- (VeLivePlayerBMFFlexSRErrorCode)setBMFSrType:(VeLivePlayerBMFFlexSRType)type;

- (void)setVideoSharpenLevel:(VeLivePlayerBMFSharpenLevel)level;

- (BOOL)isVideoFilterSupport:(TVLFilterType)type;

- (void)enableVideoFilter:(TVLFilterType)type enable:(BOOL)enable;

/**
 set up bef effect params.
*/
- (void)setupBefComposerParams:(NSDictionary *)dic;

- (void)runVQScoreTask:(NSDictionary *)vqscoreConfig;

/**
 set bef effect filter.
*/
- (void)setupBefComposer;

@end

NS_ASSUME_NONNULL_END
