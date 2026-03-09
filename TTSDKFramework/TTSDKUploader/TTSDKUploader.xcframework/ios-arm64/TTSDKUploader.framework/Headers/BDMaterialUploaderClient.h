//
//  BDMaterialUploaderClient.h
//  BDFileUploader
//
//  Created by sjc on 5.9.22.
//  Copyright © 2022 VolcEngine. All rights reserved.
//

#import "BDVideoUploaderClient.h"

NS_ASSUME_NONNULL_BEGIN

@interface BDMaterialUploaderClient : BDVideoUploaderClient

- (void)setFileType:(NSString * _Nullable)fileType;

- (void)setCategory:(NSString * _Nullable)category;

@end


NS_ASSUME_NONNULL_END
