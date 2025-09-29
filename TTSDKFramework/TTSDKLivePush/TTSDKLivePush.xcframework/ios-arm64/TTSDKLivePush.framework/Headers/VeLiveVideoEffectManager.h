/*
 * Copyright (c) 2022 The VeLivePusher project authors. All Rights Reserved.
 * @brief Objective-C VeLivePusher Video Effect Manager
*/

#import <Foundation/Foundation.h>
#import <CoreMedia/CoreMedia.h>

NS_ASSUME_NONNULL_BEGIN
@class VeLiveVideoEffectLicenseConfiguration;

/**
 * @locale zh
 * @type api
 * @brief 视频特效管理对象。用于管理和设置视频特效，包括美颜、美形、美体、美妆、滤镜等。
 */
/**
 * @locale en
 * @type api
 * @brief The special effects manager. With the special effects manager, you can do the following:
 *         - Set beauty AR
 *         - Set special effects
 *         - Set materials
 *         - Set stickers
 *         - Set filters
 */
@interface VeLiveVideoEffectManager : NSObject

/**
 * @locale zh
 * @type api
 * @brief 视频特效许可证配置，用于初始化视频特效管理对象。
 * @list VeLiveVideoEffectManager
 * @order 2
 * @param config 特效初始化配置，详情请参见 [VeLiveVideoEffectLicenseConfiguration](155321#VeLiveVideoEffectLicenseConfiguration)。
 * @return <br>
 *     - `0`：调用成功；
 *     - `-1`：调用失败。
 */
/**
 * @locale en
 * @type api
 * @brief Initializes the special effects manager.
 * @param config The special effects configurations. See VeLiveVideoEffectLicenseConfiguration{@link #VeLiveVideoEffectLicenseConfiguration} for details.
 * @list VeLiveVideoEffectManager
 * @order 76
 * @return  <br>
 *      - `0`: Success;
 *      - `-1`: Failure.
 */
- (int)setupWithConfig:(VeLiveVideoEffectLicenseConfiguration *)config;

/**
 * @locale zh
 * @type api
 * @brief 在许可证过期后，可调用该方法更新 License，本方法仅对在线 License 有效。
 * @notes <br/>
 *        - 需要通过调用 [setupWithConfig:](155318#VeLiveVideoEffectManager-setupwithconfig) 设置视频特效许可证后调用；
 *        - 本方法为异步操作。
 * @list VeLiveVideoEffectManager
 * @order 3
 * @param completion 结果回调信息。
 */
/**
 * @locale en
 * @type api
 * @brief Updates the special effects license after the existing license expires. This method is effective only if you authenticate the license online.
 * @param completion The result callback.
 * @notes <br/>
 *        - Call this method after you set the video effects license by calling [setupWithConfig:](#VeLiveVideoEffectManager-setupwithconfig);
 *        - This method is an asynchronous operation.
 * @list VeLiveVideoEffectManager
 * @order 76
 */
- (void)updateLicense:(void (^)(int result, NSString *_Nullable message))completion;

/**
 * @locale zh
 * @type api
 * @brief 设置特效算法模型包的路径。
 * @notes 
 *        需要通过调用 [setupWithConfig:](#VeLiveVideoEffectManager-setupwithconfig) 设置视频特效许可证后调用。
 * @list VeLiveVideoEffectManager
 * @order 4
 * @param path 特效算法模型包的路径。
 * @return <br>
 *     - `0`：调用成功；
 *     - `-1`：调用失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the path to the algorithm models of the special effects.
 * @param path The path to the algorithm models of the special effects.
 * @notes <br/>
 *        Call this method after you set the special effects license by calling [setupWithConfig:](#VeLiveVideoEffectManager-setupwithconfig).
 * @list VeLiveVideoEffectManager
 * @order 77
 * @return  <br>
 *      - `0`: Success;
 *      - `-1`: Failure.
 */
- (int)setAlgoModelPath:(NSString *)path;

/**
 * @locale zh
 * @type api
 * @brief 创建/销毁特效引擎。
 * @notes <br/>
 *        - 该方法需要在调用 [setupWithConfig:](#VeLiveVideoEffectManager-setupwithconfig) 和 [setAlgoModelPath:](#VeLiveVideoEffectManager-setalgomodelpath) 后调用；
 *        - 该方法不直接开启/关闭视频特效，您需要在调用该方法后，调用 [setComposeNodes:](#VeLiveVideoEffectManager-setcomposenodes) 开启视频特效；
 *        - 通用场景下，特效引擎会随 `EffectManager` 销毁而销毁。如果您对性能有较高要求，也可以在不使用特效相关功能时，调用该方法销毁特效引擎；
 *        - 如果重复创建/销毁特效引擎，会产生时间消耗。
 * @list VeLiveVideoEffectManager
 * @order 5
 * @param enable 是否创建特效引擎。默认为 `NO`。 <br>
 *               - `YES`：创建；
 *               - `NO`：销毁。
 * @return <br>
 *     - `0`：调用成功；
 *     - `-1`：调用失败。
 */
/**
 * @locale en
 * @type api
 * @brief Creates or destroys the special effects engine.
 * @notes <br/>
 *        - Call this method after calling [setupWithConfig:](#VeLiveVideoEffectManager-setupwithconfig) and [setAlgoModelPath:](#VeLiveVideoEffectManager-setalgomodelpath).
 *        - This method does not enable or disable video special effects. Call [setComposeNodes:](#VeLiveVideoEffectManager-setcomposenodes) after calling this method to enable video special effects.
 *        - In most cases, the special effects engine will be destroyed when the `EffectManager` is destroyed. However, if you have high performance requirements, you can call this method to manually destroy the special effects engine when you are not using special effects-related features.
 *        - Creating or destroying the special effects engine repeatedly can result in increased processing time.
 * @list VeLiveVideoEffectManager
 * @order 78
 * @param enable Whether to create or destroy the special effects engine. <br>
 *                - `YES`: Create.
 *                - `NO`: (Default) Destroy.
 * @return  <br>
 *      - `0`: Success;
 *      - `-1`: Failure.
 */
- (int)setEnable:(BOOL)enable;

/**
 * @locale zh
 * @type api
 * @brief 设置视频特效组合。支持设置 `ComposeMakeup.bundle` 中的功能，包括美颜、美形、美体、美妆等。
 * @notes <br/>
 *        - 需要在调用 [setEnable:](#VeLiveVideoEffectManager-setenable) 创建特效引擎后，调用本方法；
 *        - 重复调用本方法，仅最后一次调用生效；
 *        - 如果需要在当前的视频特效组合中叠加特效，可调用 [appendComposeNodes:](#VeLiveVideoEffectManager-appendcomposenodes) 方法。
 * @list VeLiveVideoEffectManager
 * @order 6
 * @param nodes 视频特效素材包路径数组。
 * @return <br>
 *     - `0`：调用成功；
 *     - `-1`：调用失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the special effects you want to apply to the video. You can choose effects from `ComposeMakeup.bundle`.
 * @notes <br/>
 *        - Call this method after calling [setEnable:](#VeLiveVideoEffectManager-setenable).
 *        - If you make multiple calls to this method, only the last call takes effect.
 *        - To add more effects to the existing effects settings, call [appendComposeNodes:](#VeLiveVideoEffectManager-appendcomposenodes).
 * @list VeLiveVideoEffectManager
 * @order 79
 * @param nodes The paths to the special effects resources.
 * @return  <br>
 *      - `0`: Success.
 *      - `-1`: Failure.
 */
- (int)setComposeNodes:(nullable NSArray<NSString *> *)nodes;

/**
 * @locale zh
 * @type api
 * @brief 调用本方法，会在 [setComposeNodes:](#VeLiveVideoEffectManager-setcomposenodes) 设置的视频特效组合的基础上叠加特效。
 * @notes 需要在调用 [setEnable:](#VeLiveVideoEffectManager-setenable) 创建特效引擎后，调用本方法。
 * @list VeLiveVideoEffectManager
 * @order 7
 * @param nodes 视频特效素材包路径数组。
 * @return <br>
 *     - `0`：调用成功；
 *     - `-1`：调用失败。
 */
/**
 * @locale en
 * @type api
 * @brief Adds one or more effects to the existing effects settings that you have configured with [setComposeNodes:](#VeLiveVideoEffectManager-setcomposenodes).
 * @notes Call this method after calling [setEnable:](#VeLiveVideoEffectManager-setenable).
 * @list VeLiveVideoEffectManager
 * @order 80
 * @param nodes The paths to the special effects resources.
 * @return  <br>
 *      - `0`: Success.
 *      - `-1`: Failure.
 */
- (int)appendComposeNodes:(NSArray<NSString *> *)nodes;

/**
 * @locale zh
 * @type api
 * @brief 调用本方法，可移除调用 [setComposeNodes:](#VeLiveVideoEffectManager-setcomposenodes) 和 [ppendComposeNodes:](#VeLiveVideoEffectManager-appendcomposenodes) 设置的视频特效资源。
 * @notes 需要在调用 [setEnable:](#VeLiveVideoEffectManager-setenable) 创建特效引擎后，调用本方法。
 * @list VeLiveVideoEffectManager
 * @order 8
 * @param nodes 视频特效素材包路径数组。
 * @return <br>
 *     - `0`：调用成功；
 *     - `-1`：调用失败。
 */
/**
 * @locale en
 * @type api
 * @brief Removes one or more special effects resources set by the [setComposeNodes:](#VeLiveVideoEffectManager-setcomposenodes) or [ppendComposeNodes:](#VeLiveVideoEffectManager-appendcomposenodes) methods.
 * @notes Call this method after calling [setEnable:](#VeLiveVideoEffectManager-setenable).
 * @list VeLiveVideoEffectManager
 * @order 81
 * @param nodes The paths to the special effects resources.
 * @return  <br>
 *      - `0`: Success.
 *      - `-1`: Failure.
 */
- (int)removeComposeNodes:(NSArray<NSString *> *)nodes;

/**
 * @locale zh
 * @type api
 * @brief 设置视频特效强度。
 * @notes <br/>
 *        - 需要在调用 [setComposeNodes:](#VeLiveVideoEffectManager-setcomposenodes) 设置视频特效组合或调用 [appendComposeNodes:](#VeLiveVideoEffectManager-appendcomposenodes) 叠加视频特效素材包后，调用本方法；
 *        - 该方法仅适用于同时含有上述三个参数的特效资源，对于没有强度参数的特效（如贴纸），该方法无效。
 * @list VeLiveVideoEffectManager
 * @order 9
 * @param node 视频特效素材包路径。
 * @param key 需要设置的素材 key 名称
 * @param intensity 需要设置的强度值。取值范围为 [0.0,1.0]。
 * @return <br>
 *     - `0`：调用成功；
 *     - `-1`：调用失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the intensity of a special effect.
 * @notes <br/>
 *        - Call this method after calling [setComposeNodes:](#VeLiveVideoEffectManager-setcomposenodes) or [appendComposeNodes:](#VeLiveVideoEffectManager-appendcomposenodes).
 *        - This method is only applicable to special effects that contain the three parameters mentioned above. For effects that do not have the intensity parameter, such as stickers, the method does not have any effect.
 * @list VeLiveVideoEffectManager
 * @order 82
 * @param node The path to the special effects resource.
 * @param key The key of the resource.
 * @param intensity The intensity of the effect. The value range is [0.0, 1.0]
 * @return  <br>
 *      - `0`: Success.
 *      - `-1`: Failure.
 */
- (int)updateComposerNodeIntensity:(NSString *)node nodeKey:(NSString *)key intensity:(float)intensity;

/**
 * @locale zh
 * @type api
 * @brief 设置颜色滤镜。
 * @notes <br/>
 *        请在调用 [setEnable:](#VeLiveVideoEffectManager-setenable) 开启视频特效后，调用该方法。
 * @list VeLiveVideoEffectManager
 * @order 11
 * @param path 滤镜资源包绝对路径。
 * @return <br>
 *     - `0`：调用成功；
 *     - `-1`：调用失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the color filter.
 * @notes <br/>
 *        Call this method after calling [setEnable:](#VeLiveVideoEffectManager-setenable).
 * @list VeLiveVideoEffectManager
 * @order 83
 * @param path The absolute path to the filter resource.
 * @return  <br>
 *      - `0`: Success.
 *      - `-1`: Failure.
 */
- (int)setFilter:(nullable NSString *)path;

/**
 * @locale zh
 * @type api
 * @brief 设置已启用的颜色滤镜强度。
 * @notes <br/>
 *        请在调用 [setFilter:](#VeLiveVideoEffectManager-setfilter) 设置颜色滤镜后调用。
 * @list VeLiveVideoEffectManager
 * @order 12
 * @param intensity 滤镜强度，取值范围为 [0.0,1.0]。
 * @return <br>
 *     - `0`：调用成功；
 *     - `-1`：调用失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the intensity of the color filter.
 * @param intensity The intensity. The value range is [0.0, 1.0].
 * @notes <br/>
 *        Call this method after calling [setFilter:](#VeLiveVideoEffectManager-setfilter).
 * @list VeLiveVideoEffectManager
 * @order 84
 * @return  <br>
 *      - `0`: Success.
 *      - `-1`: Failure.
 */
- (int)updateFilterIntensity:(float)intensity;

/**
 * @locale zh
 * @type api
 * @brief 设置贴纸特效。
 * @notes <br/>
 *        请在调用 [setEnable:](#VeLiveVideoEffectManager-setenable) 开启视频特效后，调用该方法。
 * @list VeLiveVideoEffectManager
 * @order 10
 * @param path 贴纸素材包的绝对路径。
 * @return <br>
 *     - `0`：调用成功；
 *     - `-1`：调用失败。
 */
/**
 * @locale en
 * @type api
 * @brief Sets the sticker.
 * @param path The absolute path to the sticker resource.
 * @notes <br/>
 *        Call this method after calling [setEnable:](#VeLiveVideoEffectManager-setenable).
 * @list VeLiveVideoEffectManager
 * @order 85
 * @return  <br>
 *      - `0`: Success.
 *      - `-1`: Failure.
 */
- (int)setSticker:(nullable NSString *)path;

/**
 * @locale zh
 * @type api
 * @brief 智能美化特效（简称 CV）高级接口。
 * @notes <br/>
 *        请在调用 [setEnable:](#VeLiveVideoEffectManager-setenable) 开启视频特效后，调用该方法，不要在主线程中频繁执行同步操作。
 * @list VeLiveVideoEffectManager
 * @param callback 回调 CV 的 handle。
 * @param isGLThread 是否在 GL 线程回调 callback。
 * @param isAsync 是否同步执行 callback。
 */
/**
 * @locale en
 * @type api
 * @brief Advanced settings for special effects.
 * @notes <br/>
 *        Call the method after calling [setEnable:](#VeLiveVideoEffectManager-setenable). Do not perform frequent synchronization operations in the main thread.
 * @list VeLiveVideoEffectManager
 * @param callback A callback function that takes a handle as an argument.
 * @param isGLThread Whether the callback is called in the GL thread.
 * @param isAsync Whether the callback is executed synchronously.
 */
- (void)setAdvancedFeature:(void (^)(void *handle))callback isGLThread:(BOOL)isGLThread isAsync:(BOOL)isAsync;
@end

NS_ASSUME_NONNULL_END
