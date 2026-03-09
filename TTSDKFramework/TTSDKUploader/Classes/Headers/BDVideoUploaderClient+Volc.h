//
//  BDVideoUploaderClient+Volc.h
//  BDFileUploader
//
//  Created by sjc on 24.8.22.
//  Copyright © 2022 VolcEngine. All rights reserved.
//

#import "BDVideoUploaderClient.h"
#import "BDFUConstDefination.h"

NS_ASSUME_NONNULL_BEGIN

@interface BDVideoUploaderClient (VolcEngine)

// MARK: - Config Store URI

- (void)setFileName:(nullable NSString *)fileName;

/// Set file prefix string
/// @param filePrefix It should ends with '/'
- (void)setFilePrefix:(NSString * _Nullable)filePrefix;

/// Set file extension
/// @param fileExtension It should starts with dot. `.JPG rather than JPG`
- (void)setFileExtension:(NSString * _Nullable)fileExtension;

// MARK: - Additional configuration for toB.

- (void)setClassificationId:(NSInteger)classificationId;

- (void)setFlushUploadMode:(BDUploadFlushUploadMode)mode;

- (void)setTitle:(NSString * _Nullable)title;

- (void)setTags:(NSString * _Nullable)tags;

- (void)setDescription:(NSString * _Nullable)description;

- (void)setFormat:(NSString * _Nullable)format;

// Any key-value pair that can be transparently transmitted to the server-end.
- (void)setOptionInfo:(NSDictionary * _Nullable)optionInfo;

- (void)setGetMetaMode:(BDVideoUploadGetMetaMode)mode;

- (void)setTemplateId:(NSString *)templateId;

- (void)setVideoRegionName:(NSString *)regionName;

@end

NS_ASSUME_NONNULL_END
