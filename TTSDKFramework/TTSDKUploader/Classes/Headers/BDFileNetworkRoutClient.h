//
//  BDFileNetworkRoutClient.h
//  BDFileUploaderDemo
//
//  Created by 申明明1 on 2020/9/29.
//  Copyright © 2020 申明明1. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BDFUConstDefination.h"

NS_ASSUME_NONNULL_BEGIN

@class BDFileNetworkRoutClient;
@protocol BDFileNetworkRoutClientDelegate <NSObject>


/// 选路回调
/// @param client 选路对象
/// @param type 回调的类型BDVideoContextTypeRoutFirst 为第一次选路的结果，BDVideoContextTypeRoutALL为所有的选路结果
/// @param speed 测速结果
/// @param videoContext 测速回调的context，请传给上传对象
/// @param error 如果测速失败，则返回error
- (void)uploadVideo:(BDFileNetworkRoutClient* _Nonnull)client videoContextType:(BDVideoContextType)type speed:(int)speed videoContext:(NSString* _Nonnull)videoContext error:(NSError * _Nullable)error;

/// 获取网络状态，如果有网请返回BDNetWorkStateIsAvailable，无网请返回BDNetWorkStateIsNotReachable
/// @param uploadClient 选路对象
- (BDNetWorkState)netWorkRoutGetNetState:(nonnull BDFileNetworkRoutClient*)uploadClient;

@end


@interface BDFileNetworkRoutClient : NSObject


@property (nonatomic, weak) id<BDFileNetworkRoutClientDelegate> delegate;

@property (nonatomic, assign) BDVideoUploadFunctionType uploadActionType;

/// 初始化选路对象
/// @param routMode 选路模式
/// @param routWeight 选路的权重
- (instancetype)initWithRoutMode:(BDNetworkRoutMode)routMode routWeight:(NSInteger)routWeight;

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
 BDFileUploadMainNetworkType         NSNumber(BDNetworkType)  主网络库类型                           NO
 BDFileUploadMainNetworkType         NSNumber(BDNetworkType)  备网络库类型                           NO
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

@end
NS_ASSUME_NONNULL_END
