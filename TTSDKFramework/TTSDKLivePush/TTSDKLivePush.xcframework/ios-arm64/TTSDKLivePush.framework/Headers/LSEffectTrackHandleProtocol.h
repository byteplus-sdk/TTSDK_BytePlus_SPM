//
//  LSEffectTrackHandleProtocol.h
//  Pods
//
//  Created by zhengyaheng on 2023/6/30.
//

extern BOOL disableEffectTrackBugfix;

@protocol LSEffectTrackHandleProtocol <NSObject>

/**
 *  该 handle 对应的 index 索引，与 framebuffer 和 preview 共用，由 livecore 内部分配
 */
@property (nonatomic, assign, readonly) int trackIndex;

/**
 *  直播中特效预览：是否启动特效预览功能
 *
 *  @param enable YES 启用 /  NO 关闭
 *
 *  @return effect 内部的返回值
 */
- (int)setHandleEnable:(BOOL)enable;

/**
 *  直播中特效预览：加载具体特效内容，只针对传入的生效，所以想要生效的 美颜/滤镜/道具 全都加到 paths 里
 *
 *  @param paths 需要加载的特效文件沙盒路径列表
 *  @param ids 需要加载的特效文件 id 列表
 *  @param count 加载资源的个数
 *  @param config 加载资源的额外配置，比如强度信息等
 *
 *  @return effect 内部的返回值
 */
- (int)setStickerPaths:(NSArray<NSString *> *)paths ids:(NSArray<NSNumber *> *)ids count:(int)count config:(NSString *)config;

/**
 *  直播中特效预览：美颜/滤镜 的强度配置
 *
 *  @param path    需要更改的特效路径
 *  @param key      更改的参数名
 *  @param value 更改的参数值
 *
 *  @return effect 内部的返回值
 */
- (int)setStickerIntensity:(NSString *)path key:(NSString *)key value:(float)value;

@end
