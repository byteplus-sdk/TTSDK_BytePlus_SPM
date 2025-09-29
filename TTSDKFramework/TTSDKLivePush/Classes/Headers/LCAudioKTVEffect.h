//
//  LCAudioKTVEffect.h
//  LiveCore
//
//  Created by bytedance on 2020/8/7.
//

#import <Foundation/Foundation.h>

@interface LCAudioKTVEffect : NSObject

/// //切换K歌音效
/// @param path 音效文件路径
- (int)switchKtvEffectWithSourcePath:(NSString *)path;

/// 处理接口
/// @param data 数据
/// @param channels 通道数
/// @param samples 采样点
- (void)processWithData:(short *)data numberOfChannel:(int)channels numberOfSamples:(int)samples;

/// 开始处理音效
- (void)startEffect;

/// 停止处理音效
- (void)stopEffect;

@end

