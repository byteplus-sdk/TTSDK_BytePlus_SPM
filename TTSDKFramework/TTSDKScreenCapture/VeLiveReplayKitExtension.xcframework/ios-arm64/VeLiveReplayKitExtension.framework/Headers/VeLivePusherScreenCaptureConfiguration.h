//
//  VeLivePusherScreenCaptureConfiguration.h
//  Pods
//
//  Created by Liuke on 2023/9/28.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef enum : NSUInteger {
    VeLivePusherScreenCaptureVideoCodecH264 = 0,
    VeLivePusherScreenCaptureVideoCodecH265 = 1,
} VeLivePusherScreenCaptureVideoCodecType;

@interface VeLivePusherScreenCaptureConfiguration : NSObject
@property (nonatomic, assign) NSInteger width;// 0 or negative number is use screen size
@property (nonatomic, assign) NSInteger height;// 0 or negative number is use screen size
@property (nonatomic, assign) NSInteger gop;
@property (nonatomic, assign) NSInteger bitrate;//kbps
@property (nonatomic, assign) NSInteger fps;
@property (nonatomic, assign) BOOL enableBFrame;
@property (nonatomic, assign) VeLivePusherScreenCaptureVideoCodecType videoCodec;
@property (nonatomic, assign) int videoProfileLevel;
@property (nonatomic, assign) UIInterfaceOrientation orientation;
@end

NS_ASSUME_NONNULL_END
