//
//  VolcBaseLogConfig.h
//  VolcBaseLogiOS
//
//  Created by liuke on 2023/5/16.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef enum : NSUInteger {
    kVolcLogObjcLevelDebug = 1,
    kVolcLogObjcLevelTrace = 2,
    kVolcLogObjcLeveLInfo = 3,
    kVolcLogObjcLevelWarning = 4,
    kVolcLogObjcLevelError = 5,
    kVolcLogObjcLevelNone = 6,
} VolcBaseLogObjcLevel;

@interface VolcBaseLogObjcConfig : NSObject
/**
 * @brief log_path, 日志写入路径. 如果为空，会使用默认的路径
 *  默认路径为/Library/Volclog目录
 */
@property (nonatomic, copy) NSString *logPath;
/**
 * @brief maxLogSize, 日志文件最大值，单位M
 *  默认值为100M
 */
@property (nonatomic, assign) NSUInteger maxLogSize;
/**
 * @brief singleLogSize, 单个日志文件大小（单位M）
 *  默认值为2M
 */
@property (nonatomic, assign) NSUInteger singleLogSize;
/**
 * @brief logExpireTime, 日志文件的过期时间（过期后下次创建文件时会删除之前的文件)，单位 s
 *  默认值为7天
 */
@property (nonatomic, assign) NSUInteger logExpireTime;
/**
 * @brief enableThreadLoop, 是否开启线程，定时轮询是否有回捞任务。
 *  默认值为NO
 */
@property (nonatomic, assign) BOOL enableThreadLoop;
/**
 * @brief enableStdout, 是否开启日志输出到console
 *  默认值为YES
 */
@property (nonatomic, assign) BOOL enableStdout;
/**
 * @brief 允许写入的日志等级，默认为 kVolcLogObjcLevelTrace
 */
@property (nonatomic, assign) VolcBaseLogObjcLevel logLevel;
/**
 * @brief interval 每次主动查询的间隔， 单位 ms
 * 默认值为2 * 60 * 1000
 */
@property (nonatomic, assign) NSUInteger interval;
/**
 * @brief 查询当前是否有回捞任务的url, 由业务设置进来。
 */
@property (nonatomic, copy) NSString *queryUrl;
/**
 * @brief enableLogFile, 是否开启日志保存到文件
 * 默认值为YES
 */
@property (nonatomic, assign) BOOL enableLogFile;
/**
 * @brief enableLogOptimize, 是否开启日志优化
 * 默认值为YES
 */
@property (nonatomic, assign) BOOL enableLogOptimize;

@end

NS_ASSUME_NONNULL_END
