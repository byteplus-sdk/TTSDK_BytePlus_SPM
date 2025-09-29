//
//  LCStreamingDisplayInfo.h
//  LiveCore
//
//  Created by ByteDance on 2022/7/27.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface LCStreamingDisplayInfo : NSObject
+ (instancetype)sharedInstance;

+ (void)updateStreamingDisplayInfo:(NSDictionary *) inputDic;
+ (void)updateInteractDisplayInfo:(NSDictionary *) inputDic;
+ (void)updateBoolStatusFromInputDict:(NSDictionary *) inputDic;
+ (void)updateImageResolutionFromVideoGraph:(NSString *) videoGraph;

+ (NSDictionary*)showStreamingDisplayInfo;
+ (NSDictionary*)showInteractDisplayInfo;

+ (BOOL)isStreamingDisplayInfoEnable;
+ (void)setisStreamingDisplayInfoEnable:(BOOL) isEnable;
@end

NS_ASSUME_NONNULL_END
