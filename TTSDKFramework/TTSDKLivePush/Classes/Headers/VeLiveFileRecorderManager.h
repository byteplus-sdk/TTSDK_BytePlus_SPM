/*
 * Copyright (c) 2022 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher File Recorder Manager
*/

#import <Foundation/Foundation.h>
#import "VeLivePusherDef.h"

NS_ASSUME_NONNULL_BEGIN

/**
 * @locale zh
 * @type api
 * @brief 直播录制管理对象。
 */
/**
 * @locale en
 * @type api
 * @brief Live recording management object.
 */
@interface VeLiveFileRecorderManager : NSObject

/**
 * @locale zh
 * @type api
 * @brief 开始直播录制。
 * @notes - 请在调用 [startPush:](#VeLivePusher-startpush) 推流成功之后，调用该方法，直播过程中的音视频数据将保存到本地；
 *          - 本方法为异步操作；
 *          - 开始录制后，会触发 [onFileRecordingStarted](155319#VeLiveFileRecordingListener-onfilerecordingstarted) 回调消息；
 *          - 录制出现错误，会触发 [onFileRecordingError:message:](155319#VeLiveFileRecordingListener-onfilerecordingerror-message) 回调消息。
 * @list VeLivePusher
 * @param path 录制文件保存路径，不能为空。
 * @param config 直播录制配置。详情请参见 [VeLiveFileRecorderConfiguration](155321#VeLiveFileRecorderConfiguration)。
 * @order 43
 */
/**
 * @locale en
 * @type api
 * @brief Start live recording.
 * @notes - Please call [startPush:](#VeLivePusher-startpush) After the stream is successfully pushed, call this method, and the audio & video data during the live broadcast will be saved locally;
 *          - This method is an asynchronous operation;
 *          - After starting recording, [onFileRecordingStarted](#docs-broadcast-sdk-for-ios-callbackVeLiveFileRecordingListener-onfilerecordingstarted) callback message;
 *          - An error in recording will trigger [onFileRecordingError:message:](#docs-broadcast-sdk-for-ios-callbackVeLiveFileRecordingListener-onfilerecordingerror-message) callback message.
 * @list VeLivePusher
 * @param path The recording file save path cannot be configured for empty
 * @param config live recording. See [VeLiveFileRecorderConfiguration](docs-broadcast-sdk-for-ios-type-definition#VeLiveFileRecorderConfiguration) for details.
 * @order 43
 */
- (void)startRecord:(NSString *)path config:(VeLiveFileRecorderConfiguration *)config;

/**
 * @locale zh
 * @type api
 * @brief 停止本地直播录制。
 * @notes - 请在调用 [startRecord:config:](#VeLiveFileRecorderManager-startrecord-config) 成功开始录制之后，调用该方法；
 *        - 本方法为异步操作；
 *        - 停止录制，会触发 [onFileRecordingStopped](155319#VeLiveFileRecordingListener-onfilerecordingstopped) 回调消息；
 *        - 录制出现错误，会触发 [onFileRecordingError:message:](155319#VeLiveFileRecordingListener-onfilerecordingerror-message) 回调消息。
 * @list VeLivePusher
 * @order 45
 */
/**
 * @locale en
 * @type api
 * @brief Stop local live recording.
 * @notes - Please call this method after calling [startRecord:config:](#VeLiveFileRecorderManager-startrecord-config) successfully starts recording;
 *          - This method is an asynchronous operation;
 *          - Stop recording, which will trigger [onFileRecordingStopped](#docs-broadcast-sdk-for-ios-callbackVeLiveFileRecordingListener-onfilerecordingstopped) callback message;
 *          - An error occurs in the recording, which will trigger [onFileRecordingError:message:](#docs-broadcast-sdk-for-ios-callbackVeLiveFileRecordingListener-onfilerecordingerror-message) callback message.
 * @list VeLivePusher
 * @order 45
 */
- (void)stopRecord;

@end

NS_ASSUME_NONNULL_END
