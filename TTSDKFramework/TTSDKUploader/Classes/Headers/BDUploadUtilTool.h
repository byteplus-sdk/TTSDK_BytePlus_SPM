//
//  BDUploadUtilTool.h
//  BDFileUploader
//
//  Created by bytedance on 2022/5/19.
//  Copyright © 2022 申明明1. All rights reserved.
//

#import <Foundation/Foundation.h>

@class BDUploadUtilTool;

@interface BDUploadUtilTool : NSObject
@property(nonatomic, assign) BOOL enableNativeLog;

+ (instancetype)sharedInstance;

- (void)enableNativeLogFunc:(BOOL)enable ;

/// logCallbackForUpload
/// - Parameter level: 0 = verbose, 1 = debug, 2 = info, 6 = warn, 7 = error
- (void)setLogCallback:(void (^)(NSString *info, int level))logCallback;

+ (void)setIsForceInner:(BOOL)forceInner;

+ (BOOL)getIsForceInner;

@end
