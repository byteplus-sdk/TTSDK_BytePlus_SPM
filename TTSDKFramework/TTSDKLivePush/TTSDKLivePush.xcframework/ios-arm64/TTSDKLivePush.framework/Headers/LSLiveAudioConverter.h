//
//  LSLiveAudioConverter.h
//  AudioMixer
//
//  Created by tianzhuo on 2018/5/9.
//  Copyright © 2018 tianzhuo. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <CoreAudioKit/CoreAudioKit.h>
#import "LSRecorderDefine.h"

extern SInt32 const LiveOSStatusNoMoreData;
extern SInt32 const LiveOSStatusConvertError;
extern SInt32 const LiveOSStatusIncorrectBus;

@interface LSLiveAudioConverter : NSObject

@property (nonatomic, assign) NSTimeInterval duration;
@property (nonatomic, assign) NSTimeInterval currentTime;
@property (nonatomic, readonly, assign) AudioStreamBasicDescription destinationFormat;
@property (nonatomic, assign, readonly) LSAudioConverterStatus status;
@property (nonatomic, strong, readonly) NSURL *audioURL;
@property (nonatomic, readonly) LSMusicType musicType;
@property (nonatomic, assign) NSInteger musicLoopCount;
@property (nonatomic, assign) NSInteger curLoopCount;
@property (nonatomic,copy) void(^musicPlayEndBlock)(BOOL success);
@property (nonatomic,copy) void(^musicPlayErrorBlock)(int status, NSString* errorMsg);
@property (nonatomic,copy) void(^loopReStartBlock)(BOOL flag);

/**
 初始化

 @param asbd 必须指定一种stream格式
 @return 返回一个实例
 */
- (instancetype)initWithFormat:(AudioStreamBasicDescription)asbd;

- (void)convertNewFile:(NSURL *)audioURL
              fromTime:(NSTimeInterval)startTime;

- (void)convertNewFile:(NSURL *)audioURL
              fromTime:(NSTimeInterval)startTime
             musicType:(LSMusicType)musicType;

- (void)switchMusicType:(LSMusicType)musicType;

- (OSStatus)renderIOData:(AudioBufferList *)ioData outputPacketSize:(UInt32 *)outputPacketSize;
- (OSStatus)renderIOData:(int16_t *)ioData dataSize:(size_t)dataSize outputPacketSize:(UInt32 *)outputPacketSize;

- (void)adjustTimeOffset:(NSTimeInterval)timeOffset;
- (void)seekToTime:(NSTimeInterval)time;
- (void)resetConverter;

-(uint64_t)readFirstFrameTick;

- (void)destory;

+ (void)DisableSyncLock;

@end
