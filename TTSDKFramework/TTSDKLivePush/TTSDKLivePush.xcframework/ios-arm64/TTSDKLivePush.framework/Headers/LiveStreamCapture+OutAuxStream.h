//
//  LiveStreamCapture+OutAuxStream.h
//  Pods
//
//  Created by ByteDance on 2021/4/25.
//

#ifndef LiveStreamCapture_OutAuxStream_h
#define LiveStreamCapture_OutAuxStream_h
#import "LiveStreamCapture.h"

typedef NS_ENUM(NSInteger, LSCOutAuxStreamMixType) {
    LSCOutAuxStreamMixType_PlayOnly     = 0,   ///仅播放,播放时默认会作为AEC参考信号
    LSCOutAuxStreamMixType_PushOnly     = 1,   ///仅混入推流链路，不播放
    LSCOutAuxStreamMixType_AECRefOnly   = 2,   ///仅混入播放链路当做AEC参考信号不播放
    LSCOutAuxStreamMixType_PlayAndPush  = 3,   ///混入播放链路播放 + 混入推流链路
};


@interface LSLiveOutAuxStreamAudioFileConfig : NSObject

@property (nonatomic, strong) NSURL *audioURL;

@property (nonatomic, strong) NSString *audioId;

@property (nonatomic, copy) void(^audioPlayErrorBlock)(int streamId, int status, NSString* errorMsg);

@property (nonatomic, copy) void(^audioPlayEndBlock)(int streamId, BOOL success);

@property (nonatomic, copy) void(^audioPlayWillStartBlock)(int streamId);

@property (nonatomic, copy) void(^audioPlayDidStartBlock)(int streamId);

@end

@interface LiveStreamCapture (OutAuxStream)

/**
 创建一路音频辅助流
 */
- (int)createOutAuxAudioStream:(LSCOutAuxStreamMixType)mixtype;

/// Create an aux audio stream (audio file playback), will be played immediately after being converted.
/// @param mixtype Defines the usage of this aux stream, @b LSCOutAuxStreamMixType_PlayOnly by default
/// @param config The audioURL from @b LSLiveOutAuxStreamAudioFileConfig should be given in the first place.
- (int)createOutAuxAudioStream:(LSCOutAuxStreamMixType)mixtype withAudioFileConfig:(LSLiveOutAuxStreamAudioFileConfig *)config;

/**
 释放某条辅助流，当不再使用时需要销毁，避免内存占用
 */
- (int)releaseOutAuxAudioStream:(int) streamId;
/**
 释放所有辅助流
 */
- (int)releaseAllOutAuxAudioStream;
/**
 设置某路辅助流的音量大小
 */
-(void)setOutAuxStreamVolume:(int)streamId volume:(float)volume;

/*push数据时允许丢弃延迟过大的数据*/
-(void)enableDropDelayedFrames:(int)streamId dropFlag:(bool)dropFlag dropBytesCntThresh:(int)dropBytesCntThresh;

/*设置是否被中断标记
 如果中断会停止混该路流，音频数据保留，取消中断后会继续混流
 */
-(void)interuptOutAuxStream:(int)streamId interupt:(bool)isInterrupt;

/**
 为某条音频辅助流准备资源
 */
- (void) prepareOutAuxAudioStream:(int) streamId sampleRate:(int) sampleRate channels:(int) channesNumber;

/**
 推送音频流，返回推送进去的数据长度
 */
- (int)pushOutAuxAudioData:(int)streamId data:(short *)data size:(NSInteger)samples;

/**
 推送音频流，返回推送进去的数据长度
 */
- (int)pushOutAuxFLTAudioData:(int)streamId data:(float **)audioData size:(NSInteger) samplesPerChannel;

/**
 推送音频流，返回推送进去的数据长度
 */
- (void)pushAuxAudioDataForByteAudio:(int)streamId data:(short *)data size:(NSInteger)samples;

/**
 打开/关闭 单通合唱
 */
- (void)enableAuxstreamSingleDirChorusPipeline:(BOOL)enable;

@end

#endif /* LiveStreamCapture_OutAuxStream_h */
