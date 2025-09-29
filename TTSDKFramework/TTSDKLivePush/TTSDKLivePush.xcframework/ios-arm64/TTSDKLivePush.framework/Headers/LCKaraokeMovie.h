#ifndef LCKaraokeMovie_h
#define LCKaraokeMovie_h

#import <Foundation/Foundation.h>
#import <CoreVideo/CoreVideo.h>
#import <CoreMedia/CoreMedia.h>
#import <UIKit/UIKit.h>

@class LiveCore;
@class LCKaraokeMovie;
@protocol LCPlayerProtocol;

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, LCPlayerPlaybackState) {
    LCPlayerPlaybackStateUnknown,
    LCPlayerPlaybackStateStopped,   // 播放停止
    LCPlayerPlaybackStatePlaying,   // 正在播放
    LCPlayerPlaybackStatePaused,    // 播放暂停
    LCPlayerPlaybackStateError,     // 播放出错
};

typedef NS_ENUM(NSInteger, LCPlayerLoadState) {
    LCPlayerLoadStateUnknown,
    LCPlayerLoadStateStalled,   // 缓冲开始
    LCPlayerLoadStatePlayable,  // 缓冲结束
    LCPlayerLoadStateError,     // 缓冲出错
};

@protocol LCKaraokeMovieDelegate <NSObject>

@optional

- (void)didFirstVideoReceived:(LCKaraokeMovie *)karaokeMovie;

/**
 play finished
 @param karaokeMovie karaokeMovie
 @param error error info
 */
- (void)karaokeMovie:(LCKaraokeMovie *)karaokeMovie didPlayFinishedWithError:(nullable NSError *)error;

/**
 playback state change callback
 @param karaokeMovie karaokeMovie
 @param playbackState playbackState
 */
- (void)karaokeMovie:(LCKaraokeMovie *)karaokeMovie playbackStateDidChanged:(LCPlayerPlaybackState)playbackState;

/**
 load state change callback
 @param karaokeMovie karaokeMovie
 @param loadState loadState
 */
- (void)karaokeMovie:(LCKaraokeMovie *)karaokeMovie loadStateDidChanged:(LCPlayerLoadState)loadState;

@end

@protocol LCPlayerDelegate <NSObject>

@optional

/**
 video engine finished
 @param player player
 @param error error info
 */
- (void)videoPlayerDidFinish:(id<LCPlayerProtocol>)player error:(nullable NSError *)error;

/**
 playback state change callback
 @param player player
 @param playbackState playbackState
 */
- (void)player:(id<LCPlayerProtocol>)player playbackStateDidChanged:(LCPlayerPlaybackState)playbackState;

/**
 load state change callback
 @param player player
 @param loadState loadState
 */
- (void)player:(id<LCPlayerProtocol>)player loadStateDidChanged:(LCPlayerLoadState)loadState;

@end

@protocol LCPlayerProtocol <NSObject>

@property (nonatomic, weak) id<LCPlayerDelegate> delegate;

- (void)setAudioWrapper:(void *)audioWrapper;

- (void)setVideoWrapper:(void *)videoWrapper;

- (void)setLocalURL:(NSString *)url;

/** 播放 */
- (void)play;

/** 停止 */
- (void)stop;

- (void)close;

/** 从头开始播放 */
- (void)restart;

/** 暂停 */
- (void)pause;

/** 恢复 */
- (void)resume;

/** 拖动视频进度 */
- (void)seekPlayerTimeTo:(NSTimeInterval)time;

/** 是否正在播放 */
- (BOOL)isPlaying;

- (float)getTotalPlayTime;

- (float)getCurrentPlayTime;

/**
 音量
 @param volume 音量大小
 */
- (void)setVolume:(float)volume;
- (float)getVolume;

- (void)mute:(BOOL)enable;

@end

@interface LCKaraokeMovie : NSObject

- (instancetype)initWithLiveCore:(LiveCore *)liveCore player:(id<LCPlayerProtocol>)player;

@property (nonatomic, weak) id<LCKaraokeMovieDelegate> delegate;

/**
 是否推送两次首帧，默认是NO
 在设置为 YES 时，可以解决只推一帧显示黑屏问题（原因待查）
 */
@property (nonatomic, assign) BOOL forceSendFirstFrameTwice;

#pragma mark -- player interface

- (void)setLocalURL:(NSString *)url;

/**
 预处理，先内部调用play，但是不合音频
 */
- (void)prepare;

/** 播放 */
- (void)play;

/** 停止 */
- (void)stop;

- (void)close;

/** 从头开始播放 */
- (void)restart;

/** 暂停 */
- (void)pause;

/** 恢复 */
- (void)resume;

/** 拖动视频进度 */
- (void)seekPlayerTimeTo:(NSTimeInterval)time;

/** 是否正在播放 */
- (BOOL)isPlaying;

- (float)getTotalPlayTime;

- (float)getCurrentPlayTime;

/**
 音量
 @param volume 音量大小
 */
- (void)setVolume:(float)volume;

/**
 获取播放的音量
 */
- (float)getVolume;

/**
 KaraokeMovie 音频升降调能力
 */
- (void)setEnableKaraokeMovieAudioPitchShifter:(BOOL)enable;
- (BOOL)isEnableKaraokeMovieAudioPitchShifter;
- (void)setKaraokeMoviePitch:(double)pitch;

/**
 仅对播放有用
 */
- (void)mute:(BOOL)enable;

#pragma mark -- video && audio process

/**
 设置合流时视频占用区域
 其中index = 0 代表的是camera区域
 index = 1 代表的是mv区域
 */
- (void)setKaraokeVideoMixerDescription:(NSInteger)index withPosition:(CGRect)rect;

/**
 设置合流时视频占用区域
 其中index = 0 代表的是camera区域
 index = 1 代表的是mv区域
 zOrder: 布局的zorder
 */
- (void)setKaraokeVideoMixerDescription:(NSInteger)index zOrder:(int)zOrder withPosition:(CGRect)rect;

/**
 设置mv显示view
 */
- (void)setMovieRenderView:(UIView *)view;

/**
 设置mv的音频信息
  在开始播放后，内部收到音频信息后，会调用此接口
 */
- (void)prepareKaraokeMovieAudio:(int)sampleRate channels:(int)channesNumber;

/**
 处理mv的视频数据
 在开始播放后，内部回调会收到视频回调数据，然后会调用此接口
 */
- (void)pushKaraokeMovieBuffer:(CVPixelBufferRef)pixelBuffer andCMTime:(CMTime)pts;

/**
 处理mv的音频数据
 在开始播放后，内部回调会收到音频数据，然后调用此接口处理
 */
- (void)pushKaraokeMovieAudioBuffer:(float **)audioData samples:(int)samples;

/**
 设置mv音量和采集音量混音权重
 param karaokeVolume : mv音量
 param captureVolume : 采集音量
 */
- (void)setKaraokeMixVolume:(float)karaokeVolume captureVolume:(float)captureVolume;

/**
 设置mv播放音量
 param karaokeVolume 设置的mv播放音量
 */
- (void)setKaraokePlayVolume:(float)karaokeVolume;

- (void)videoWrapperRelease;

- (void)audioWrapperRelease;

@end

NS_ASSUME_NONNULL_END

#endif /* LCKaraokeMovie_h */
