//
//  BDImageXUploaderCloudControl.h
//  BDFileUploader
//
//  Created by ByteDance on 2025/1/6.
//  Copyright © 2025 申明明1. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class BDImageXCloudConfig;
@interface BDImageXUploaderCloudControl : NSObject

+ (instancetype)sharedInstance;

+ (void)configureCloudControlInfo:(NSDictionary *)dic;

+ (void)useBOE:(BOOL)enabled;

- (void)loadCloudControl;

- (BDImageXCloudConfig *)cloudConfig;

@end

NS_ASSUME_NONNULL_END
