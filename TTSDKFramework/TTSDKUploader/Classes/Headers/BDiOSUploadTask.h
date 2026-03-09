//
//  BDiOSUploadTask.h
//  BDFileUploaderDemo
//
//  Created by 申明明1 on 2021/5/27.
//  Copyright © 2021 申明明1. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger , BDiOSUploadTaskErrorCode) {
    ErrorCodeCreateFileFailed = -100000,
    ErrorCodeWriteFileFailed = -99999,
    ErrorCodeRequestOrDataIsNUll,
    
};

typedef void (^TaskCompletion)(NSData * _Nullable data, NSURLResponse * _Nullable response , NSError * _Nullable error, NSString * _Nullable identifier);

@interface BDiOSUploadTask : NSObject

- (void)asynSendRequest:(NSURLRequest *)request readTimeout:(NSTimeInterval)readTimeout writeTimeout:(NSTimeInterval)writeTimeout completion:(TaskCompletion)taskCompletion;

- (void)asynSendRequest:(NSURLRequest *)request readTimeout:(NSTimeInterval)readTimeout writeTimeout:(NSTimeInterval)writeTimeout data:(NSData*)data completion:(TaskCompletion)taskCompletion;

- (void)synSendRequest:(NSURLRequest *)request readTimeout:(NSTimeInterval)readTimeout writeTimeout:(NSTimeInterval)writeTimeout completion:(TaskCompletion)taskCompletion;

- (void)synSendRequest:(NSURLRequest *)request readTimeout:(NSTimeInterval)readTimeout writeTimeout:(NSTimeInterval)writeTimeout data:(NSData*)data completion:(TaskCompletion)taskCompletion;


- (void)synSendRequest:(NSURLRequest *)request readTimeout:(NSTimeInterval)readTimeout writeTimeout:(NSTimeInterval)writeTimeout filePath:(NSString *)filePath completion:(TaskCompletion)taskCompletion;


- (void)cancelTask;

+ (NSString *)getFilePathDir;

+ (BOOL)createFile:(NSString*)filePath data:(NSData*)data;

+ (int64_t)fileSizeByfilePath:(NSString *)filePath;

+ (void)removeFilePath:(NSString *)filePath;

@end

NS_ASSUME_NONNULL_END
