/*
 * Copyright (c) 2022 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher
*/

#import <Foundation/Foundation.h>
#if __has_include(<TTSDKLivePush/TTSDKLivePush.h>)
#import <TTSDKLivePush/VeLivePusher.h>
#elif __has_include("VeLivePusher.h")
#import "VeLivePusher.h"
#endif

NS_ASSUME_NONNULL_BEGIN
/**
 * @locale zh
 * @type api
 * @brief 推流引擎类。
 */
/**
 * @locale en
 * @type api
 * @brief The live pusher.
 */
@interface VeLivePusher (ScreenCapture)
/**
 * @locale zh
 * @type api
 * @param applicationGroupIdentifier iOS app group 标识符。
 * @brief 开启屏幕采集。
 * @list VeLivePusher
 * @order 20
 */
/**
 * @locale en
 * @type api
 * @param applicationGroupIdentifier iOS app group identifier.
 * @brief Starts screen capturing.
 * @list VeLivePusher
 * @order 20
 */
- (void)startScreenCapture:(NSString *)applicationGroupIdentifier;

/**
 * @locale zh
 * @type api
 * @brief 停止屏幕采集。
 * @notes  <br>
 *      该方法用于结束当前屏幕采集流程，并释放相关资源。调用本方法后，`pauseScreenCapture` 和 `resumeScreenCapture` 将不再生效。
 * @list VeLivePusher
 * @order 21
 */
/**
 * @locale en
 * @type api
 * @brief Stops the screen capturing process.
 * @notes  <br>
 *      This method completely terminates the current screen capture flow and releases associated resources. After calling this method, `pauseScreenCapture` and `resumeScreenCapture` will no longer be effective.
 * @list VeLivePusher
 * @order 21
 */
- (void)stopScreenCapture;

/**
 * @locale zh
 * @type api
 * @brief 暂停屏幕采集。
 * @notes  <br>
 *      调用该方法后，屏幕采集将暂停输出数据，但不会销毁内部资源。您可通过 `resumeScreenCapture` 来恢复采集。如果当前采集已经停止或尚未开始，调用本方法不会产生任何效果。
 * @list VeLivePusher
 * @order 22
 */
/**
 * @locale en
 * @type api
 * @brief Pauses the screen capturing process.
 * @notes  <br>
 *      This method pauses the screen capture without releasing underlying resources.  You can call `resumeScreenCapture` later to resume capturing. If the capture is already stopped or has not been started, calling this method has no effect.
 * @list VeLivePusher
 * @order 22
 */
- (void)pauseScreenCapture;

/**
 * @locale zh
 * @type api
 * @brief 恢复屏幕采集。
 * @notes  <br>
 *      在调用 `pauseScreenCapture` 暂停后，通过本方法可以恢复屏幕采集输出。如果屏幕采集已经停止或尚未开始，调用本方法不会产生任何效果。
 * @list VeLivePusher
 * @order 23
 */
/**
 * @locale en
 * @type api
 * @brief Resumes the screen capturing process.
 * @notes  <br>
 *      After calling `pauseScreenCapture`, use this method to resume screen capture output. If the capture has already been stopped or never started, calling this method has no effect.
 * @list VeLivePusher
 * @order 23
 */
- (void)resumeScreenCapture;
@end

NS_ASSUME_NONNULL_END
