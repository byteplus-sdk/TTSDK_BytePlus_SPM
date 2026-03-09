/*
 * Copyright (c) 2022 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher Device Manager
*/

#import <Foundation/Foundation.h>

/**
 * @locale zh
 * @type api
 * @brief 视频采集配置类。用于配置视频采集的相关参数。
 */
/**
 * @locale en
 * @type api
 * @brief Use this class to configure video capture settings.
 */
@class VeLiveVideoCaptureConfiguration;

NS_ASSUME_NONNULL_BEGIN

/**
 * @locale zh
 * @type api
 * @brief 相机设备管理对象。
 */
/**
 * @locale en
 * @type api
 * @brief The camera manager.
 */
@interface VeLiveCameraDevice : NSObject

/**
 * @locale zh
 * @type api
 * @brief 是否支持闪光灯。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 49
 * @return <br>
 *     - `YES`：支持；
 *     - `NO`：不支持。
 */
/**
 * @locale en
 * @type api
 * @brief Checks whether flashlight is supported.
 * @notes Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 49
 * @return - `YES`: Supported;
 *         - `NO`: Not supported.
 */
- (BOOL)isTorchSupported;

/**
 * @locale zh
 * @type api
 * @brief 开启/关闭闪光灯。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 51
 * @param enable 是否开启闪光灯。默认为 `NO`。 <br>
 *        - `YES`：开启；
 *        - `NO`：关闭。
 * @return - `=0`：开启/关闭成功；
 *         - `≠0`：开启/关闭失败。
 */
/**
 * @locale en
 * @type api
 * @brief Enables or disables the flashlight.
 * @notes Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 51
 * @param enable Whether to enable the flashlight.<br>
 *         - `YES`: Enable
 *         - `NO`: (Default) Disable.
 * @return - `=0`: Success;
 *         - `≠0`: Failure.
 */
- (int)enableTorch:(BOOL)enable;

/**
 * @locale zh
 * @type api
 * @brief 设置摄像头的缩放倍数。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 52
 * @param ratio 缩放倍数。默认为原尺寸，缩放倍数的取值范围为 [[getMinZoomRatio](#VeLiveCameraDevice-getminzoomratio),[getMaxZoomRatio](#VeLiveCameraDevice-getmaxzoomratio)]。
 * @return <br>
 *     - `=0`：缩放成功；
 *     - `≠0`：缩放失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the zoom factor of the camera.
 * @notes Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 52
 * @param ratio The zoom factor. The SDK uses the original size by default. The range of the zoom factor is [[getMinZoomRatio](#VeLiveCameraDevice-getminzoomratio), [getMaxZoomRatio](#VeLiveCameraDevice-getmaxzoomratio)].
 * @return - `=0`: Success;
 *         - `≠0`: Failure.
 */
- (int)setZoomRatio:(float)ratio;

/**
 * @locale zh
 * @type api
 * @brief 获取摄像头当前的缩放倍数。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 53
 * @return - `≤0`：表示不支持缩放；
 *         - `>0`：支持缩放，数值表示当前缩放倍数。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the current zoom factor of the camera.
 * @notes Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 53
 * @return - `≤0`: The camera does not support zooming;
 *         - `>0`: The zoom factor.
 */
- (float)getCurrentZoomRatio;

/**
 * @locale zh
 * @type api
 * @brief 获取摄像头的最大缩放倍数。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 54
 * @return <br>
 *         - `≤0`：表示不支持缩放；
 *         - `>0`：支持缩放，数值表示最大缩放倍数。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the maximum zoom factor of the camera.
 * @notes Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 54
 * @return - `≤0`: The camera does not support zooming;
 *         - `>0`: The maximum zoom factor.
 */
- (float)getMaxZoomRatio;

/**
 * @locale zh
 * @type api
 * @brief 获取摄像头的最小缩放倍数。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 55
 * @return <br>
 *         - `≤0`：表示不支持缩放；
 *         - `>0`：支持缩放，数值表示最小缩放倍数。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the minimum zoom factor of the camera.
 * @notes Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 55
 * @return - `≤0`: The camera does not support zooming;
 *         - `>0`: The minimum zoom factor.
 */
- (float)getMinZoomRatio;

/**
 * @locale zh
 * @type api
 * @brief 是否支持自动对焦。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 56
 * @return <br>
 *     - `YES`：支持；
 *     - `NO`：不支持。
 */
/**
 * @locale en
 * @type api
 * @brief Checks whether autofocus is supported.
 * @notes Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 56
 * @return - `YES`: Supported;
 *         - `NO`: Not supported.
 */
- (BOOL)isAutoFocusEnabled;

/**
 * @locale zh
 * @type api
 * @brief 开启/关闭自动对焦功能。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 57
 * @param enable 是否开启自动对焦，默认为 `YES`。
 *     - `YES`：开启；
 *     - `NO`：关闭。
 * @return <br>
 *     - `=0`：开启/关闭成功；
 *     - `≠0`：开启/关闭失败。
 */
/**
 * @locale en
 * @type api
 * @brief Enables or disables autofocus.
 * @notes Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 57
 * @param enable Whether to enable autofocus.
 *      - `YES`: (Default) Enable;
 *      - `NO`: Disable.
 * @return - `=0`: Success;
 *         - `≠0`: Failure.
 */
- (int)enableAutoFocus:(BOOL)enable;

/**
 * @locale zh
 * @type api
 * @brief 设置摄像头的对焦位置。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 58
 * @param position 以左上角为原点，对焦点距当前视图的坐标值。
 * @return <br>
 *     - `=0`：设置成功；
 *     - `≠0`：设置失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the focus position of the camera.
 * @notes <br/>
 *        Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 58
 * @param position The coordinate of the focus point from the upper left corner of the current view.
 * @return - `=0`: Success;
 *         - `≠0`: Failure.
 */
- (int)setFocusPosition:(CGPoint)position;


/**
 * @locale zh
 * @type api
 * @brief 检查当前摄像头是否支持自动曝光功能。
 * @notes 在调用 startVideoCapture:{@link #VeLivePusher#startVideoCapture:} 启动视频采集后，调用该方法。
 * @list VeLiveCameraDevice
 * @order 59
 * @return 
 * - `YES`：支持。
 * - `NO`：不支持。
 */
/**
 * @locale en
 * @type api
 * @brief Checks whether the current camera supports auto exposure.
 * @notes Call this method after calling startVideoCapture:{@link #VeLivePusher#startVideoCapture:} to start video capture.
 * @list VeLiveCameraDevice
 * @order 59
 * @return 
 * - `YES`: Supported.
 * - `NO`: Not supported.
 */
- (BOOL)isAutoExposureEnabled;

/**
 * @locale zh
 * @type api
 * @brief 开启或关闭自动曝光功能。
 * @notes 在调用 startVideoCapture:{@link #VeLivePusher#startVideoCapture:} 启动视频采集后，调用该方法。
 * @list VeLiveCameraDevice
 * @order 60
 * @param enable 是否开启自动曝光功能。默认值为 `NO`。
 *   - `YES`: 开启自动曝光。
 *   - `NO`: 关闭自动曝光。
 * @return 
 *   - `0`: 成功。
 *   - `≠0`: 失败。
 */
/**
 * @locale en
 * @type api
 * @brief Enables or disables the auto exposure feature.
 * @notes Call this method after calling startVideoCapture:{@link #VeLivePusher#startVideoCapture:} to start video capture.
 * @list VeLiveCameraDevice
 * @order 60
 * @param enable Whether to enable auto exposure. The default value is `NO`.
 *   - `YES`: Enable auto exposure.
 *   - `NO`: Disable auto exposure.
 * @return 
 *   - `0`: Success.
 *   - `≠0`: Failure.
 */
- (int)enableAutoExposure:(BOOL)enable;

/**
 * @locale zh
 * @type api
 * @brief 检查当前使用的摄像头是否支持手动设置曝光点。
 * @list VeLiveCameraDevice
 * @notes 必须已调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 使用 SDK 内部采集模块进行视频采集时，才能检查曝光点设置能力。
 * @order 61
 * @return  <br>
 *     - `YES`: 支持。 <br>
 *     - `NO`: 不支持。
 */
/**
 * @locale en
 * @type api
 * @brief Checks if manual exposure setting is available for the currently used camera.
 * @list VeLiveCameraDevice
 * @notes You must call [startVideoCapture:](#VeLivePusher-startvideocapture) to start SDK internal video capturing before calling this API.
 * @order 61
 * @return - `YES`: Available.
 *         - `NO`: Unavailable.
 */
- (BOOL)isExposurePositionSupported;

/**
 * @locale zh
 * @type api
 * @brief 设置当前使用的摄像头的曝光点。
 * @param position 曝光点坐标。以本地预览画布的左上为坐标原点，`position`的`x`字段为曝光点水平方向归一化坐标，`y`字段为曝光点垂直方向归一化坐标，取值范围为 [0, 1]。
 * @notes - 必须已调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 使用 SDK 内部采集模块进行视频采集，并且使用 SDK 内部渲染时，才能设置曝光点。
 *        - 曝光点设置为画布中央（即`x`和`y`均取 0.5）时，恢复系统默认值。
 *        - 调用 [stopVideoCapture:](155318#VeLivePusher-stopvideocapture) 关闭内部采集后，设置的曝光点失效。
 * @list VeLiveCameraDevice
 * @order 62
 * @return  <br>
 *     - `=0`: 成功。
 *     - `≠0`: 失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the manual exposure position for the currently used camera.
 * @param position The position of the exposure point. Setting the upper-left corner of the canvas as the origin, the `x` in `position` means the x-coordinate of the exposure point in range of [0, 1], and the `y` in `position` means the y-coordinate of the exposure point in range of [0, 1].
 * @notes - You must call [startVideoCapture:](#VeLivePusher-startvideocapture) to start SDK internal video capturing, and use SDK internal rendering before calling this API.
 *        - When you set the exposure point at the center of the canvas, the exposure point setting will be canceled.
 *        - The camera exposure point setting will be invalid after calling [stopVideoCapture:](#VeLivePusher-stopvideocapture) to stop internal capturing.
 * @list VeLiveCameraDevice
 * @order 62
 * @return - `=0`: Success.
 *         - `≠0`: Failure.
 */
- (int)setExposurePosition:(CGPoint)position;

/**
 * @locale zh
 * @type api
 * @brief 设置当前使用的摄像头的曝光补偿。
 * @notes - 必须已调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 使用 SDK 内部采集模块进行视频采集时，才能设置曝光补偿。
 *        - 调用 [stopVideoCapture:](#VeLivePusher-stopvideocapture) 关闭内部采集后，设置的曝光补偿失效。
 * @list VeLiveCameraDevice
 * @order 63
 * @param value 曝光补偿值，取值范围 [[getMinExposureCompensation](#VeLiveCameraDevice-getminexposurecompensation), [getMaxExposureCompensation](#VeLiveCameraDevice-getmaxexposurecompensation)]，`0` 为系统默认值表示没有曝光补偿。
 * @return - `=0`：设置成功；
 *         - `≠0`：设置失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the exposure compensation for the currently used camera.
 * @param value The range of the exposure compensation is [[getMinExposureCompensation](#VeLiveCameraDevice-getminexposurecompensation), [getMaxExposureCompensation](#VeLiveCameraDevice-getmaxexposurecompensation)]. Default to `0`, which means no exposure compensation.
 * @notes - You must call [startVideoCapture:](#VeLivePusher-startvideocapture) to start SDK internal video capturing, and use SDK internal rendering before calling this API.
 *        - The camera exposure compensation setting will be invalid after calling [stopVideoCapture:](#VeLivePusher-stopvideocapture) to stop internal capturing.
 * @list VeLiveCameraDevice
 * @order 63
 * @return - `=0`: Success.
 *         - `≠0`: Failure.
 */
- (int)setExposureCompensation:(float)value;

/**
 * @locale zh
 * @type api
 * @brief 获取摄像头的最小曝光补偿。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 64
 * @return <br>
 *     - `≤0`：表示不支持曝光补偿；
 *     - `>0`：支持曝光补偿，数值表示最小曝光补偿。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the minimum exposure compensation of the camera.
 * @notes Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 64
 * @return - `≤0`: The camera does not support exposure;
 *         - `>0`: The minimum exposure compensation.
 */
- (float)getMinExposureCompensation;

/**
 * @locale zh
 * @type api
 * @brief 获取摄像头的最大曝光补偿。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 65
 * @return <br>
 *     - `≤0`：表示不支持曝光补偿；
 *     - `>0`：支持曝光补偿，数值表示最大曝光补偿。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the maximum exposure compensation of the camera.
 * @notes <br/>
 *        Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 65
 * @return - `≤0`: The camera does not support exposure;
 *         - `>0`: The maximum exposure compensation.
 */
- (float)getMaxExposureCompensation;


/**
 * @locale zh
 * @type api
 * @brief 获取当前摄像头的曝光补偿。
 * @return 当前摄像头的曝光补偿。`0` 代表无曝光补偿。取值范围为 [getMinExposureCompensation{@link #VeLiveCameraDevice#getMinExposureCompensation},getMaxExposureCompensation{@link #VeLiveCameraDevice#getMaxExposureCompensation}]。
 * @notes 在调用 startVideoCapture:{@link #VeLivePusher#startVideoCapture:} 启动视频采集后，调用该方法。
 * @list VeLiveCameraDevice
 * @order 66
 */
/**
 * @locale en
 * @type api
 * @brief Gets the current exposure compensation of the camera.
 * @return The current exposure compensation of the camera. `0` means no exposure compensation. The value range is [getMinExposureCompensation{@link #VeLiveCameraDevice#getMinExposureCompensation},getMaxExposureCompensation{@link #VeLiveCameraDevice#getMaxExposureCompensation}].
 * @notes Call this method after calling startVideoCapture:{@link #VeLivePusher#startVideoCapture:} to start video capture.
 * @list VeLiveCameraDevice
 * @order 66
 */
- (float)getCurrentExposureCompensation;

/**
 * @locale zh
 * @hidden
 * @type api
 * @brief 设置相机参数。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 67
 * @param parameter 相机参数字典，包含要设置的参数名称（键）和对应的值
 */
/**
 * @locale en
 * @hidden
 * @type api
 * @brief Sets camera parameters.
 * @notes Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 67
 * @param parameter The parameter name (key) and the corresponding value.
 */
- (void)setParameter:(NSDictionary *)parameter;

/**
 * @locale zh
 * @hidden
 * @type api
 * @brief 获取相机参数。
 * @notes 需要在调用 [startVideoCapture:](#VeLivePusher-startvideocapture) 启动相机采集后，调用本方法。
 * @list VeLiveCameraDevice
 * @order 68
 * @param key 需要获取的相机参数的名称。
 * @return <br>
 *      相机参数的值，具体类型需要根据参数名称确定。
 */
/**
 * @locale en
 * @hidden
 * @type api
 * @brief Gets camera parameters.
 * @notes <br/>
 *        Call this method after calling [startVideoCapture:](#VeLivePusher-startvideocapture) to start camera capture.
 * @list VeLiveCameraDevice
 * @order 68
 * @param key The parameter name.
 * @return The value of the camera parameter. The data type is determined by the parameter name you set when calling the method.
 */
- (id)getParameter:(NSString *)key;
@end

/**
 * @locale zh
 * @type api
 * @brief 音频设备管理类。该类提供了用于管理和控制音频设备，包括设置音量、获取当前音量、检查硬件耳返支持情况、开启或关闭耳返的方法。
 */
/**
 * @locale en
 * @type api
 * @brief The audio device manager.
 */
@interface VeLiveAudioDevice : NSObject

/**
 * @locale zh
 * @type api
 * @brief 设置音量响度。
 * @list VeLiveAudioDevice
 * @order 60
 * @param level 音量响度等级，取值范围为 [0.0,4.0]。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the volume.
 * @param level The volume. The value range is [0.0,4.0].
 * @list VeLiveAudioDevice
 * @order 60
 */
- (void)setVoiceLoudness:(float)level;

/**
 * @locale zh
 * @type api
 * @brief 获取当前音量响度。
 * @list VeLiveAudioDevice
 * @order 61
 * @return <br>
 *      当前音量响度等级。
 */
/**
 * @locale en
 * @type api
 * @brief Gets the current volume.
 * @list VeLiveAudioDevice
 * @order 61
 * @return  <br>
 *      The current volume.
 */
- (float)getVoiceLoudness;

/**
 * @locale zh
 * @type api
 * @brief 查询是否支持硬件耳返。
 * @return <br>
 *     - `YES`：支持；
 *     - `NO`：不支持。
 * @list Pusher
 * @order 62
 */
/**
 * @locale en
 * @type api
 * @brief Checks whether in-ear monitoring is supported.
 * @return  <br>
 *      - `YES`: Supported;
 *      - `NO`: Not supported.
 * @list Pusher
 * @order 62
 */
- (BOOL)isSupportHardwareEcho;

/**
 * @locale zh
 * @type api
 * @brief 是否开启耳返功能。
 * @param enable 耳返功能开关。默认值为 `NO`。<br>
 *      - `YES`：开启；
 *      - `NO`：关闭。
 * @notes <br/>
 *        需要在调用 [startAudioCapture:](#VeLivePusher-startaudiocapture) 启动音频采集后，调用本方法。
 * @list Pusher
 * @order 64
 */
/**
 * @locale en
 * @type api
 * @brief Enables or disables in-ear monitoring.
 * @param enable Whether to enable in-ear monitoring. <br>
 *       - `YES`: Enable;
 *       - `NO`: (Default) Disable.
 * @notes <br/>
 *        Call this method after calling [startAudioCapture:](#VeLivePusher-startaudiocapture) to start audio capture.
 * @list Pusher
 * @order 64
 */
- (void)enableEcho:(BOOL)enable;

/**
 * @locale zh
 * @type api
 * @brief 获取当前耳返开启状态。
 * @notes <br/>
 *        需要在调用 [startAudioCapture:](#VeLivePusher-startaudiocapture) 启动音频采集后，调用本方法。
 * @list Pusher
 * @order 65
 * @return <br>
 *     - `YES`：开启；
 *     - `NO`：关闭。
 */
/**
 * @locale en
 * @type api
 * @brief Checks whether in-ear monitoring is enabled.
 * @notes <br/>
 *        Call this method after calling [startAudioCapture:](#VeLivePusher-startaudiocapture) to start audio capture.
 * @list Pusher
 * @order 65
 * @return  <br>
 *      - `YES`: Enabled;
 *      - `NO`: Disabled.
 */
- (BOOL)isEnableEcho;
@end

NS_ASSUME_NONNULL_END
