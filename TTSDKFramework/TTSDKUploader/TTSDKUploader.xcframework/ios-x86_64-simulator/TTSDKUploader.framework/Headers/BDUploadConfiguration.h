//
//  BDUploadConfigruation.h
//  BDFileUploaderDemo
//
//  Created by sjc on 23.8.22.
//  Copyright © 2022 VolcEngine. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface BDUploadConfiguration : NSObject

@property (nonatomic, class, copy) NSString *defaultVideoHostName;
@property (nonatomic, class, copy) NSString *defaultImagexHostName;
@property (nonatomic, class, copy) NSString *defaultRegionName;

@end

NS_ASSUME_NONNULL_END
