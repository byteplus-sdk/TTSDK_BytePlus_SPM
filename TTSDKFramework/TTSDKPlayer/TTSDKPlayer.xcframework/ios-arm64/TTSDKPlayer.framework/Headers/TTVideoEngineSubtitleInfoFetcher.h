//
//  TTVideoEngineSubtitleInfoFetcher.h
//  Pods
//

#import <Foundation/Foundation.h>
#import "TTVideoEngineNetClient.h"
#import "TTVideoEngineUtil.h"
#import "TTVideoEnginePlayerDefine.h"
#import "TTVideoEngine+SubTitle.h"

NS_ASSUME_NONNULL_BEGIN

extern NSString *const kTTVideoEngineTobOriginSubModelLangIdKey;
extern NSString *const kTTVideoEngineTobOriginSubModelURLKey;
extern NSString *const kTTVideoEngineTobOriginSubModelFormatKey;
extern NSString *const kTTVideoEngineTobOriginSubModelSourceKey;
extern NSString *const kTTVideoEngineTobOriginSubModelSubIndexKey;
extern NSString *const kTTVideoEngineTobOriginSubModelVersionKey;
extern NSString *const kTTVideoEngineTobOriginSubModelLanguageKey;

@protocol TTVideoEngineSubtitleInfoFetcherDelegate <NSObject>

@required
- (void)subtitleInfoFetcherDidFinish:(nullable TTVideoEngineSubDecInfoModel *)subtitleInfoModel
                               error:(nullable NSError *)error;

@optional
- (void)subtitleInfoFetcherDidFinishWithJsonObject:(nullable NSString *)jsonObject
                                             error:(nullable NSError *)error;

- (void)subtitleInfoFetcherShouldRetry:(NSError *)error;

- (void)subtitleInfoFetcherDidCancel;

@end

@interface TTVideoEngineSubDecInfoModel (Internel)

- (BOOL)hasExpired;

@end

@interface TTVideoEngineSubtitleInfoFetcher : NSObject

@property (nonatomic, nullable, weak) id<TTVideoEngineSubtitleInfoFetcherDelegate> delegate;
@property (nonatomic, assign) NSInteger retryCount;
@property (nonatomic, assign, readonly) NSTimeInterval retryTimeInterval;
@property (nonatomic, nullable, copy) NSString *apiString;
@property (nonatomic, nullable, strong) NSDictionary *parameters;
@property (nonatomic, nullable, strong) id<TTVideoEngineNetClient> networkSession;
@property (nonatomic, strong, readonly) TTVideoEngineSubDecInfoModel *subtitleInfoModel;
@property (nonatomic, assign) BOOL cacheModelEnable;

- (void)fetchInfoWithAPI:(NSString *)apiString
              parameters:(nullable NSDictionary *)params
                    auth:(nullable NSString *)auth
                     vid:(nullable NSString* )vid;

- (void)cancel;

// transfer origin subtitle data (tob / openAPI v2)
+ (NSArray *)TransferOriginDataToSubtitleOfTob:(NSDictionary *)jsonObject;

@end

NS_ASSUME_NONNULL_END
