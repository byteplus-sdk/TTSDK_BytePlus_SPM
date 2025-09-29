//
//  LiveStreamHelper.h
//  LiveStreamFramework
//
//  Created by wangkecheng on 2018/9/17.
//  Copyright © 2018 wangkecheng. All rights reserved.
//

#import <UIKit/UIKit.h>
#import "CommonMacros.h"
#import <objc/runtime.h>
#import "LSMacros.h"
#import <CoreMedia/CoreMedia.h>

#define USE_FEEDBACK_LOOP 0

// 设置weak 属性
#define LS_SET_WEAK_ASSOCIATE(obj, target, key) do{\
    LSWeakProxy *proxy = [[LSWeakProxy alloc] init];\
    proxy.weakObject = obj;\
    objc_setAssociatedObject(target, key, proxy, OBJC_ASSOCIATION_RETAIN_NONATOMIC);\
} while(0);

// 获取weak 属性
#define LS_GET_WEAK_ASSOCIATE(target, key) \
[LSWeakProxy LS_GET_WEAK_ASSOCIATE:target withKey:key];

typedef NS_ENUM(NSInteger, LSApplicationStatus) {
    LSApplicationStatusBecomeActive,
    LSApplicationStatusForeground,
    LSApplicationStatusWillResignActive,
    LSApplicationStatusBackground,
};

typedef NS_ENUM(NSInteger, LSLinkEvent) {
    LSLinkEvent_pushLocalVideoBuffer,
    LSLinkEvent_pushLocalAudioBuffer,
};


@protocol LiveStreamAPPStatusProtocol <NSObject>

- (void)appStatusDidChanged:(LSApplicationStatus)status;

@end

@interface LSIHelper : NSObject
+ (void)swizzleForClass:(Class)cls oriSEL:(SEL)originalSelector newSEL:(SEL)swizzledSelector;

+ (void)swizzleForClass:(Class)cls oriSEL:(SEL)originalSelector fromClass:(Class)newClass newSEL:(SEL)swizzledSelector;

+ (instancetype)sharedInstance;

+ (void)registerAppStatusNofity:(id)handler withCallback:(void(^)(LSApplicationStatus status))block;

- (void)notifyListenerNewEvent:(LSLinkEvent)event value:(NSObject *)value;

+ (void)registerLinkEventNofity:(id)handler withCallback:(void(^)(LSLinkEvent event,NSObject *value))block;

@property (nonatomic, readonly) LSApplicationStatus appStatus;

/*
 * fmt 支持 I420 y420 nv12 nv21
 */
+ (CVPixelBufferRef)generateCVPixelBufferWithFmt:(OSType)fmt
                                         yBuffer:(void *)yBuffer
                                         uBuffer:(void *)uBuffer
                                         vBuffer:(void *)vBuffer
                                         yStride:(int)yStride
                                         uStride:(int)uStride
                                         vStride:(int)vStride
                                           width:(int)width
                                          height:(int)height;

+ (CVPixelBufferRef)imageBufferFromImage:(UIImage *)image;

// 目前只有 demo 和 IM 使用了 LiveCoreCamera，demo 为了测试 KTV 开摄像头的功能，
// 需要控制 didCaptureVideoSampleBuffer 里是否丢弃（不处理）摄像头的输出：没开摄像头时丢弃，开摄像头不丢弃。
// 中台会自己控制好是否启动视频采集，其数据流程也不会涉及 didCaptureVideoSampleBuffer。
+ (BOOL)shouldDropLiveCoreCameraOutput;

+ (BOOL)closeCapture;
+ (BOOL)closePreview;
+ (BOOL)closeEffect;
+ (BOOL)closeEncode;
+ (BOOL)closePushStream;
+ (void)cleanTestStatus;

BOOL isCloseEncode(void);
BOOL isClosePushStream(void);

/**
 创建AudioBufferList对象，生成对象的持有者手动管理其内存
 */
+ (AudioBufferList *)createBufferListWith:(uint32_t)numberBuffers size:(uint32_t)bufferSize channel:(uint32_t)numberChannels;

/**
 将源bufferList的内容复制到目标bufferList
 */
+ (void)copyBufferList:(AudioBufferList* const)dst src:( AudioBufferList* const)src;

/**
 清理AudioBufferList对象占用的内存，函数返回时，指向原bufferList的指针将置为NULL
 */
+ (void)destroyBufferList:(AudioBufferList**)pBufferList;

+ (NSString *)setPriorityForUrl:(NSString *)url;

+ (NSString *)addQueryForURL:(NSString *)url withName:(NSString *)name value:(NSString *)value;


@end

@interface LSIParamRecordHelper : NSObject

+ (instancetype)sharedInstance;

@property (nonatomic, assign) BOOL enableVideoInfoStatistic;

@property (nonatomic, strong, readonly) NSDictionary<NSNumber *,NSString*> *layer_id_map;
- (void)setLayerIdMap:(NSDictionary<NSNumber *,NSString*> *)map;

@end



@interface LSWeakProxy : NSObject
@property (nonatomic, weak) id<NSObject> weakObject;
+ (id)LS_GET_WEAK_ASSOCIATE:(id _Nonnull)target withKey:(const void * _Nonnull)key;
@end

@interface NSNumber (LiveStreamNumber)

+ (NSNumber *)ls_number:(double)number precision:(int)precision;

@end

@interface LiveStreamParamBuilder : NSObject
- (void)setSize:(CGSize)size;
- (void)setFps:(int)fps;
- (void)setDefaultBitrate:(int)defaultBitrate minBitrate:(int)minBitrate maxBitrate:(int)maxBitrate;
- (void)setAudioBitrate:(int)audioBitrate;

/**
 * 切换CAE算法开关
 * @param enable: `YES`: 开启CAE算法；`NO`：关闭CAE算法
 */
- (void)enableSiti:(BOOL)enable;
- (void)updateSiti:(BOOL)enableBpsAdjust :(BOOL)enableFpsAdjust;

/**
 * 设置B帧码率系数
 * @param ratio: 非FLT\_MAX: 新的码率系数值；FLT\_MAX: 恢复初始值
 */
- (void)setBFrameBitrateRatio:(double)ratio;

/**
 * 切换视频降噪算法开关
 * @param enable: `YES`: 开启降噪算法；`NO`：关闭降噪算法
 */
- (void)enableVideoDenoise:(BOOL)enable;
/**
 * 设置视频降噪算法码率系数：非FLT\_MAX: 新的码率系数值；FLT\_MAX: 恢复初始值
 * @param ratioV1: 降噪算法V1的码率系数
 * @param ge1080pRatio: 降噪算法V2的1080p及以上分辨的码率系数
 * @param lt1080pRatio: 降噪算法V2的1080p以下分辨的码率系数
 */
- (void)setVideoDenoiseBitrateRatios:(double)ratioV1
                        ge1080pRatio:(double)ge1080pRatio
                        lt1080pRatio:(double)lt1080pRatio;

- (NSDictionary *)build;
@end
