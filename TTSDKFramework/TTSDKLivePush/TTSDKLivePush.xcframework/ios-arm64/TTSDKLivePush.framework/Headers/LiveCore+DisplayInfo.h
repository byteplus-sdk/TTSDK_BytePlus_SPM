//
//  LiveCore+DisplayInfo.h
//  LiveCore
//
//  Created by ByteDance on 2022/8/2.
//

#import "LiveCore.h"

NS_ASSUME_NONNULL_BEGIN

@interface LiveCore (DisplayInfo)
// 推流获取debug参数展示信息
+ (NSDictionary*)showStreamingDisplayInfo;
// 连麦获取debug参数展示信息
+ (NSDictionary*)showInteractDisplayInfo;
// 获取展示信息的开关，默认为NO，需要调用获取信息方法时先将开关置为YES，调用接口前需要先判断开关状态
+ (BOOL)isStreamingDisplayInfoEnable;
+ (void)setisStreamingDisplayInfoEnable:(BOOL) isEnable;
@end

NS_ASSUME_NONNULL_END
