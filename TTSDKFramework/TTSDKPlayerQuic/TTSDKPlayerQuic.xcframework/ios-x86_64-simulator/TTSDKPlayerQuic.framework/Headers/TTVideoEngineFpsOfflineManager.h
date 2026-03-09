//
//  TTVideoEngineFpsOfflineManager.h
//  TTVideoEngine
//
//  Created by THK on 9/3/25.
//

#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>
#import "TTVideoEngine.h"

@class TTVideoEngineFpsDownloadTask;

@interface TTVideoEngineFpsOfflineManager : NSObject

+ (nullable instancetype)sharedInstance;

- (nonnull NSString *)getAssetIdWithVideoId:(nonnull NSString *)videoId
						 resolution:(TTVideoEngineResolutionType)resolution;

- (BOOL)isExistLocalAsset:(nonnull NSString *)assetId;

// content

- (BOOL)cacheContentKeyData:(nonnull NSData *)keyData assetId:(nonnull NSString *)assetId;

- (BOOL)isExistContentKeyData:(nonnull NSString *)assetId;

- (nullable NSData *)getContentKeyData:(nonnull NSString *)assetId;

- (void)deleteContentKeyData:(nonnull NSString *)assetId;

// video URL bookmark

- (BOOL)cacheVideoLocation:(nonnull NSURL *)location
				   assetId:(nonnull NSString *)assetId;

- (BOOL)isExistOfflineVideo:(nonnull NSString *)assetId;

- (nullable NSURL *)getOfflineVideoURL:(nonnull NSString *)assetId;

- (void)deleteLocalAsset:(nonnull NSString *)assetId;

- (void)deleteAllLocalAsset;

@end
