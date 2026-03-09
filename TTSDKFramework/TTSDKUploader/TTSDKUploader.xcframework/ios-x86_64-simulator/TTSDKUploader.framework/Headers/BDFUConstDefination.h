//
//  BDFileUploadConstDefination.h
//  BDFileUpload
//
//  Created by 申明明 on 2018/10/23.
//  Copyright © 2018年 gkz. All rights reserved.
//
#import <VideoToolbox/VideoToolbox.h>
#ifndef BDFUConstDefination_h
#define BDFUConstDefination_h

#define BDFileInvokeBlock(block, ...) \
if (block)                      \
block(__VA_ARGS__)

typedef NS_OPTIONS(NSUInteger, BDVideoUploadFunctionType) {
    BDVideoUploadFunctionTypeNoProcess = 0,//不做处理
    BDVideoUploadFunctionTypeEncryption = 1,//加密，服务端加密
};
typedef NS_OPTIONS(NSUInteger, BDImageUploadFunctionType) {
    BDImageUploadFunctionTypeNoProcess = 0,//不做处理
    BDImageUploadFunctionTypeEncryption = 1,//加密，服务端加密
    BDImageUploadFunctionTypeGetMedia = 2,//获取属性信息
    BDImageUploadFunctionTypeUploadMediaLog = BDImageUploadFunctionTypeGetMedia //Upload image quality data
};
typedef NS_OPTIONS(NSUInteger, BDObjectUploadFunctionType) {
    BDObjectUploadFunctionTypeNoProcess = 0,//不做处理
    BDObjectUploadFunctionTypeEncryption = 1,//加密，服务端加密
    BDObjectUploadFunctionTypeGetMedia = 2,//获取属性信息
};

typedef NS_OPTIONS(NSInteger, BDImageCommitType) {
    BDImageCommitTypeNoCommit = 0,
    BDImageCommitTypeCommit = 1,
    BDImageCommitTypeNoDepend = 2,
};

typedef NS_OPTIONS(NSUInteger,BDUploadHttpsOpen) {
    BDUploadHttpsOpenAllClose = 0, //全关闭
    BDUploadHttpsOpenAll = 1, //全走https
    BDUploadHttpsOpen1001 = 1 << 1, //1001走https
    BDUploadHttpsOpen1002 = 1 << 2, //1002走https
    BDUploadHttpsOpen1003 = 1 << 3, //1003走https
    BDUploadHttpsOpen1004 = 1 << 4, //1004走https
    BDUploadHttpsOpen1005 = 1 << 5, //1005走https
};

typedef NS_OPTIONS(NSUInteger, BDNetworkRoutMode) {
    BDNetworkRoutModeDomain = 0,
    BDNetworkRoutModeTopNHost = 1,
};
typedef NS_ENUM(NSInteger, BDVideoContextType) {
    BDVideoContextTypeRoutFirst = 0,
    BDVideoContextTypeRoutALL = 1,
};

//BDFileUploadType
typedef NS_ENUM(NSInteger, BDFileUploadiOSDNSParserType) {
    BDFileUploadiOSDNSParserTypeUnknow    =  0,
    BDFileUploadiOSDNSParserTypeLocal     =  1,
    BDFileUploadiOSDNSParserTypeAli       =  2,
    BDFileUploadiOSDNSParserTypeTT        =  3,
    BDFileUploadiOSDNSParserTypeGoogle    =  4,
};
typedef NS_ENUM(NSInteger, BDVideoUploadStage) {
    BDVideoUploadStageOneEndTime = 1001,
    BDVideoUploadStageTwoEndTime = 1002,
    BDVideoUploadStageThreeEndTime = 1003,
    BDVideoUploadStageFourEndTime = 1004,
    BDVideoUploadStageFiveEndTime = 1005,
};
typedef NS_ENUM(NSInteger, BDImageUploadStage) {
    BDImageUploadStageOneEndTime = 2001,
    BDImageUploadStageTwoEndTime = 2002,
    BDImageUploadStageThreeEndTime = 2003,
    BDImageUploadStageFourEndTime = 2004,
    BDImageUploadStageFiveEndTime = 2005,
    BDImageUploadStageFourOneEndTime = 20041,
};
typedef NS_ENUM(NSInteger, BDNetworkType) {
    BDNetworkTypeNone = -1, //仅对backup网络库有效
    BDNetworkTypeOwn = 0,
    BDNetworkTypeTTNet = 1,
};

typedef NS_ENUM (NSInteger, BDPreUploadMode) {
    BDPreUploadModeNone = 0, // 不打开预发布加密
    BDPreUploadModeMerge = 1, //预发布一期，即分片不进行加密，发布之后才会合并分片。
    BDPreUploadModeAESEncryption = 2, // 预发布加密二期，即分片进行加密，发布之后才会解密并合并分片
};

typedef NS_ENUM(NSInteger, BDNetWorkState) {
    BDNetWorkStateIsUnknown = - 1, // 网络状态未知
    BDNetWorkStateIsNotReachable = 0, //没有网络
    BDNetWorkStateIsAvailable = 1, //有网络
};

typedef NS_ENUM(NSInteger, BDDataTransportProtocol) {
    BDDataTransportProtocolHttpVersion1 = 0,
    BDDataTransportProtocolHttpVersion2 = 1,
    BDDataTransportProtocolHttpGQuic = 2,
};

typedef NS_ENUM(NSInteger, BDAuthType) {
    BDAuthTypeSTS2 = 0,
    BDAuthTypeServerAuth = 1,
};

typedef NS_ENUM(NSInteger, BDExternReaderMode) {
    BDExternReaderModeSkipHeaderFirst = 0, // 边合成边上传
    BDExternReaderModeSequence = 1, // 边录制边上传
};

typedef NS_ENUM(NSInteger, BDSDKRetryPolicy) {
    BDSDKRetryPolicyMaxFailTime,
    BDSDKRetryPolicyMaxRetryCount,
};

/// Flush upload: check if the file has already been uploaded,
/// if so, then overwrite or respond quickly by `mode`.
/// otherwise, upload it as a new resource.
typedef NS_ENUM(NSInteger, BDUploadFlushUploadMode) {
    /// Treated as the same file when both filename and md5 are the same
    BDUploadFlushUploadModeFileNameAndMd5 = 1,
    /// The same md5 is regarded as the same file
    BDUploadFlushUploadModeMd5 = 2,
};

/// CommitUploadInfo(1005 stage), Server should GetMeta asynchronously or not
typedef NS_ENUM(NSInteger, BDVideoUploadGetMetaMode) {
    BDVideoUploadGetMetaModeSync = 0,
    BDVideoUploadGetMetaModeAsync = 1,
};

typedef NS_ENUM(NSInteger,BDPreHeatMode) {
    BDPreHeatModeDefault = 0,
    BDPreHeatModeReader = 1,
    BDPreHeatModeStorageDisk = 2,
    BDPreHeatModeUseStorageDisk = 3,
};

typedef void (^PreHeatCompletion)(BOOL success, NSError* _Nullable error);

static NSString *const BDUploadImageErrorMsgKey   = @"message";
static NSString *const BDUploadImageErrorCodeKey  = @"code";

// 上传的配置
// 单个分片的重试次数
extern NSString *const BDFileUploadSliceRetryCount;
// 文件的重试次数
extern NSString *const BDFileUploadFileRetryCount;
// 单次建联超时
extern NSString *const BDFileUploadTcpOpenTimeOutMilliSec;
// 总建联超时时间
extern NSString *const BDFileUploadMaxFailTimes;
// 传输超时
extern NSString *const BDFileUploadTranTimeOutUnit;
// 网络的读写超时
extern NSString *const BDFileUploadRWTimeout;
// 复用连接的超时时间，防止老连接质量变差，导致的上传速度变慢
extern NSString *const BDFileUploadAliveMaxFailTime;
// datatransport protocol;
extern NSString *const BDFileUploadDataTransportProtocol;
// 分片大小
extern NSString *const BDFileUploadSliceSize;
// 服务端的抽帧时间戳
extern NSString *const BDFileUploadSnapshotTime;
// 视频上传的并发数量
extern NSString *const BDFileUploadSocketNum;
// https开关，具体值请看BDUploadHttpsOpen 这个枚举
extern NSString *const BDFileUploadHttpsEnable;
// 是否开启http dns
extern NSString *const BDFileUploadExternDNSEnable;
// 开启TTNet的开关
//extern NSString *const BDFileUploadExternNetValue;
extern NSString *const BDFileUploadEnableLogCallBack;
//turn on image pre upload
extern NSString  *const BDFileUploadEnablePreUploadApply;
// 是否开启大文件上传
extern NSString *const BDFileUploadEnableBigFile;
// 是否开启 logical-part、pre-logical-part 上传
extern NSString *const BDFileUploadEnableLogicalPart;
// 是否开启大文件上传 for object
extern NSString *const  BDFileUploadEnableBigFileForObject;
// 设置大文件 gateway 的阈值
extern NSString *const  BDFileUploadGatewayFileSizeThreshold;
// 设置是否走边录制边上传
extern NSString *const BDFileUploadExternReaderMode;
// 设置限速 <= 0 为不限制
extern NSString *const BDFileUploadMaxUploadSpeedThresh;
// 设置隐私视频
extern NSString *const BDFileUploadIsPrivateVideo;
// 设置服务端 GCM 加密
extern NSString *const BDFileUploadEnableGcmEnc;

extern NSString *const BDFileUploadMainNetworkType;
extern NSString *const BDFileUploadBackUpNetworkType;

// 所需要上传到的空间
extern NSString *const BDFileUploadSpace;
extern NSString *const BDFileUploadServiceID;
// 文件类型
extern NSString *const BDFileUploadFileTypeStr;

extern NSString *const BDFileUploadEnableCommitUpload;


//视频的处理方法
extern NSString *const BDFileUploadConfig;
extern NSString *const BDFileUploadPolicyParams;

extern NSString *const BDFileUploadDeviceID;// 设置 deviceID
extern NSString *const BDFileUploadEnableBOE; //设置是否开启BOE
extern NSString *const BDFileUploadTraceId; //traceId
extern NSString *const BDFileUploadCustomedParameter; //业务自定义的1001 请求附加参数。
extern NSString *const BDFileUploadUserReference; 


extern NSString *const BDFileUploadImagePathKey;
extern NSString *const BDFileUploadAppKeyKey;
extern NSString *const BDFileUploadSessionTokenKey;
extern NSString *const BDFileUploadEnableCommitUpload;
extern NSString *const BDFileUploadSkipMeta;
extern NSString *const BDFileUploadTTNetFallbackOption;

// AK,SK,sessionToken
extern NSString *const BDFileUploadAccessKey;
extern NSString *const BDFileUploadSecretKey;
extern NSString *const BDFileUploadSessionToken;
extern NSString *const BDFileUploadExpiredTime;
extern NSString *const BDFileUploadQueryAuth;
extern NSString *const BDFileUploadAuthType;
extern NSString *const BDFileUploadSliceThreshold;
extern NSString *const BDFileUploadMaxConcurrentFileNum;

// disk resume option
extern NSString *const BDFileUploadDiskResumeOption;
// retry states option
extern NSString *const BDFileUploadRetryStatesOption;

static NSString *const BDUploadVideoErrorMsgKey   = @"message";
static NSString *const BDUploadVideoErrorCodeKey  = @"code";
static NSString *const BDUploadVideoErrorRedirectLocation  = @"redirectlocation";

static NSString *const BDUploadNotifyWhat = @"UploadNotifyWhat";
static NSString *const BDUploadNotifyParameter = @"UploadNotifyParameter";
static NSString *const BDUploadNotifyLifeID = @"UploadNotifyLifeID";
static NSString *const BDUploadNotifyLog = @"UploadNotifyLog";

// ttnet timeout
extern NSString *const BDFileUploadSocketConnectTimeout;
extern NSString *const BDFileUploadSocketReadTimeout;
extern NSString *const BDFileUploadSocketWriteTimeout;
extern NSString *const BDFileUploadTotalRequestTimeout;
extern NSString *const BDFileUploadSDKMaxRetryCount;
extern NSString *const BDFileUploadSDKRetryPolicy;
extern NSString *const BDFileUploadSDKMaxRetryTimeout;
extern NSString *const BDFileUploadE2EEncOption;
extern NSString *const BDFileUploadE2EEncAESKey;
extern NSString *const BDFileUploadE2EEncPublicKey;

static NSString *const BDUploadErrorDomainVideo = @"UploadErrorDomainVideo";

static NSString *const BDUploadErrorDomainImage = @"UploadErrorDomainImage";

static NSString *const BDUploadErrorDomainObject = @"UploadErrorDomainObject";

#ifdef __TOB__
// 云控相关
extern NSString * _Nonnull const BDUploadCloudFetchTimeKey;
extern NSString * _Nonnull const BDUploadCloudCNDomain;
extern NSString * _Nonnull const BDUploadCloudSGDomain;
extern NSString * _Nonnull const BDUploadCloudBOEDomain;
extern NSString * _Nonnull const BDUploadCloudMYADomain;
extern NSUInteger          const BDUploadCloudDefaultFetchInterval;
extern NSString * _Nonnull const BDUploadCloudAid;
extern NSString * _Nonnull const BDUploadCloudOS;
extern NSString * _Nonnull const BDUploadCloudAppVersion;
extern NSString * _Nonnull const BDUploadCloudSDKVersion;
extern NSString * _Nonnull const BDUploadCloudOSVersion;
extern NSString * _Nonnull const BDUploadCloudAppName;
extern NSString * _Nonnull const BDUploadCloudUserID;
extern NSString * _Nonnull const BDUploadCloudDeviceID;
extern NSString * _Nonnull const BDUploadCloudChannel;
extern NSString * _Nonnull const BDUploadCloudDevicePlatform;
extern NSString * _Nonnull const BDUploadCloudDeviceBrand;
extern NSString * _Nonnull const BDUploadCloudDeviceType;
extern NSString * _Nonnull const BDUploadCloudResolutionWidth;
extern NSString * _Nonnull const BDUploadCloudResolutionHeight;
extern NSString * _Nonnull const BDUploadCloudUpdateVersionCode;
extern NSString * _Nonnull const BDUploadCloudSettingsTime;
extern NSString * _Nonnull const BDUploadCloudOK;

extern NSString * _Nonnull const BDUploadCloudGeneralSettings;
extern NSString * _Nonnull const BDUploadCloudCustomSettings;
extern NSString * _Nonnull const BDUploadCloudFetchInterval;
extern NSString * _Nonnull const BDUploadCloudHttpDNSSettings;
extern NSString * _Nonnull const BDUploadCloudNetworkSettings;
extern NSString * _Nonnull const BDUploadCloudControlSettings;
extern NSString * _Nonnull const BDUploadCloudBasicSettings;
extern NSString * _Nonnull const BDUploadCloudAllowLogType;
extern NSString * _Nonnull const BDUploadCloudLogMonitor;
extern NSString * _Nonnull const BDUploadCloudHostName;
extern NSString * _Nonnull const BDUploadCloudRegionName;
extern NSString * _Nonnull const BDUploadCloudFileRetryCount;
extern NSString * _Nonnull const BDUploadCloudSliceSettings;
extern NSString * _Nonnull const BDUploadCloudSliceRetryCount;
extern NSString * _Nonnull const BDUploadCloudSocketNumber;
extern NSString * _Nonnull const BDUploadCloudSliceSize;
extern NSString * _Nonnull const BDUploadCloudSliceThreshold;
extern NSString * _Nonnull const BDUploadCloudSpeedThreshold;
extern NSString * _Nonnull const BDUploadCloudHttpsEnabled;
extern NSString * _Nonnull const BDUploadCloudAliveMaxFailTime;
extern NSString * _Nonnull const BDUploadCloudMaxFailTime;
extern NSString * _Nonnull const BDUploadCloudTcpOpenTimeout;
extern NSString * _Nonnull const BDUploadCloudSocketRWTimeout;
extern NSString * _Nonnull const BDUploadCloudSocketTranTimeout;
extern NSString * _Nonnull const BDUploadCloudHttpDNSBackupDomain;
extern NSString * _Nonnull const BDUploadCloudHttpDNSIP;
extern NSString * _Nonnull const BDUploadCloudHttpDNSKey;
extern NSString * _Nonnull const BDUploadCloudHttpDNSAccount;
extern NSString * _Nonnull const BDUploadCloudHttpDNSEnabled;
extern NSString * _Nonnull const BDUploadCloudExternDNSEnabled;

#endif

#endif /* TTFUVideoKitConstDefination_h */
