/*
 * Copyright (c) 2022 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher Property
*/

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/*
 property key define
 */
#define VeLiveKeySetVideoQualityEx @"VeLiveKeyVideoQualityEx"
#define VeLiveKeySetBitrateAdaptStrategy @"VeLiveKeySetBitrateAdaptStrategy"
#define VeLiveKeySetVideoProfileLevel @"VeLiveKeyVideoProfileLevel"
#define VeLiveKeySetVideoBitrateMode @"VeLiveKeySetVideoBitrateMode"
#define VeLiveKeyUpdateExtraParameters @"VeLiveKeyUpdateExtraParameters"
#define VeLiveKeySetCameraNoDropFrameFirstStart @"VeLiveKeySetCameraNoDropFrameFirstStart"
#define VeLiveKeySetCameraDropFrameCount @"VeLiveKeySetCameraDropFrameCount"
#define VeLiveKeySetCameraEnableFaceAE @"VeLiveKeySetCameraEnableFaceAE"
#define VeLiveKeySetCameraEnableExposureOptimize @"VeLiveKeySetCameraEnableExposureOptimize"
#define VeLiveKeySetCameraEnableDarkLightOptimize @"VeLiveKeySetCameraEnableDarkLightOptimize"
#define VeLiveKeySetCameraEnableFrontCameraMirror @"VeLiveKeySetCameraEnableFrontCameraMirror"
#define VeLiveKeySetCameraFrontPreferredDeviceTypes @"VeLiveKeySetCameraFrontPreferredDeviceTypes"
#define VeLiveKeySetCameraRearPreferredDeviceTypes @"VeLiveKeySetCameraRearPreferredDeviceTypes"
#define VeLiveKeySetCameraExtParams @"VeLiveKeySetCameraExtParams"
// DEPRECATED TTSDK 1.45.2
#define VeLiveKeySetCaptureSizeFollowEncodeSize @"VeLiveKeySetCaptureSizeFollowEncodeSize"
#define VeLiveKeySetCaptureConfigFollowEncodeConfig @"VeLiveKeySetCaptureConfigFollowEncodeConfig"
#define VeLiveKeySetScreenCaptureVideoAudioDiff @"VeLiveKeySetScreenCaptureVideoAudioDiff"
#define VeLiveKeySetScreenCaptureVideoAudioDiffDefault @"VeLiveKeySetScreenCaptureVideoAudioDiffDefault"
#define VeLiveKeySetScreenCaptureDiableAppAudio @"VeLiveKeySetScreenCaptureDiableAppAudio"
#define VeLiveKeySetScreenCaptureDumpAppAudio @"VeLiveKeySetScreenCaptureDumpAppAudio"
#define VeLiveKeySetScreenCaptureVideoFPS @"VeLiveKeySetScreenCaptureVideoFPS"
#define VeLiveKeySetScreenCaptureCropRect @"VeLiveKeySetScreenCaptureCropRect"
#define VeLiveKeySetScreenCaptureFillBackgroundColor @"VeLiveKeySetScreenCaptureFillBackgroundColor"
#define VeLiveKeySetEnableFakeAudioCaptureAfterInterrupted @"VeLiveKeySetEnableFakeAudioCaptureAfterInterrupted"
#define VeLiveKeySetAPPNTP @"VeLiveKeySetAPPNTP"
#define VeLiveKeySetSeiCurrentShiftDiffTime @"VeLiveKeySetSeiCurrentShiftDiffTime"
#define VeLiveKeySetSDKNTP @"VeLiveKeySetSDKNTP" //控制开启SDN ntp
#define VeLiveKeySetSDKNTPServerURL @"VeLiveKeySetSDKNTPServerURL" 
#define VeLiveKeySetEnableAudioVBR @"VeLiveKeySetEnableAudioVBR"
#define VeLiveKeySetEnableScreenCapturePtsOptimization @"VeLiveKeySetEnableScreenCapturePtsOptimization"
#define VeLiveKeySetEnableByteAudioRecordSilentFix @"VeLiveKeySetEnableByteAudioRecordSilentFix"
#define VeLiveKeySetEnableShaderAlphaSupport @"VeLiveKeySetEnableShaderAlphaSupport"
#define VeLiveKeySetEnableEncodeBitrateCheck @"VeLiveKeySetEnableEncodeBitrateCheck"
#define VeLiveKeySetEncodeBitrateCheckInterval @"VeLiveKeySetEncodeBitrateCheckInterval"
#define VeLiveKeySetEnableAdjustNetworkQuality @"VeLiveKeySetEnableAdjustNetworkQuality"
/*
property key define for internal (对tob不可见)
 */
#define VeLiveKeySetDnsOptimizeIDns @"VeLiveKeySetDnsOptimizeIDns"
#define VeLiveKeyGetNodeProbeIpWithTimeoutFromCommands @"VeLiveKeyGetNodeProbeIpWithTimeoutFromCommands"
#define VeLiveKeySetEnableAutoReconnect @"VeLiveKeySetEnableAutoReconnect"
#define VeLiveKeySetUserMetaData @"VeLiveKeySetUserMetaData"
#define VeLiveKeySetExtRunState @"VeLiveKeySetExtRunState"
#define VeLiveKeySetUpdateEncodeBitrateCallback @"VeLiveKeySetUpdateEncodeBitrateCallback"

/*
value key define for internal (对tob不可见)
 */
#define VeLiveValueWillStartInteractState @"VeWillStartInteractState"
#define VeLiveValueDidStartInteractState @"VeDidStartInteractState"
#define VeLiveValueEndInteractState @"VeEndStartInteractState"

/*
 Bitrate adapt strategy define
 */
#define VeLiveVideoBitrateAdaptStrategyClose @"CLOSE"
#define VeLiveVideoBitrateAdaptStrategyNormal @"NORMAL"
#define VeLiveVideoBitrateAdaptStrategySensitive @"SENSITIVE"
#define VeLiveVideoBitrateAdaptStrategyMoreSensitive @"MORE_SENSITIVE"
#define VeLiveVideoBitrateAdaptStrategyBaseBwe @"BASE_BWE"

/*
 Profile level define
 */
#define VeLiveVideoProfileLevelBaseline30 @"BASELINE_30"
#define VeLiveVideoProfileLevelBaseline31 @"BASELINE_31"
#define VeLiveVideoProfileLevelBaseline32 @"BASELINE_32"
#define VeLiveVideoProfileLevelBaseAutoLevel @"BASELINE_AUTO"
#define VeLiveVideoProfileLevelMainProfile30 @"MAIN_30"
#define VeLiveVideoProfileLevelMainProfile31 @"MAIN_31"
#define VeLiveVideoProfileLevelMainProfile32 @"MAIN_32"
#define VeLiveVideoProfileLevelMainAutoLevel @"MAIN_AUTO"
#define VeLiveVideoProfileLevelHighProfile30 @"HIGH_30"
#define VeLiveVideoProfileLevelHighProfile31 @"HIGH_31"
#define VeLiveVideoProfileLevelHighProfile32 @"HIGH_32"
#define VeLiveVideoProfileLevelHighAutoLevel @"HIGH_AUTO"
#define VeLiveVideoProfileLevelyteVC1MainAutoLevel @"BYTEVC1_MAIN_AUTO"
#define VeLiveVideoProfileLevelByteVC1Main10AutoLevel @"BYTEVC1_MAIN_10_AUTO"

/*
 Bitrate mode define
 */
#define VeLiveVideoBitrateModeCq @"CQ"
#define VeLiveVideoBitrateModeVbr @"VBR"
#define VeLiveVideoBitrateModeCbr @"CBR"

NS_ASSUME_NONNULL_END


