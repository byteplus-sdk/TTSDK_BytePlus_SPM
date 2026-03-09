#ifdef __OBJC__
#import <UIKit/UIKit.h>
#else
#ifndef FOUNDATION_EXPORT
#if defined(__cplusplus)
#define FOUNDATION_EXPORT extern "C"
#else
#define FOUNDATION_EXPORT extern
#endif
#endif
#endif

#import "VeLiveDeviceManager.h"
#import "VeLiveFileRecorderManager.h"
#import "VeLiveMediaPlayer.h"
#import "VeLiveMixerManager.h"
#import "VeLivePropertyDef.h"
#import "VeLivePusher.h"
#import "VeLivePusherConfiguration.h"
#import "VeLivePusherDef.h"
#import "VeLivePusherObserver.h"
#import "VeLiveVideoEffectManager.h"
#import "VeLivePusher+ScreenCapture.h"
#import "CommonMacros.h"



FOUNDATION_EXPORT double TTSDKLivePushVersionNumber;
FOUNDATION_EXPORT const unsigned char TTSDKLivePushVersionString[];
