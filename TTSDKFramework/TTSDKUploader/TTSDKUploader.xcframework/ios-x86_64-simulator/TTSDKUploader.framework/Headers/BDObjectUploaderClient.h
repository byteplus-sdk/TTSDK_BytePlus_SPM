//
//  BDImageUploaderClient.h
//  BDFileUpload
//
//  Created by 申明明1 on 2020/5/8.
//  Copyright © 2020 申明明. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BDFUConstDefination.h"
#import "BDExternFileReaderInterface.h"
NS_ASSUME_NONNULL_BEGIN

@interface BDUploadObjectInfo : NSObject
/* for Encryption ,imageId is encrypted ImageId,

 */
@property (nonatomic, assign) NSInteger fileIndex;

@property (nonatomic, copy) NSString *storeId;

@property (nonatomic, copy) NSDictionary *metainfoDict;

@property (nonatomic, copy) NSString *encryInfo;

@end

@class BDObjectUploaderClient;
@protocol BDObjectUploadClientDelegate <NSObject>

- (void)objectUpload:(nonnull BDObjectUploaderClient*)uploadClient fileIndex:(NSInteger)fileIndex singleObject:(nullable BDUploadObjectInfo *)objectInfo error:(nullable NSError *)error;

- (void)objectUpload:(nonnull BDObjectUploaderClient*)uploadClient fileIndex:(NSInteger)fileIndex progressDidUpdate:(NSInteger)progress;

- (void)objectUploadDidFinish:(nonnull BDObjectUploaderClient*)uploadClient;

- (BDNetWorkState)objectUploadGetNetState:(nonnull BDObjectUploaderClient*)uploadClient;


- (void)objectUpload:(nonnull BDObjectUploaderClient*)uploadClient onLogInfo:(NSString *)logInfo;

@end

@interface BDObjectUploaderClient : NSObject

@property (nonatomic, weak) id<BDObjectUploadClientDelegate> delegate;

//@property (nonatomic, copy) NSString *cacheKey;

@property (nonatomic, assign) BDObjectUploadFunctionType uploadActionType; //服务端进行操作

/*
 参数    类型    描述
 Config    map[string]string    加密配置
 PolicyParams    map[string]string    加密参数
 */
@property (nonatomic, copy) NSDictionary *encryptionInput; //加密参数
/*
 参数    类型    描述
 Title    string    标题
 Tags    string    多个标签可用逗号隔开
 Description    string    描述信息
 Category    string    分类信息
 */
@property (nonatomic, copy) NSDictionary *optionInfo; // 添加媒资信息功能
/*
 参数    类型    描述
 TemplateId    string    工作流模版id
 */
@property (nonatomic, copy) NSString *templateId; //工作流模版id

/**
 init

 @param filePaths filePaths to upload
 @return BDObjectUploaderClient
 */
- (instancetype)initWithFilePaths:(NSArray *)filePaths;

- (instancetype)initWithObjectDatas:(NSArray *)objectDataArrary;

- (instancetype)initWithObjectReaders:(NSArray<id<BDExternFileReaderInterface>>*)readerArrary;

/**
 videoHost

 @param hostName hostName
 */
- (void)setObjectHostName:(NSString *)hostName;
- (void)setObjectSceneTag:(NSString *)sceneTag;

/**
 上传的配置策略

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
 BDFileUploadOpenTimeout             NSNumber(NSInteger)      OpenTimeout                          NO
 BDFileUploadCoverTime               NSNumber(float)          CoverTime                            NO
 BDFileUploadHttpsEnable             NSNumber(BOOL)           YES is https                         NO
 BDFileUploadTryHttpsEnable          NSNumber(BOOL)           if failed ,try https                 NO
 BDFileUploadExternDNSEnable         NSNumber(BOOL)           whether or not use extern NDS        NO
 BDFileUploadQuicEnable              NSNumber(BOOL)           whether or not use Quic              NO
 
 */
- (void)setUploadConfig:(NSDictionary*)config;
- (void)setDiskResumeUniqueKey:(NSString *)cacheKey;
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

/**
 

 @param parameter
    key                             type                      Describe            necessary
 BDFileUploadFileType             NSString               "video" or "audio"          YES
 BDFileUploadTraceId              NSString                标识一个上传的traceid         YES
 BDFileUploadCustomedParameter    NSString                1001需要携带的自定义参数       YES
 */
- (void)setRequestParameter:(NSDictionary*)parameter;

- (void)setCustomHttpHeaders:(NSDictionary*)parameter;

- (void)allowContinueUpload;

- (void)asyncClose;

@end

NS_ASSUME_NONNULL_END
