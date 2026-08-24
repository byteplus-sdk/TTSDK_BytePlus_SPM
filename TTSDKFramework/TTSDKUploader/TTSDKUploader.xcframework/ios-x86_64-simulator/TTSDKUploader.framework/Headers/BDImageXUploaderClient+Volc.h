//
//  BDImageXUploaderClient+BDImageXUploaderClient_Volc.h
//  BDFileUploader
//
//  Created by sjc on 31.8.22.
//  Copyright © 2022 VolcEngine. All rights reserved.
//

#import "BDImageXUploaderClient.h"
#import "BDUploadAIGCMetaData.h"

NS_ASSUME_NONNULL_BEGIN

@interface BDImageXUploaderClient (VolcEngine)

+ (NSString *)getBDFileUploaderClientVersion;

/// Using file md5 as a store key.
- (void)setEnableMd5StoreKey:(BOOL)enable;

/// Overwrite file if duplicate filename.
- (void)setEnableOverwrite:(BOOL)enable;

- (void)setImageRegionName:(NSString *)regionName;

- (void)setEnableExternDNS:(BOOL)isEnableExternDNS;

- (void)setEnableHttpDnsRetry:(BOOL)enableHttpDnsRetry;

- (void)setCustomTosHost:(NSString *)host;

- (void)setEnableForceMeta:(BOOL)enableForceMeta;

- (void)setEnableAIGCMark:(BOOL)enableAIGCMark;

- (void)setAIGCMetaData:(nullable BDUploadAIGCMetaData *)metaData;

- (void)setAIGCMetaDataBase64String:(nullable NSString *)metaDataBase64String;

@end

NS_ASSUME_NONNULL_END

