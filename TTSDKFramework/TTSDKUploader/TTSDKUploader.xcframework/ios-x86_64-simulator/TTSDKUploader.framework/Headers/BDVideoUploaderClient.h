//
//  BDVideoUploaderClient.h
//  BDFileUpload
//
//  Created by 申明明1 on 2020/5/8.
//  Copyright © 2020 申明明. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BDFUConstDefination.h"
#import "BDExternFileReaderInterface.h"

NS_ASSUME_NONNULL_BEGIN

FOUNDATION_EXTERN NSString *const BDVideoUploadInfoKeyIsFlushUpload;

@interface BDVideoUploadInfo : NSObject

//视频的vid，
@property (nonatomic,copy) NSString* vid;
//素材的mid，
@property (nonatomic,copy) NSString* mid;
//视频的oid，即访问视频的uri，
@property (nonatomic,copy) NSString* oid;
// 视频的md5
@property (nonatomic,copy) NSString* md5;
// 视频的媒体信息，例如宽，高，文件大小
@property (nonatomic,copy) NSDictionary* videoMetaInfo;
// 视频的加密信息，主要是IM场景下的加密信息
@property (nonatomic,copy) NSDictionary* encryptionInfo;
// 封面的uri。
@property (nonatomic,copy) NSString* coverURI;
// Callback args when upload did finish.
@property (nonatomic, copy, nullable) NSString *callbackArgs;

/// For extra information
/// e.g. @{BDVideoUploadInfoKeyIsFlushUpload: @0}
@property (nonatomic, copy, nullable) NSDictionary *userInfo;

@end

@class BDVideoUploaderClient;
@protocol BDVideoUploadClientDelegate <NSObject>

/// 视频上传完成回调
/// @param uploadClient 视频上传对象
/// @param videoInfo 视频上传完成的回调信息
/// @param error 如果上传失败，则会返回error
- (void)videoUpload:(nonnull BDVideoUploaderClient*)uploadClient didFinish:(nullable BDVideoUploadInfo *)videoInfo error:(nullable NSError *)error;

/// default,视频上传进度回调
/// @param uploadClient 视频上传对象
/// @param progress 视频上传的进度，
- (void)videoUpload:(nonnull BDVideoUploaderClient*)uploadClient progressDidUpdate:(NSInteger)progress;


/// 视频断点续传错误回调
/// @param uploadClient 视频上传对象
@optional
- (void)videoUploadDiskResumeFailed:(nonnull BDVideoUploaderClient*)uploadClient;

/// 获取网络状态，如果有网请返回BDNetWorkStateIsAvailable，无网请返回BDNetWorkStateIsNotReachable
/// @param uploadClient 视频上传对象
- (BDNetWorkState)videoUploadGetNetState:(nonnull BDVideoUploaderClient*)uploadClient;

/// 媒资信息
/// @param uploadClient 视频上传对象
- (NSString *)videoUploadGetMetaString:(nonnull BDVideoUploaderClient*)uploadClient;

/// 视频上传关键日志信息，请把这些信息写入ALog
/// @param uploadClient 视频上传对象
/// @param logInfo 日志信息
- (void)videoUpload:(nonnull BDVideoUploaderClient*)uploadClient onLogInfo:(NSString *)logInfo;
/// 视频上传各个阶段的时间戳回调
/// @param stage 10001,1002,1003,1004,1005 阶段
/// @param timestamp 各个阶段结束的时间戳
- (void)videoUpload:(nonnull BDVideoUploaderClient*)uploadClient updateVideoStage:(BDVideoUploadStage)stage timestamp:(NSTimeInterval)timestamp;
//- (void)videoUpload:(nonnull BDVideoUploaderClient*)uploadClient updateVideoEventLog:(NSDictionary * _Nonnull)event;

- (void)videoUpload:(nonnull BDVideoUploaderClient*)uploadClient didFinish:(nullable BDVideoUploadInfo *)videoInfo failNum:(NSInteger)failNum;

/// for backgroundTask,call progressHandle instead
/// for default, call " - (void)videoUpload:(nonnull BDVideoUploaderClient*)uploadClient updateVideoStage:(BDVideoUploadStage)stage timestamp:(NSTimeInterval)timestamp" instead
/// @param uploadClient uploadClient
/// @param progress upload progress
- (void)videoUpload:(nonnull BDVideoUploaderClient*)uploadClient progressDidUpdate:(NSInteger)progress identifier:(nullable NSString *)identifier DEPRECATED_MSG_ATTRIBUTE("call progressHandle instead");

- (void)videoUpload:(nonnull BDVideoUploaderClient*)uploadClient fileIndex:(NSInteger)index progressDidUpdate:(NSInteger)progress identifier:(nullable NSString *)identifier DEPRECATED_MSG_ATTRIBUTE("call progressHandle instead");

- (void)videoUpload:(nonnull BDVideoUploaderClient *)uploadClient fileIndex:(NSInteger)index videoInfo:(BDVideoUploadInfo *)videoInfo error:(NSError *)error log:(nullable NSString*)log;
/// 视频上传的速度（byte/s）
/// @param uploadClient 上传对象
/// @param speed 图片的上传速度
- (void)videoUpload:(nonnull BDVideoUploaderClient*)uploadClient uploadSpeed:(NSInteger)speed;
@end

typedef void (^CancelCompleteHandle)(int success,NSError* _Nullable error);

typedef void (^ProgressUpdateHandle)(NSInteger progress,NSString* _Nullable identifier);

@interface BDVideoUploaderClient : NSObject

@property (nonatomic, weak) id<BDVideoUploadClientDelegate> delegate;

@property (nonatomic, assign) BDVideoUploadFunctionType uploadActionType; //服务端进行操作

@property (nonatomic, assign) CGFloat snapshot; //截图时间

@property (nonatomic, assign) BOOL backgroundUpload;

///Upload progress callback, not the main thread, do not perform time-consuming operations in it
@property (nonatomic, copy) ProgressUpdateHandle progressHandle;

/*
 参数    类型    描述
 Config    map[string]string    加密配置
 PolicyParams    map[string]string    加密参数
 */
@property (nonatomic, copy) NSDictionary *encryptionInput; //加密参数
/**
 用文件路径初始化上传对象

 @param filePath filePath to upload
 @return BDVideoUploaderClientTop
 */
- (instancetype)initWithFilePath:(NSString *)filePath;

- (instancetype)initWithArrayFilePath:(NSArray<NSString *>*)filePathArray;


/// 用reader来初始化上传接口
/// @param reader 如果是边合成边上传，请通过此接口进行初始化
- (instancetype)initWithReader:(id<BDExternFileReaderInterface>) reader;
- (instancetype)initWithArrayReader:(id<BDExternFileReaderInterface>) reader
                                num:(int)fileNum
                               type:(int)readerType;
/**
 videoHost

 @param hostName hostName
 */
- (void)setVideoHostName:(NSString *)hostName;
- (void)setVideoSceneTag:(NSString *)sceneTag;
- (void)setEstimatedVideoInfo:(NSDictionary *) estimatedVideoInfo;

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
 BDFileUploadBackUpNetworkType       NSNumber(BDNetworkType)  备网络库类型                           NO
 BDFileUploadIsPrivateVideo              NSNumber(BOOL)   是否是隐私视频上传                           NO
 BDFileUploadDataTransportProtocol   NSNumber(BDDataTransportProtocol) 传输协议                      NO
 */
- (void)setUploadConfig:(NSDictionary*)config;
// set disk resume config key;
- (void)setDiskResumeUniqueKey:(NSString *)cacheKey;
/**
 上传鉴权相关的配置
 
 @param parameter
 key                           type                  Describe         necessary
 BDFileUploadAccessKey       NSString                AccessKey           YES
 BDFileUploadSecretKey       NSString                SecretKey           YES
 BDFileUploadSessionToken    NSString                SessionToken        YES
 BDFileUploadSpace           NSString                spaceName           YES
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

/**
 停止上传，并释放底层上传对象，释放后不能够继续进行上传
 */
- (void)close;

- (void)asyncClose;

/**
 获取上传速度：byte/s
 */
- (NSInteger) fetchUploadSpeed;

/**
 开启上传速度回调，默认false
 */
+ (void)enableSpeedCount:(BOOL)enable;

/**
 

 @param parameter
    key                             type                      Describe            necessary
 BDFileUploadFileType             NSString               "video" or "audio"          YES
 BDFileUploadTraceId              NSString                标识一个上传的traceid         YES
 BDFileUploadCustomedParameter    NSString                1001需要携带的自定义参数       YES
 BDFileUploadUserReference        NSString                Service transparent transmission parameters                  NO
 */
- (void)setRequestParameter:(NSDictionary*)parameter;

- (void)setCustomHttpHeaders:(NSDictionary*)parameter;


///如果开了预发布加密二期，则用户点击了发布，才会对视频进行解密
- (void)allowMergeUpload;

/// 如果在用户取消发布的时候，需要删除server预发布的视频片段，请调用此接口，
/// 请注意：此接口是个网络请求，
/// @param handle 取消成功或者失败
- (void)asyncCancelUpload:(CancelCompleteHandle _Nullable)handle;

/// 打开并设置预发布加密开关
/// @param encryptionMode 请看BDPreUploadMode
- (void)setPreUploadEncryptionMode:(BDPreUploadMode)encryptionMode;

/// 把测速接口设置给uploadClient
/// @param context 测速返回的context
/// @param speed 测出来的速度值
/// @param speedThreshold 设置的速度阀值
- (void)setVideoContext:(NSString *_Nonnull)context speed:(int)speed speedThreshold:(int)speedThreshold;

/// 打开并设置云端视频 metaData
- (void)setVideoMetaData:(NSString * _Nullable)metaData;

@end

NS_ASSUME_NONNULL_END
