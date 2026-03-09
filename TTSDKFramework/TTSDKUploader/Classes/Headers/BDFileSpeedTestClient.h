//
//  BDFileSpeedTestClient.h
//  BDFileUploaderDemo
//
//  Created by 申明明1 on 2020/9/28.
//  Copyright © 2020 申明明1. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BDFUConstDefination.h"

NS_ASSUME_NONNULL_BEGIN

@class BDFileSpeedTestClient;
@protocol BDFileSpeedTestClientDelegate <NSObject>

/// 测速完成的回调
/// @param client 测速对象
/// @param speed 测出来的速度
/// @param videoContext 测速的context，请传参到上传对象里面
/// @param error 如果出错则为不为nil
- (void)uploadVideo:(BDFileSpeedTestClient* _Nonnull)client speed:(int)speed videoContext:(NSString* _Nonnull)videoContext error:(NSError * _Nullable)error;

/// 获取网络状态，如果有网请返回BDNetWorkStateIsAvailable，无网请返回BDNetWorkStateIsNotReachable
/// @param uploadClient 测速对象
- (BDNetWorkState)speedTestGetNetState:(nonnull BDFileSpeedTestClient*)uploadClient;

@end


@interface BDFileSpeedTestClient : NSObject


@property (nonatomic, weak) id<BDFileSpeedTestClientDelegate> delegate;

@property (nonatomic, assign) BDVideoUploadFunctionType uploadActionType;

/**
 videoHost

 @param hostName hostName
 */
- (void)setVideoHostName:(NSString *)hostName;

/**
 上传的超时，重试次数的配置策略

 @param config
     key                                type                  Describe                         necessary
 BDFileUploadSliceRetryCount         NSNumber(NSInteger)      SliceRetryCount                      NO
 BDFileUploadFileRetryCount          NSNumber(NSInteger)      FileRetryCount                       NO
 BDFileUploadTranTimeOutUnit         NSNumber(NSInteger)      transfer timeout                     NO
 BDFileUploadSliceSize               NSNumber(NSInteger)      SliceSize                            NO
 BDFileUploadSocketNum               NSNumber(NSInteger)      socketNum                            NO
 BDFileUploadMaxFailTimes            NSNumber(NSInteger)      MaxFaileTimes                        NO
 BDFileUploadAliveMaxFailTime        NSNumber(NSInteger)      AliveMaxFailTime                     NO
 BDFileUploadTcpOpenTimeOutMilliSec  NSNumber(NSInteger)      OpenTimeOutMilliSec                  NO
 BDFileUploadRWTimeout               NSNumber(NSInteger)      SliceTimeout                         NO
 BDFileUploadHttpsEnable             NSNumber(BDUploadHttpsOpen)  开启https，可以根据上传阶段分步开      NO
 BDFileUploadExternDNSEnable         NSNumber(BOOL)           whether or not use extern NDS        NO
 */
- (void)setUploadConfig:(NSDictionary*)config;

/**
 Authorization
 
 @param parameter
 key                           type                  Describe         necessary
 BDFileUploadAccessKey       NSString                AccessKey           YES
 BDFileUploadSecretKey       NSString                SecretKey           YES
 BDFileUploadSessionToken    NSString                SessionToken        YES
 */
- (void)setAuthorizationParameter:(NSDictionary*)parameter;

/**
 start upload
 */
- (void)start;

/**
 pause or stop upload
 */
- (void)stop;


- (void)close;

- (void)asyncClose;

/**
 

 @param parameter
    key                             type                      Describe            necessary
 BDFileUploadFileType             NSString               "video" or "audio"          YES
 BDFileUploadTraceId              NSString                标识一个上传的traceid         YES
 BDFileUploadCustomedParameter    NSString                1001需要携带的自定义参数       YES
 */
- (void)setRequestParameter:(NSDictionary*)parameter;

- (void)setCustomHttpHeaders:(NSDictionary*)parameter;

- (void)setEnableSmartUploadTest:(int)enableSmartUploadTest modelURL:(NSString *)modelURL;
@end

NS_ASSUME_NONNULL_END
