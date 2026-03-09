//
//  BDImageXUploaderClient.h
//  BDFileUpload
//
//  Created by 申明明1 on 2020/5/8.
//  Copyright © 2020 申明明. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BDFUConstDefination.h"
#import "BDExternFileReaderInterface.h"
NS_ASSUME_NONNULL_BEGIN

@interface BDUploadImageXInfo : NSObject
/* for Encryption ,imageId is encrypted ImageId,

 */
@property (nonatomic, assign) NSInteger fileIndex;
//In case of encryption, use  Uri inside encryInfo instead of storeId
@property (nonatomic, copy) NSString *storeId;

@property (nonatomic, copy) NSDictionary *metainfoDict;

@property (nonatomic, copy) NSString *encryInfo;
// store end2end encryption info, aes key, iv.
@property (nonatomic) NSMutableDictionary *e2eEncInfoDict;

@end

@class BDImageXUploaderClient;
@protocol BDImageXUploadClientDelegate <NSObject>

/// 单张图片上传完成的回调
/// @param uploadClient 上传对象
/// @param fileIndex 图片的索引
/// @param imageInfo 上传出错，返回的值为nil
/// @param error 上传出错，error会有值
- (void)imageXUpload:(nonnull BDImageXUploaderClient*)uploadClient fileIndex:(NSInteger)fileIndex singleImage:(nullable BDUploadImageXInfo *)imageInfo error:(nullable NSError *)error;

/// 单张图片的进度
/// @param uploadClient 上传对象
/// @param fileIndex 图片的索引
/// @param progress 图片的上传进度
- (void)imageXUpload:(nonnull BDImageXUploaderClient*)uploadClient fileIndex:(NSInteger)fileIndex progressDidUpdate:(NSInteger)progress;


/// 上传所有的流程上传完成，在这里面可以进行上传对象的释放
/// @param uploadClient 上传对象
- (void)imageXUploadDidFinish:(nonnull BDImageXUploaderClient*)uploadClient;

/// 获取此时的网络状态，如果有网，则返回有网，无网返回无网
/// @param uploadClient 上传对象
@optional
- (BDNetWorkState)imageXUploadGetNetState:(nonnull BDImageXUploaderClient*)uploadClient;


/// 回调上传的日志，请写入alog，便于排查问题
/// @param uploadClient 上传对象
/// @param logInfo 回调的日志
@optional
- (void)imageXUpload:(nonnull BDImageXUploaderClient*)uploadClient onLogInfo:(NSString *)logInfo;

///  update upload stage end time
/// @param stage 20001,2002,2003,2004,2005 stage
/// @param timestamp  end time
@optional

- (void)imageXUpload:(nonnull BDImageXUploaderClient*)uploadClient updateStage:(BDImageUploadStage)stage timestamp:(NSTimeInterval)timestamp;

/// getString for imageupload log
/// @param uploadClient uploadClient
- (NSString*)imageXUploadGetMediaDataString:(nonnull BDImageXUploaderClient*)uploadClient;

/// file upload complete, but commit is not complete.
/// @param uploadClient uploadClient
- (void)imageXUpoadDidFinishTos:(nonnull BDImageXUploaderClient*)uploadClient;


/// 图片上传的速度（byte/s）
/// @param uploadClient 上传对象
/// @param speed 图片的上传速度
- (void)imageXUpload:(nonnull BDImageXUploaderClient*)uploadClient uploadSpeed:(NSInteger)speed;

@end

typedef void (^CancelCompleteHandle)(int success,NSError* _Nullable error);

typedef void (^PreHeatResultUsedHandle)(BOOL success);

@interface BDImageXUploaderClient : NSObject

@property (nonatomic, weak) id<BDImageXUploadClientDelegate> delegate;

//@property (nonatomic, copy) NSString *cacheKey;

@property (nonatomic, assign) BDImageUploadFunctionType uploadActionType; //服务端进行操作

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

@property (nonatomic, copy) NSArray<NSString *> *fileNames;

@property (nonatomic, copy) NSArray<NSString *> *storeKeys;

@property (nonatomic, copy) PreHeatResultUsedHandle resultUsedHandle;
/// 自定义contentTypes
@property (nonatomic, strong) NSArray<NSString *> *specifiedContentType;

/**
 init

 @param filePaths filePaths to upload
 @return BDVideoUploaderClientTop
 */
- (instancetype)initWithFilePaths:(NSArray<NSString *> *)filePaths;

- (instancetype)initWithImageDatas:(NSArray<NSData *> *)imageDataArrary;

- (instancetype)initWithImageReaders:(NSArray<id<BDExternFileReaderInterface>>*)readerArrary;

-(instancetype)initWithFileNum:(int)num;
/**
 videoHost

 @param hostName hostName
 */
- (void)setImageHostName:(NSString *)hostName;
- (void)setImageSceneTag:(NSString *)sceneTag;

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
 BDFileUploadHttpsEnable             NSNumber(BOOL)           YES is https                         NO
 BDFileUploadTryHttpsEnable          NSNumber(BOOL)           if failed ,try https                 NO
 BDFileUploadExternDNSEnable         NSNumber(BOOL)           whether or not use extern NDS        NO
 BDFileUploadQuicEnable              NSNumber(BOOL)           whether or not use Quic              NO
 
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
 */
- (void)setRequestParameter:(NSDictionary*)parameter;

- (void)setCustomHttpHeaders:(NSDictionary*)parameter;

- (void)allowContinueUpload;

- (void)allowMergeUpload;

/// async http request
- (void)asyncCancelUpload:(CancelCompleteHandle _Nullable)handle;

/// @param encryptionMode  refer BDPreUploadMode
- (void)setPreUploadEncryptionMode:(BDPreUploadMode)encryptionMode;

/// Set file prefix string
/// @param filePrefix It should not start with '/'
- (void)setFilePrefix:(NSString * _Nullable)filePrefix;

/// Set file extension
/// @param fileExtension It should starts with dot. `.JPG rather than JPG`
- (void)setFileExtension:(NSString * _Nullable)fileExtension;

- (void)startPreHeat:(PreHeatCompletion)completion;

- (void)setE2EEncInfoDict:(NSDictionary*)info;

- (void)startPreHeatImageCountThreshold:(int)countThreshold completion:(PreHeatCompletion)completion;
@end

NS_ASSUME_NONNULL_END

