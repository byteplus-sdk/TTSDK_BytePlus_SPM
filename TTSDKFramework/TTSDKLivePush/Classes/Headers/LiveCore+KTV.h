//
//  LiveCore+KTV.h
//  Pods
//
//  Created by 赵凯 on 2019/9/12.
//

#import "LiveCore.h"
#import "LCAudioScore.h"
#import "LCAudioKTVEffect.h"

//对齐 HTSLiveKTVProtocol

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, LCKTVType) {
    LCKTVTypeNormal = 0,        // 普通 K 歌，本地、观众、嘉宾都会听到 BGM
    LCKTVTypeOnlyLocalPlay      // 仅本地播放的 K 歌，观众、嘉宾都听不到 BGM
};

typedef NS_ENUM(NSUInteger, LCKTVMusicType) {
    LCKTVMusicTypeAccompany = 0,
    LCKTVMusicTypeOriginalSing,
};

typedef NS_ENUM(NSInteger, LCKTVErrorCode) {
    LCKTVErrorCodeUnsupportedRemoteIOType       = -1,
    LCKTVErrorCodeUnsupportedDevice             = -2,
    LCKTVErrorCodeSessionNotRunning             = -3,
    LCKTVErrorCodeAudioStreamDescriptionInvalid = -4,
    LCKTVErrorCodeOpenURLFailed                 = -5,
    LCKTVErrorCodeAudioConverterFailed          = -6,
    LCKTVErrorCodeAudioFileReadPacketFailed     = -7, 
    LCKTVErrorCodeMusicUrlIsNULL                = -8,
    LCKTVErrorCodeStartTimeError                = -9,
};

typedef void(^LCKTVLyricInfoDidReceiveCallback)(NSString *key, NSDictionary *lyricInfo);

typedef void(^PlayAudioFrameCallback)(int16_t *ioData, UInt32 dataSize, int channels, UInt32 inNumberFrames);

@interface LCKTVConfig : NSObject

@property (nonatomic, strong) NSURL *musicURL;

@property (nonatomic, assign) BOOL loop;

@property (nonatomic, assign) NSTimeInterval musicStartTime;

// K 歌类型，默认 LCKTVTypeNormal
@property (nonatomic, assign) LCKTVType ktvType;

@property (nonatomic, assign) LCKTVMusicType musicType;

+ (instancetype)defaultConfigWithMusicURL:(NSURL *)musicURL;

@property (nonatomic, assign) BOOL enableBGMusicFadeInOut;//伴奏播放是否开启淡入淡出
@property (nonatomic, assign) int bgMusicFadeInDuration;//淡入时长，ms
@property (nonatomic, assign) int bgMusicFadeInCurve;//淡入曲线, 0 : log,  1: linner,  3: exp
@property (nonatomic, assign) int bgMusicFadeOutDuration;//淡出时长，ms
@property (nonatomic, assign) int bgMusicFadeOutCurve;//淡出曲线, 0 : log,  1: linner,  3: exp
@end

@interface LiveCore (KTV)

@property (nonatomic, copy) LCKTVLyricInfoDidReceiveCallback lyricInfoDidReceiveCallback;

@property (nonatomic, assign, getter=isReverberationEnabled) BOOL reverberationEnabled;

@property (nonatomic, copy) PlayAudioFrameCallback playAudioFrameCallback;

/**
    需要监测当前环境环境是否支持K歌。建议调用 playBgMusicWithURL前检测d是否支持K歌
 */
+(BOOL)ktvAllowed;
/**
 *  播放背景音乐
 *
 *  @param url              音乐文件的本地地址
 *  @param loop            是否循环播放
 *  @param volume          初始化音量
 *  @param createBlock     创建player是否成功的回调方法， success 是否成功，error 错误
 *  @param completionBlock 背景音乐播放完成回调方法,播放音乐loop为NO时有效
 */
- (void)playBgMusicWithURL:(NSURL *)url loop:(BOOL)loop volume:(float)volume createPlayerCompletion:(void(^)(BOOL success, NSError *error))createBlock completionBlock:(void(^)(void))completionBlock;

/**
 *  播放背景音乐
 *
 *  @param config          音乐文件地址等配置信息
 *  @param createBlock     创建player是否成功的回调方法， success 是否成功，error 错误
 *  @param completionBlock 背景音乐播放完成回调方法,播放音乐loop为NO时有效
 */
- (void)playBgMusicWithConfig:(LCKTVConfig *)config
       createPlayerCompletion:(void(^)(BOOL success, NSError *error))createBlock
              completionBlock:(void(^)(void))completionBlock;

/**
 *  当前的音乐播放时间，单位 秒
 *
 *  @return 当前播放的时间点
 */
- (NSTimeInterval)currentPlayTime;

/**
 *  音乐长度，单位 秒
 *
 *  @return 当前播放的音乐文件的时间长度
 */
- (NSTimeInterval)musicDuration;

/**
 *  @param time 音乐播放时间点, 单位:秒
 */
- (void)seekToTime:(NSTimeInterval)time;

/// 发送歌词信息至观众或连麦对端
- (void)sendLyricInfo:(NSDictionary *)lyricInfo withKey:(NSString *)key;

- (void)sendLyricStringInfo:(NSString *)lyricInfo withKey:(NSString *)key;

///停止背景音乐
- (void)stopBgMusic;
///暂停背景音乐
- (void)pauseBgMusic;
///恢复背景音乐
- (void)resumeBgMusic;
///是否在播放
- (BOOL)musicIsPlaying;

//musicVolume 0.0-1.0
- (float)getMusicVolume;
- (void)setMusicVolume:(float)musicVolume;
//musicPlayerVolume 0.0-1.0
- (float)getMusicPlayerVolume;
- (void)setMusicPlayerVolume:(CGFloat)musicVolume;
//audioVolume 0.0 - 1.0
- (float)getAudioVolume;
- (void)setAudioVolume:(float)audioVolume;

/**
 配置混响参数 ktv（默认）、rock、popular、relaxed,用于调试
 */
- (void)applyReverb2Format:(NSString *)type;

/// 外层创建打分engin后设置给LiveCore
/// @param engine LCAudioScore 对象
- (void)setAudioScoreEngine:(LCAudioScore *)engine;

- (void)setKtvEffectEngine:(LCAudioKTVEffect *)engine;

- (void)setKtvEarMonitorEffectEngine:(LCAudioKTVEffect *)engine;

- (void)muteLocalAudioStream:(BOOL)mute exceptBgm:(BOOL)exceptBgm;

/* KTV BGM PitchShifer Function Begin */
- (void)setEnableAudioPitchShifter:(BOOL)enable;
- (BOOL)isEnableAudioPitchShifter;
/**
 @brief set bgm k
 @param pitch bgm k value [-7, 7]
 */
- (void)setPitch:(double)pitch;
/* KTV BGM PitchShifer Function End */

- (void)setEnableLoudNorm:(BOOL)enable;
- (BOOL)isEnableLoudNorm;
- (void)setLoudNormParams:(NSDictionary *)loudNormParam;

- (void)forceMediaMode:(BOOL)enable;

@end


@interface LiveCore (AudioFile)
- (void) initAudioFilePlayStatus;

- (void) playAudioFile:(NSURL *) audioFileUrl
         audioFileWillPlay:(void(^)(void))audioFileWillPlayBlock
         audioFileStoped:(void(^)(BOOL playPlayIsCompleted)) audioFileStopedBlock
         audioFilePlayError:(void(^)(NSError *error)) audioFilePlayErrorBlock;

- (void) stopPlayAudioFile;

- (void) releasePlayAudioFile;

/**
    获取 文件播放时长 单位 秒
 */
- (NSTimeInterval)getFileDuration;

- (void) renderAudioFile;

- (void) playAudioFileInner:(NSURL *) audioFileUrl
         audioFileWillPlay:(void(^)(void))audioFileWillPlayBlock
         audioFileStoped:(void(^)(BOOL playPlayIsCompleted)) audioFileStopedBlock
         audioFilePlayError:(void(^)(NSError *error)) audioFilePlayErrorBlock;

- (void) stopPlayAudioFileInner;

@end

NS_ASSUME_NONNULL_END
