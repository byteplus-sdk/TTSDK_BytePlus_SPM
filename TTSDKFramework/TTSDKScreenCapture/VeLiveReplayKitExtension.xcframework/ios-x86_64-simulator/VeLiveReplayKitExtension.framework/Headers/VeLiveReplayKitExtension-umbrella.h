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

#import "VeLiveReplayKitExtension.h"
#import "VeLiveReplayKitServerProcessor.h"
#import "VeLivePusherScreenCaptureConfiguration.h"

FOUNDATION_EXPORT double VeLiveReplayKitExtensionVersionNumber;
FOUNDATION_EXPORT const unsigned char VeLiveReplayKitExtensionVersionString[];

