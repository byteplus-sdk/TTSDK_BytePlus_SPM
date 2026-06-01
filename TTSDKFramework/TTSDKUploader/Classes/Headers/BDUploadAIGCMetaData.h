//
//  BDUploadAIGCMetaData.h
//  BDFileUploader
//
//  Created by ByteDance on 4/15/26.
//  Copyright © 2026 申明明1. All rights reserved.
//


#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface BDUploadAIGCMetaData : NSObject

@property (nonatomic, copy, nullable) NSString *label;

@property (nonatomic, copy, nullable) NSString *produceID;

@property (nonatomic, copy, nullable) NSString *contentProducer;

@property (nonatomic, copy, nullable) NSString *propagateID;

@property (nonatomic, copy, nullable) NSString *contentPropagator;

@property (nonatomic, copy, nullable) NSString *reservedCode1;

@property (nonatomic, copy, nullable) NSString *reservedCode2;

@end

NS_ASSUME_NONNULL_END

