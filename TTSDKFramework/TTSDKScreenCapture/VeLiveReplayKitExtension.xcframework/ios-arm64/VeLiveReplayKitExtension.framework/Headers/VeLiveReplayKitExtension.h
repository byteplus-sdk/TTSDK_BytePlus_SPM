//
//  VeLiveReplayKitExtension.h
//  Pods
//
//  Created by Liuke on 2023/10/19.
//

#import <Foundation/Foundation.h>
#import <CoreMedia/CoreMedia.h>
#import <ReplayKit/ReplayKit.h>

NS_ASSUME_NONNULL_BEGIN
@class VeLiveReplayKitExtension;


/** {zh}
 * @type keytype
 * @brief 屏幕推流停止的原因。
 * 
 */
/** {en}
 * @type keytype
 * @brief Reasons for stopping screen streaming.
 * 
 */
typedef enum : NSUInteger {
    /** {zh}
     * @brief App 调用 `[VeLivePusher stopScreenCapture]` 方法停止屏幕采集。
     * 
     */
    /** {en}
     * @brief Screen capturing stops after the app calls `[VeLivePusher stopScreenCapture]`.
     * 
     */
    VeLiveReplayKitExtensionReasonMainStop,
} VeLiveReplayKitExtensionReason;

@protocol VeLiveReplayKitExtensionDelegate <NSObject>
@optional
/** {zh}
 * @type api
 * @brief 主 app 请求停止录屏的回调
 * @param broadcast 屏幕推流管理对象。
 * @param reason 主 app 请求停止录屏的原因。
 * @notes <br>
 *    当 app 调用 `[VeLivePusher stopScreenCapture]` 方法，或出现不兼容问题，都会触发此回调。如果屏幕推流停止是由于操作系统停止屏幕采集而导致的，此回调不会被触发。
 */
/** {en}
 * @type api
 * @brief Occurs when the app requests to stop screen streaming.
 * @param broadcast The screen streaming management object.
 * @param reason The reason why the app requests to stop screen streaming.
 * @notes <br>
 *    This callback is triggered when the app calls the `[VeLivePusher stopScreenCapture]` method or when certain compatibility issues occur. This callback will not be triggered if screen streaming stops due to the operating system stopping screen capturing.
 */
- (void)broadcastFinished:(VeLiveReplayKitExtension *)broadcast reason:(VeLiveReplayKitExtensionReason)reason;
@end
/** {zh}
 * @type api
 * @brief 屏幕采集 Extension 管理类。
 */
/** {en}
 * @type api
 * @brief The screen capturing extension class.
 */
@interface VeLiveReplayKitExtension : NSObject
/** {zh}
 * @type api
 * @brief 返回单例 `VeLiveReplayKitExtension` 实例。
 */
/** {en}
 * @type api
 * @brief Returns a singleton `VeLiveReplayKitExtension` instance.
 */
+ (instancetype)sharedInstance;
/** {zh}
 * @type api
 * @brief 该方法需要在 `[RPBroadcastSampleHandler broadcastStartedWithSetupInfo:]` 回调被触发时调用。
 * @param applicationGroupIdentifier 屏幕采集管理类和 app 对应的 App Group ID。
 * @param delegate 代理对象
 */
/** {en}
 * @type api
 * @brief Call this method when the `[RPBroadcastSampleHandler broadcastStartedWithSetupInfo:]` callback is triggered.
 * @param applicationGroupIdentifier The App Group ID shared by the extension and the app.
 * @param delegate The delegate object.
 */
- (void)startWithAppGroup:(nullable NSString *)applicationGroupIdentifier delegate:(id<VeLiveReplayKitExtensionDelegate>)delegate;
/** {zh}
 * @type api
 * @brief 该方法需要在 `[RPBroadcastSampleHandler pauseBroadcast]` 回调被触发时调用。
 */
/** {en}
 * @type api
 * @brief Call this method when the `[RPBroadcastSampleHandler pauseBroadcast]` callback is triggered.
 */
- (void)broadcastPaused;
/** {zh}
 * @type api
 * @brief 该方法需要在 `[RPBroadcastSampleHandler resumeBroadcast]` 回调被触发时调用。
 */
/** {en}
 * @type api
 * @brief Call this method when the `[RPBroadcastSampleHandler resumeBroadcast]` callback is triggered.
 */
- (void)broadcastResumed;
/** {zh}
 * @type api
 * @brief 该方法需要在 `[RPBroadcastSampleHandler finishBroadcast]` 回调被触发时调用。
 */
/** {en}
 * @type api
 * @brief Call this method when the `[RPBroadcastSampleHandler finishBroadcast]` callback is triggered.
 */
- (void)broadcastFinished;
/** {zh}
 * @type api
 * @brief 该方法需要在 `[RPBroadcastSampleHandler processSampleBuffer:withType:]` 回调被触发时调用。
 * @param sampleBuffer 音视频数据
 * @param sampleBufferType 数据类型
 */
/** {en}
 * @type api
 * @brief Call this method when the `[RPBroadcastSampleHandler processSampleBuffer:withType:]` callback is triggered.
 * @param sampleBuffer The video or audio data.
 * @param sampleBufferType The data type.
 */
- (void)processSampleBuffer:(CMSampleBufferRef)sampleBuffer withType:(RPSampleBufferType)sampleBufferType;
@end

NS_ASSUME_NONNULL_END
