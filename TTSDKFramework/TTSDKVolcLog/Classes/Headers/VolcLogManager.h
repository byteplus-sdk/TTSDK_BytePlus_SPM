
#import <Foundation/Foundation.h>
#import "VolcBaseLogObjcConfig.h"

@interface VolcBaseLogManager : NSObject
- (nullable instancetype)init NS_UNAVAILABLE;
+ (nullable instancetype)new NS_UNAVAILABLE;
- (nullable instancetype)initWithConfig:(nonnull VolcBaseLogObjcConfig *)config bizID:(NSInteger)bizID;
- (void)setDeviceID:(nonnull NSString *)deviceID;
- (void)setLogLevel:(VolcBaseLogObjcLevel)level;
- (void)writeLogLevel:(VolcBaseLogObjcLevel)level tag:(nonnull NSString *)tag fileName:(nonnull const char *)fileName line:(int)line log:(nullable NSString *)log;
- (void)writeLogLevel:(VolcBaseLogObjcLevel)level tag:(nonnull NSString *)tag fileName:(nonnull const char *)fileName function:(nonnull const char *)function line:(int)line logBlock:(nullable NSString * _Nullable(^)())logBlock;
- (void)writeLogLevel:(VolcBaseLogObjcLevel)level log:(nullable NSString *)log;
- (void)logQuerySalvage;
- (void)enableThreadLoop:(BOOL)enable interval:(NSInteger)interval;
- (void)setLogPath:(nonnull NSString*)path;
- (void)setLogExpireTime:(NSUInteger)expireTime;
- (void)setMaxLogSize:(NSUInteger)maxLogSize;
- (void)setSingleFileSize:(NSUInteger)singleLogSize;
- (void)setEnableStdout:(BOOL)enableStdout;
- (void)setQueryInterval:(NSUInteger)interval;
- (void)setEnableLogFile:(BOOL)enable;
- (BOOL)isGreaterThanLogLevel:(VolcBaseLogObjcLevel)level;
+ (void)setEnableSDKLogOutput:(BOOL)enable;
- (void)setHttpTimeout:(NSInteger)timeout_ms;
- (void)setHttpUploadTimeout:(NSInteger)timeout_ms;
@end
