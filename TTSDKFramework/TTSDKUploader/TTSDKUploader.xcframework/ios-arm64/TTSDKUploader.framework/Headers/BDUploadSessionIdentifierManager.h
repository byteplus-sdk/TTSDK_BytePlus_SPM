//
//  BDUploadSessionIdentifier.h
//  BDFileUploader
//
//  Created by 申明明1 on 2021/11/25.
//  Copyright © 2021 申明明1. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef void(^SessionCompletion)(void);

typedef void(^UpdateIdentifier)(NSString *identifier);

@interface BDUploadSessionIdentifierManager : NSObject

+ (instancetype) shareInstance;

@property (nonatomic , copy) UpdateIdentifier updateIdentifier;

- (void)addIdentifier:(NSString *)identifier;

/// 储存identifier对应的block，这个block要包含- (void)application:(UIApplication *)application handleEventsForBackgroundURLSession:(NSString *)identifier completionHandler:(void (^)(void))completionHandler 里面的completionHandler
/// @param completion 包含- (void)application:(UIApplication *)application handleEventsForBackgroundURLSession:(NSString *)identifier completionHandler:(void (^)(void))completionHandler 里面的completionHandler 的block
/// @param identifier 返回的identifier
- (void)setCompletion:(SessionCompletion)completion identifier:(NSString *)identifier;

- (void)runCompletionByIdentifier:(NSString *)identifier;

- (BOOL)containsIdentifier:(NSString *)identifier;

- (BOOL)containsCompletionByidentifier:(NSString *)identifier;

- (void)notify;

- (void)wait;

@end

NS_ASSUME_NONNULL_END
