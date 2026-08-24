#import <Foundation/Foundation.h>
/**
 Copyright (c) 2023 The VeLivePlayer project authors. All Rights Reserved.
 @brief VeLivePlayerError
*/

/**
 * @locale zh
 * @type errorcode
 * @brief 拉流 SDK 错误码。
 */
/**
 * @locale en
 * @type errorcode
 * @brief The Player SDK error codes.
 */
typedef NS_ENUM(NSInteger, VeLivePlayerErrorCode) {
    /**
     * @locale zh
     * @brief 没有错误。
     */
    /**
     * @locale en
     * @brief No error. 
     */
    VeLivePlayerNoError = 0,
    
    /**
     * @locale zh
     * @brief License 无效。可能是 License 集成错误或已过期导致。
     * **请检查 License 的集成方式和有效期。如果问题仍然存在，请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076)。**
     */
    /**
     * @locale en
     * @brief The license is invalid. This may be caused by a license integration error or an expired license. 
     * **Please check the license integration and validity period. If the problem persists, please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerInvalidLicense = -1,
    
    /**
     * @locale zh
     * @brief 传入参数不符合规范。
     * **请检查并重试。**
     */
    /**
     * @locale en
     * @brief Invalid parameters. 
     * **Please check and try again.**
     */
    VeLivePlayerInvalidParameter = -2,
    
    /**
     * @locale zh
     * @brief 调用时机错误导致调用被拒绝。
     * **请检查调用时机并重试。建议在开发阶段处理该错误。**
     */
    /**
     * @locale en
     * @brief The call was rejected due to incorrect timing. 
     * **Please check the timing and try again. It is recommended to handle this error during the development phase.**
     */
    VeLivePlayerErrorRefused = -3,
    
    /**
     * @locale zh
     * @brief 加载库文件失败。可能是 SDK 集成错误导致。
     * **请检查 SDK 的集成方式并重试。建议在开发阶段处理该错误。**
     */
    /**
     * @locale en
     * @brief Failed to load the library file. This may be caused by an SDK integration error. 
     * **Please check the SDK integration and try again. It is recommended to handle this error during the development phase.**
     */
    VeLivePlayerErrorLibraryLoadFailed = -4,
    
    /**
     * @locale zh
     * @brief 拉流地址不存在或无效。可能是传入的拉流地址为空、格式不合法或长度超限导致。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。如果线上出现该错误，建议通过强提示告知观众播放器不可用，并提醒观众重启播放器。**
     */
    /**
     * @locale en
     * @brief The pull stream address does not exist or is invalid. This may be caused by the pull stream address being empty, having an invalid format, or exceeding the length limit. 
     * **During development, you can monitor this error to troubleshoot usage issues. If this error occurs in a production environment, it is recommended to notify viewers with a prominent alert that the player is unavailable and ask them to restart the player.**
     */
    VeLivePlayerErrorPlayUrl = -100,
    
    /**
     * @locale zh
     * @brief 流数据不存在或网络请求数据失败。可能是直播流不存在、直播流中断、直播已结束导致。
     * **建议更换有效的拉流地址、切换到低码率流或提示网络问题。**
     */
    /**
     * @locale en
     * @brief The stream data does not exist or the network request failed. This may be caused by the live stream not existing, being interrupted, or having ended. 
     * **It is recommended to replace the pull stream address, switch to a low-bitrate stream, or prompt viewers about network issues.**
     */
    VeLivePlayerErrorNoStreamData = -101,
    
    /**
     * @locale zh
     * @brief 播放器内部重试。可能是播放器内部错误导致。
     * **建议更换有效的拉流地址、切换到低码率流或提示网络问题。**
     */
    /**
     * @locale en
     * @brief An internal retry of the player. This may be caused by an internal player error. 
     * **It is recommended to replace the pull stream address, switch to a low-bitrate stream, or prompt viewers about network issues.**
     */
    VeLivePlayerErrorInternalRetryStart = -102,
    
    /**
     * @locale zh
     * @brief 播放器内部重试失败。由于重试次数已达到最大限制，播放器已停止重试。
     * **建议更换有效的拉流地址、切换到低码率流或提示网络问题。**
     */
    /**
     * @locale en
     * @brief Internal retry of the player failed. The player has stopped retrying after reaching the maximum number of retry attempts. 
     * **It is recommended to replace the pull stream address, switch to a low-bitrate stream, or prompt viewers about network issues.**
     */
    VeLivePlayerErrorInternalRetryFailed = -103,
    
    /**
     * @locale zh
     * @brief DNS 解析失败。可能是拉流地址异常或客户端网络异常导致。
     * **建议更换有效的拉流地址、切换到低码率流或提示网络问题。**
     */
    /**
     * @locale en
     * @brief DNS parsing failed. This may be caused by an abnormal pull stream address or abnormal client network conditions. 
     * **It is recommended to replace the pull stream address, switch to a low-bitrate stream, or prompt viewers about network issues.**
     */
    VeLivePlayerErrorDnsParseFailed = -200,
    
    /**
     * @locale zh
     * @brief 网络请求失败。
     * **建议更换有效的拉流地址、切换到低码率流或提示网络问题。**
     */
    /**
     * @locale en
     * @brief The network request failed. 
     * **It is recommended to replace the pull stream address, switch to a low-bitrate stream, or prompt viewers about network issues.**
     */
    VeLivePlayerErrorNetworkRequestFailed = -201,
    
    /**
     * @locale zh
     * @brief 解封装失败。可能是使用了播放器不支持的流格式或协议，或音视频流错误导致。
     * **建议更换有效的拉流地址、切换到低码率流或提示网络问题。**
     */
    /**
     * @locale en
     * @brief Demuxing failed. This may be caused by an unsupported stream format or protocol, or audio/video stream errors. 
     * **It is recommended to replace the pull stream address, switch to a low-bitrate stream, or prompt viewers about network issues.**
     */
    VeLivePlayerErrorDemuxFailed = -300,
    
    /**
     * @locale zh
     * @brief 视频解码失败。可能是使用了播放器不支持的直播流音视频格式或解码器出错导致。
     * **建议更换有效的拉流地址、切换到低码率流或提示网络问题。如果问题仍然存在，请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076)。**
     */
    /**
     * @locale en
     * @brief Video decoding failed. This may be caused by an unsupported live stream audio/video format or a decoder error. 
     * **It is recommended to replace the pull stream address, switch to a low-bitrate stream, or prompt viewers about network issues. If the problem persists, please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorDecodeFailed = -301,
    
    /**
     * @locale zh
     * @brief 渲染失败。可能是音视频输出设备异常导致。
     * **如果线上出现该错误，建议通过强提示告知观众播放器不可用，并提醒观众重启播放器。**
     */
    /**
     * @locale en
     * @brief Rendering failed. This may be caused by an abnormal audio or video output device. 
     * **If this error occurs in a production environment, it is recommended to notify viewers with a prominent alert that the player is unavailable and ask them to restart the player.**
     */
    VeLivePlayerErrorAVOutputFailed = -302,
    
    /**
     * @locale zh
     * @brief 当前设备不在超分机型白名单内，不支持超分功能。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief The current device is not on the allowlist of super-resolution models and does not support the super-resolution feature. 
     * **During development, you can monitor this error to troubleshoot usage issues. Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorSRDeviceUnsupported = -303,
    
    /**
     * @locale zh
     * @brief 当前分辨率超出超分限制。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief The resolution exceeds the super-resolution limit. 
     * **During development, you can monitor this error to troubleshoot usage issues. Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
    */
     VeLivePlayerErrorSRResolutionUnsupported = -304,
    
    /**
     * @locale zh
     * @brief 当前帧率超出超分限制。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief The frame rate exceeds the super-resolution limit. 
     * **During development, you can monitor this error to troubleshoot usage issues. Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorSRFpsUnsupported = -305,
    
    /**
     * @locale zh
     * @brief 超分初始化失败。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief Failed to initialize super-resolution. 
     * **During development, you can monitor this error to troubleshoot usage issues. Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorSRInitFail = -306,
    
    /**
     * @locale zh
     * @brief 超分执行失败。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief Failed to execute super-resolution. 
     * **During development, you can monitor this error to troubleshoot usage issues. Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorSRExecuteFail = -307,
    
    /**
     * @locale zh
     * @brief 你使用的基础版 License 不支持 H.265 硬解和软解功能。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @brief The basic license you are using does not support the H.265 hardware and software decoding features. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerLicenseUnsupportedH265 = -308,
    
    /**
     * @locale zh
     * @brief 当前设备不支持视频锐化功能。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief The device does not support the video sharpening feature. 
     * **During development, you can monitor this error to troubleshoot usage issues. Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorSharpenDeviceUnsupported = -309,
    
    /**
     * @locale zh
     * @brief 当前分辨率超出锐化限制。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief The resolution exceeds the video sharpening limit. 
     * **During development, you can monitor this error to troubleshoot usage issues. Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorSharpenResolutionUnsupported = -310,
    
    /**
     * @locale zh
     * @brief 当前帧率超出锐化限制。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief The frame rate exceeds the video sharpening limit. 
     * **During development, you can monitor this error to troubleshoot usage issues. Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorSharpenFpsUnsupported = -312,
    
    /**
     * @locale zh
     * @brief 锐化初始化失败。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief Failed to initialize video sharpening. 
     * **During development, you can monitor this error to troubleshoot usage issues. Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorSharpenInitFail = -313,
    
    /**
     * @locale zh
     * @hidden
     * @brief 你使用的基础版 License 不支持 H.266 软解功能。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @hidden
     * @brief The basic license you are using does not support the H.266 software decoding feature. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedH266 = -314,
    
    /**
     * @locale zh
     * @brief 你使用的基础版 License 不支持自适应码率（Adaptive Bit-Rate，简称 ABR）功能。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @brief The basic license you are using does not support the adaptive bitrate (ABR) streaming feature. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedABR = -315,
    
    /**
     * @locale zh
     * @brief 你使用的基础版 License 不支持播放 DRM（Digital Rights Management）加密流。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @brief The basic license you are using does not support playing DRM (Digital Rights Management)-encrypted streams. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedDRM = -316,
    
    /**
     * @locale zh
     * @brief 你使用的基础版 License 不支持 SEI（Supplemental Enhancement Information，补充增强信息）消息接收功能。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @brief The basic license you are using does not support the Supplemental Enhancement Information (SEI) message reception feature. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedSEI = -317,
    
    /**
     * @locale zh
     * @brief 你使用的基础版 License 不支持超分功能。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @brief The basic license you are using does not support the super-resolution feature. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedSuperResolution = -318,

    /**
     * @locale zh
     * @brief 你使用的基础版 License 不支持视频锐化功能。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @brief The basic license you are using does not support the video sharpening feature. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedSharpen = -319,
    
    /**
     * @locale zh
     * @brief 你使用的基础版 License 不支持 QUIC 协议。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @brief The basic license you are using does not support the QUIC protocol. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedQUIC = -320,
    
    /**
     * @locale zh
     * @hidden
     * @brief 你使用的基础版 License 不支持播放 CMAF 流。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @hidden
     * @brief The basic license you are using does not support playing CMAF streams. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedCMAF = -321,

    /**
     * @locale zh
     * @hidden
     * @brief 你使用的基础版 License 不支持 DASH 协议。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @hidden
     * @brief The basic license you are using does not support the DASH protocol. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedDASH = -322,
    
    /**
     * @locale zh
     * @brief 你使用的基础版 License 不支持播放 RTM 流。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @brief The basic license you are using does not support playing RTM streams. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedRTM = -323,
    
    /**
     * @locale zh
     * @brief 你使用的基础版 License 不支持主备流切换功能。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @brief The basic license you are using does not support the primary-backup stream switching feature. 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedMainBackup = -324,
    
    /**
     * @locale zh
     * @brief 你使用的基础版 License 不支持播放 FLV 低延时流（延时 2-3 秒）。
     * **请购买使用高级版 License。有关如何获取高级版 License，详见[获取 SDK License](https://www.volcengine.com/docs/6469/94904?lang=zh)。**
     */
    /**
     * @locale en
     * @brief The basic license you are using does not support playing low-latency FLV streams (with a latency of 2 to 3 seconds). 
     * **Please purchase and use the premium license. For more information on how to get the premium license, see [Getting your SDK license](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-sdk-management?lang=en).**
     */
    VeLivePlayerErrorLicenseUnsupportedFLVLowLatency = -325,

    /**
     * @locale zh
     * @brief DRM 鉴权失败。
     * **如果线上出现该错误，建议通过强提示告知观众播放器不可用，并提醒观众重启播放器。**
     */
    /**
     * @locale en
     * @brief DRM authentication failed. 
     * **If this error occurs in a production environment, it is recommended to notify viewers with a prominent alert that the player is unavailable and ask them to restart the player.**
     */
    VeLivePlayerDRMFetchCKCFailed = -400,
    
    /**
     * @locale zh
     * @brief SPC（Server Playback Context，即服务器播放上下文）生成失败。
     * **如果线上出现该错误，建议通过强提示告知观众播放器不可用，并提醒观众重启播放器。**
     */
    /**
     * @locale en
     * @brief Failed to generate the Server Playback Context (SPC). 
     * **If this error occurs in a production environment, it is recommended to notify viewers with a prominent alert that the player is unavailable and ask them to restart the player.**
     */
    VeLivePlayerDRMFetchSPCFailed = -401,
    
    /**
     * @locale zh
     * @brief 播放器不支持清晰度档位切换。
     * **在开发阶段，你可以通过监控该错误，排查使用问题。请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief The player does not support quality level switching. 
     * **During development, you can monitor this error to troubleshoot usage issues. Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorNotSupportResolutionSwitch = -510,
    
    /**
     * @locale zh
     * @brief 内部错误。
     * **请联系火山引擎 [技术支持](https://console.volcengine.com/workorder/create?step=2&SubProductID=P00000076) 了解详情。**
     */
    /**
     * @locale en
     * @brief Internal error. 
     * **Please contact [BytePlus technical support](https://console.byteplus.com/workorder/create?step=2&SubProductID=P00000980) for details.**
     */
    VeLivePlayerErrorInternal = -999,
    
};

/**
 * @locale zh
 * @type errorcode
 * @brief 拉流 SDK 错误。
 */
/**
 * @locale en
 * @type errorcode
 * @brief The Player SDK error.
 */
@interface VeLivePlayerError : NSError

/**
 * @locale zh
 * @brief 拉流 SDK 错误码。
 */
/**
 * @locale en
 * @brief The Player SDK error code.
 */
@property (nonatomic, readonly) NSInteger errorCode;

/**
 * @locale zh
 * @brief 拉流 SDK 子错误码。
 */
/**
 * @locale en
 * @brief The Player SDK sub error code.
 */
@property (nonatomic, readonly) NSInteger subErrorCode;

/**
 * @locale zh
 * @brief 拉流 SDK 错误信息。
 */
/**
 * @locale en
 * @brief The Player SDK error message.
 */
@property (nonatomic, readonly, nullable) NSString* errorMsg;

@end
