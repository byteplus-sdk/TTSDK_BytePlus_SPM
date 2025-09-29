//
//  TTVideoEngineStrategyAutoSelectConfig.h
//  TTSDK
//
//  Created by THK on 3/26/25.
//

#import <Foundation/Foundation.h>

/**
 * @locale zh
 * @hidden
 * @type keytype
 * @brief 启播选档 相关配置对象，可对 TTVideoEngine 实例进行配置
 */
@interface TTVideoEngineStrategyAutoSelectConfig : NSObject

/**
 * @locale zh
 * @brief 使用SDK默认配置初始化启播选档
 */
+ (void)globalInitWithSDKDefaultConfig;

/**
 * @locale zh
 * @brief 默认算法配置
 * @return 返回默认算法配置参数
 */
+ (NSDictionary * _Nonnull)getSDKDefaultAlgoConfigCommonJson;

/**
 * @locale zh
 * @brief 默认启播选档算法配置
 * @return 返回默认算法配置参数
 */
+ (NSDictionary * _Nonnull)getSDKDefaultAlgoConfigSelectBitrateJson;

/**
 * @locale zh
 * @brief 默认启播选档多维曲线算法配置
 * @return 返回默认算法配置参数
 */
+ (NSDictionary * _Nonnull)getSDKDefaultAlgoConfigSelectDynamicCurveJson;

/**
 * @locale zh
 * @type api
 * @brief 设置业务自定义算法配置参数
 */
+ (void)setCustomAlgoConfigCommon:(NSDictionary * _Nonnull)config;

/**
 * @locale zh
 * @type api
 * @brief 设置业务自定义启播选档算法配置参数
 */
+ (void)setCustomAlgoConfigSelectBitrate:(NSDictionary * _Nonnull)config;

/**
 * @locale zh
 * @type api
 * @brief 设置业务自定义多维曲线算法配置参数
 */
+ (void)setCustomAlgoConfigSelectDynamicCurve:(NSDictionary * _Nonnull)config;

@end
