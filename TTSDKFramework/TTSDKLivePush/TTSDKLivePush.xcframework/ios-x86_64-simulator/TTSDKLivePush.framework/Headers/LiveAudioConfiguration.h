//
//  LiveAudioConfiguration.h
//  LiveStreamFramework
//
//  Created by bytedance on 2021/3/3.
//

#import <Foundation/Foundation.h>
#import "LiveStreamDefines.h"

NS_ASSUME_NONNULL_BEGIN

@interface LiveAudioConfiguration : NSObject

@property (nonatomic, copy) NSDictionary *sdkParams;

@property (nonatomic, assign) NSUInteger audioChannelCount;

@property (nonatomic, assign) NSUInteger audioSampleRate;

@property (nonatomic, assign) BOOL enableAEC;

@property (nonatomic, assign) BOOL enableInEarMonitoring;

@property (nonatomic, assign) BOOL enableNoiseSuppression;
@property (nonatomic, assign) BOOL enableOneChannelNS;
@property (nonatomic, assign) float noiseSuppressionParam;

@property (nonatomic, assign) BOOL enableAudioLoudNorm;
@property (nonatomic, assign) float audioLoudNormParam;
@property (nonatomic, assign) BOOL enableOneChannelLN;

@property (nonatomic, assign) BOOL enableAecOnHeadsetMode;//true:插入耳机时也开启AEC，false：切换为使用耳机会自动关闭AEC
@property (nonatomic, assign) BOOL enableSoftAec;//true:可以使用软件AEC，具体情况根据aectype来决定使用哪类AEC
@property (nonatomic, assign) BOOL enableMediaVolOnSWAec;//true:使用软件aec时使用媒体音量，false:默认使用通话音量
@property (nonatomic, assign) int  admAecType;//AEC 类型，0：硬件AEC ；1：dsp aec；2：NN aec
@property (nonatomic, assign) float admAecCoeff;//AEC 输出音量增益系数，不配置时默认为0：表示无增益。可配置>0的值
@property (nonatomic, assign) BOOL enableCheckAudioModeInSetup;//在setupaudiounit时是否检测已有音量模式并销毁旧的audiounit
@property (nonatomic, assign) BOOL enableAudioLowLatency;
@property (nonatomic, assign) float audioIOBufferDuration;

@property (nonatomic, assign) BOOL enableClearAudioBuffer;
@property (nonatomic, assign) int clearBufferSize;

@property (nonatomic, assign) BOOL enableFakeThreadNew; //开启后走伪音频优化逻辑

@property (nonatomic, assign) BOOL enableBlueToothRouteChangeFix; //蓝牙耳机断开 系统状态回调修复
@property (nonatomic, assign) BOOL enableSingleChorusTwoVoicesFix; //单通合唱音频打断问题修复

@property (nonatomic, assign) BOOL enableBAStartAudioCaptureInBackgroundFix; //修复ByteAudio下，后台打开音频采集的问题 开关

@property (nonatomic, assign) BOOL enableByteAudioRecordSilentFix; // TOB 修复 ByteAudio，在设备采集音频为静音帧时，重启音频采集

@property (nonatomic, assign) double checkAudioIOPipelineTimerInterval; // 内部检查I/O AU状态的Timer周期
@property (nonatomic, assign) BOOL checkAudioIOPipelineInBackground; // 是否支持在后台检查I/O 的AU状态

@property (nonatomic, assign) BOOL switchToFakeAudioProcessAutomaticallyDuringCheckTimer; // Timer检测到输入被中断，是否自动切换到伪音频采集
@property (nonatomic, assign) BOOL enableAudioCaptureInterruptedAfterBackgroundInterruption; // 结合 switchToFakeAudioProcessAutomaticallyDuringCheckTimer，后台音频异常中断的时候自动打断音频，切换伪音频采集

@property (nonatomic, assign) BOOL enableNewCheckAudioIOPipelineType; // 使用新的CheckAudioIOPipeline方法

@property (nonatomic, assign) BOOL enableSpeedUpCheckAudioIOPipelineAsSessionInterrupted; // 在sessionInterrupt打断的时候，减少checkAudioIOPipeline周期

@property (nonatomic, assign) BOOL enableDiagnosis;//音频诊断开关
@property (nonatomic, copy) NSString *audioDiagnosisParams;//音频诊断参数
@property (nonatomic, copy) NSString *audioDiagnosisthresholds;//音频诊断指标阈值
@property (nonatomic, copy) NSString *audioDiagnosisSwitch;//音频诊断上报开关参数

@property (nonatomic, assign) double speedUpCheckAudioIOPipelineInterval; // 减少后的checkAudioIOPipeline周期

@property (nonatomic, assign) BOOL enableCheckAudioIOPipelineEarlyStop; // @sa CheckAudioIOPipeline
@property (nonatomic, assign) BOOL setRouteToSpeakerStatusAfterCategoryChange; // category chagne的时候会设置AudioDevice属性

@property(nonatomic, assign) BOOL enableSkipMemsetMonitoringDataIfBgmPaused;

@property (nonatomic, assign) LSAdmType admType;
@property (nonatomic, copy) NSDictionary *admServerConfig;
@property (nonatomic, assign) BOOL enableEarMonitorRoute; // 耳返链路优化开关

@property (nonatomic, assign) BOOL enableVocalLoundNormOnWired;//使用有线耳机时人声是否开启降噪
@property (nonatomic, assign) BOOL enableVocalDeNoiseOnWired;//使用有线耳机时人声是否开启音量均衡
#ifndef LIVE_STREAM_DECLARE_TC_CODE_BLOCK
#else //LIVE_STREAM_DECLARE_TC_CODE_BLOCK
@property (nonatomic, copy) NSDictionary *dolphinePassDirecParam;//用户是嘉宾时，从中台侧Dolphine平台上透传的参数，根据需要进行二次解析获取LiveCore中需要的参数
#endif //LIVE_STREAM_DECLARE_TC_CODE_BLOCK

//直播高级调试中的开关
@property (nonatomic, assign) int debug_admType;//0:未配置，无需解析；1：adm采集，2：ByteAudio采集
@property (nonatomic, assign) NSString *debug_baServerCfgJsonStr;//ByteAudio用的配置json字符串
@property (nonatomic, assign) int debug_aecType;//0：未配置，无需解析；1：硬件aec，2：dspaec，3：nnaec
@property (nonatomic, assign) BOOL disableCommonRenderSink;//是否禁用通用辅助流
@property (nonatomic, assign) BOOL disableSinkLockWhenStopAndPull;//ios侧使用辅助流是stop和pulldata直接是否加锁保护

/// 设置音频 sink 新实现
/// `YES`: 默认值，启用新的主动获取的方式
/// `NO`: 切换回之前的依赖于前置 set 的链路
@property (nonatomic, assign) BOOL enableAudioCoderSinkPathV2;

typedef NS_ENUM(int, TimestampSynMode) {
    kBaseAudioDataLen = 0,// 基于数据长度累加计算
    kBaseTimeDiff,// 基于时间diff累加计算
};

/// 设置时间戳同步机制，默认kBaseAudioDataLen：基于数据长度累加计算
@property (nonatomic, assign) TimestampSynMode timestampSynMode;

/**
 是否开启ByteAudio时间戳优化
*/
@property (nonatomic, assign) BOOL beaTimespaceOpt;

@property (nonatomic, assign) BOOL enableAudioTimestampAscend;

@property (nonatomic, assign) BOOL stopBaePushStreamWhenServerMix;
@end

NS_ASSUME_NONNULL_END
