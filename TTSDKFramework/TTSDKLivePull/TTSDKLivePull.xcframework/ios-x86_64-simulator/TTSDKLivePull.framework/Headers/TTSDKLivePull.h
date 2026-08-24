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

#import "VeLivePlayerData.h"
#import "VeLivePlayerStream.h"
#import "VeLivePlayerStreamData.h"
#import "VeLivePlayerDef.h"
#import "VeLivePlayerError.h"
#import "VeLivePlayer+PictureInPicture.h"
#import "VeLivePlayer+SuperResolution.h"
#import "VeLivePlayer.h"
#import "VeLivePlayerObserver.h"



FOUNDATION_EXPORT double TTSDKLivePullVersionNumber;
FOUNDATION_EXPORT const unsigned char TTSDKLivePullVersionString[];
