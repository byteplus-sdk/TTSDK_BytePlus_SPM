//
//  LSMacros.h
//  Pods
//
//  Created by LinRuiqiang on 2021/3/28.
//

#ifndef LSMacros_h
#define LSMacros_h

#define kDefaultResolution CGSizeMake(368, 640)
#define kDefaultDarkFrameResolution CGSizeMake(64, 64)
#define kDefaultDarkFrameRate 15
#define kDefaultDarkFrameBitrate 20
#define kDefaultAudioBufferSize 1764 //44100 10ms
#define kDefaultAudioChannel 2
#define LC_API_EVENT_KEY @"LiveCoreAPI"
#define LC_DEVICE_STATUS_EVENT_KEY @"LiveCoreDeviceStatus"
#define LC_APP_STATUS_EVENT_KEY @"LiveCoreApplicationStatus"
#define LC_APP_PERFORMANCE_DEGRADE_NOTIFICATION @"IESLiveDidReceivePerformanceDegradeNotification"
#define LC_EXT_SHUTDOWN_EVENT_KEY @"live_ext_shutdown"

#define Cloud_Render_Enable 1
#ifndef liveStream_keywordify
#if DEBUG
    #define liveStream_keywordify autoreleasepool {}
#else
    #define liveStream_keywordify try {} @catch (...) {}
#endif
#endif

#ifndef ls_weakify
    #if __has_feature(objc_arc)
        #define ls_weakify(object) liveStream_keywordify __weak __typeof__(object) weak##_##object = object;
    #else
        #define ls_weakify(object) liveStream_keywordify __block __typeof__(object) block##_##object = object;
    #endif
#endif

#ifndef ls_strongify
    #if __has_feature(objc_arc)
        #define ls_strongify(object) liveStream_keywordify __typeof__(object) object = weak##_##object;
    #else
        #define ls_strongify(object) liveStream_keywordify __typeof__(object) object = block##_##object;
    #endif
#endif

#define float_equal(a, b) fabs((a) - (b)) < DBL_EPSILON
#define DOUBLE_GT(a,b) (a) > ((b) + DBL_EPSILON)

#define BYTEAUDIO_LOG_EVENT_KEY @"baeEvent"

#define LS_ASYNC_MAIN_QUEUE_BEGIN dispatch_block_t block = ^{
#define LS_ASYNC_MAIN_QUEUE_END }; \
if ([[NSThread currentThread] isMainThread]) { \
block(); \
} else { \
dispatch_async(dispatch_get_main_queue(), block); \
}

#define LIVESTREAM_API_EVENT_KEY @"LiveStreamAPI"

#endif /* LSMacros_h */
