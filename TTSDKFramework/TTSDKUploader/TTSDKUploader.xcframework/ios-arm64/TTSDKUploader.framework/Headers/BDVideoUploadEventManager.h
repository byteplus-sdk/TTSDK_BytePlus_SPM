//
//  TTVideoUploadEventManager.h
//  TTFileUpload
//
//  Created by guikunzhi on 2017/5/19.
//  Copyright © 2017年 gkz. All rights reserved.
//

#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, BDUploadLogType) {
    BDUploadLogTypeByPopEvent,
    BDUploadLogTypeByBDTracker, //default
};

@class BDVideoUploadEventManager;
@protocol BDVideoUploadEventManagerProtocol <NSObject>

@optional

- (void)eventManagerDidUpdate:(BDVideoUploadEventManager *)eventManager;

@end

@interface BDVideoUploadEventManager : NSObject

@property(nonatomic, assign) BOOL canShowLog;


/// default is BDUploadLogTypeByBDTracker
@property(nonatomic, assign) BDUploadLogType uploadLogType;

@property (nonatomic, weak) id<BDVideoUploadEventManagerProtocol> delegate;

+ (instancetype)sharedManager;

- (void)addEvent:(NSDictionary *)event;

- (NSArray<NSDictionary *> *)popAllEvents;

@end
