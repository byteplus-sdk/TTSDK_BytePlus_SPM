//
//  LSLiveAudioUnitProcess.h
//  AudioMixer
//
//  Created by tianzhuo on 2018/5/16.
//  Copyright © 2018 tianzhuo. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>
#import "LSLiveAudioEffect.h"
#import "LSLiveAudioConverter.h"

@interface LSLiveAudioUnitConfig : NSObject

@property (nonatomic) NSURL *musicURL;
@property (nonatomic) AudioStreamBasicDescription asbd;
@property (nonatomic) NSTimeInterval musicStartTime;
@property (nonatomic) LSMusicType musicType;
@property NSInteger numberOfLoops;
@property (nonatomic, assign) BOOL newPlayerMode;
@property (nonatomic,copy) void(^musicPlayErrorBlock)(int status, NSString* errorMsg);
@property (nonatomic, assign) BOOL enableFadeInOut;
@property (nonatomic, assign) int fadeInDuration;
@property (nonatomic, assign) int fadeInCurve;
@property (nonatomic, assign) int fadeOutDuration;
@property (nonatomic, assign) int fadeOutCurve;
@end

@interface LSLiveAudioUnitProcess : NSObject

/**
    是否允许蓝牙播放，如果NO，切换到蓝牙时会停止播放，默认YES
 */
@property (nonatomic,assign)BOOL blueToothPlayAllowed;
// 专门处理音效的类
@property (nonatomic) LSLiveAudioEffect *audioEffect;
@property (nonatomic,copy) void(^musicPlayEndBlock)(BOOL success);
@property (nonatomic,assign) BOOL closeProcess;
@property (nonatomic, copy) void (^loopEndBlock)(void);
@property (nonatomic, strong) LSLiveAudioUnitConfig *config;
@property (nonatomic, assign) BOOL bEnableLoudNorm;

- (instancetype)initWithConfig:(LSLiveAudioUnitConfig *)config;

- (void)startProcess;
- (void)pauseProcess;
- (void)stopProcess;
- (void)restart;
- (void)getBgmAudioData:(int16_t *)ioData dataSize:(UInt32)dataSize channels:(int)channels inNumberFrames:(UInt32)inNumberFrames;
- (void)processAudioBufferList:(AudioBufferList *)ioData inNumberFrames:(UInt32)inNumberFrames;
- (void)processAudioData:(int16_t *)mData dataSize:(UInt32)dataSize  inNumberFrames:(UInt32)inNumberFrames;
- (BOOL)isPlaying;

- (NSInteger)getCurLoop;

- (NSInteger)numberOfLoop;

/**
 设置mix之前人声的音量

 @param recordVolume 音量，一般是0~1.0，但如果需要有一定的增幅可以*scale;
 */
- (void)setRecordVolume:(CGFloat)recordVolume;

- (CGFloat)getRecordVolume;
/**
 设置mix之前伴奏的音量，伴奏播放和合成的时候都会生效

 @param musicVolume 音量，一般是0~1.0，但如果需要有一定的增幅可以*scale;
 */
- (void)setMusicVolume:(CGFloat)musicVolume;

- (CGFloat)getMusicVolume;

/**
 设置伴奏播放的音量不会影响合成
 */
- (void)setMusicPlayerVolume:(CGFloat)musicVolume;

- (CGFloat)getMusicPlayerVolume;

/**
    获取 音乐播放时长 单位 秒
 */
- (NSTimeInterval)getMusicDuration;
/**
    获取当前播放进度时长 单位 秒
 */
- (NSTimeInterval)getCurrentPlayTime;

- (uint64_t)readFirstFrameTick;

- (void)seekToTime:(NSTimeInterval)time;

- (void)replacePlayerItem:(NSString *)path;

/* KTV BGM PitchShifer Function Begin */
- (void)setEnableAudioPitchShifter:(BOOL)enable;

- (BOOL)isEnableAudioPitchShifter;

/**
 @brief set bgm k
 @param pitch bgm k value [-7, 7]
 */
- (void)setPitch:(double)pitch;
/* KTV BGM PitchShifer Function End */

@end
