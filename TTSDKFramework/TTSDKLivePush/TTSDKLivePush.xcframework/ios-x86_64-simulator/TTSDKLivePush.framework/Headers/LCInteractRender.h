//
//  LCInterRender.h
//  LiveCore
//
//  Created by KeeeeC on 2020/4/27.
//

#import <AVFoundation/AVFoundation.h>

@class LSGLPreviewView;

NS_ASSUME_NONNULL_BEGIN

@interface LCInteractRender : NSObject

/*
 * kCVPixelFormatType_420YpCbCr8Planar
 * kCVPixelFormatType_420YpCbCr8PlanarFullRange
 * kCVPixelFormatType_420YpCbCr8BiPlanarFullRange
 * kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange
 * kCVPixelFormatType_32BGRA
 */
- (instancetype)initWithPixelFmt:(OSType)fmt purgeFBOnGLError:(BOOL)purgeFBOnGLError;

/**
 设置背景颜色
 */
- (void) setBackgroundColor : (UIColor *)color;

/**
 开启预览
 */
- (void)resetPreviewOn:(UIView *)view;

/**
 渲染视图
 */
- (UIView *)renderView;

/**
 设置渲染的父控件，仅用于 Abstract render.
 */
- (void)setRenderSuperView:(UIView *)view;

- (void) removeFromSuperView;

/**
 渲染图像
 */
- (void)processVideoBuffer:(CVPixelBufferRef)buffer
                 timeStamp:(CMTime)pts;

- (LSGLPreviewView*) getRenderView;

/**
 送入渲染链路的最近一帧视频数据
 */
- (CVPixelBufferRef)lastInputPixelBuffer;

- (void)interruptPipeline:(BOOL)bInterruptPipeline;

@end

NS_ASSUME_NONNULL_END
