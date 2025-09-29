//
//  TVLManager+VR.h
//  TTVideoLive
//
//  Created by chenzhaojie on 2021/11/8.
//

#import "TVLManager.h"

typedef void(^TVLHeadPoseUpdateBlock)(float quatX, float quatY, float quatZ, float quatW, float posX, float posY, float posZ);

NS_ASSUME_NONNULL_BEGIN

@interface TVLManager (VR)

/**
 Enable head tracking or not, when enabled, the camera will auto rotate. Default is YES.
 */
@property (nonatomic, assign, getter=isHeadTrackingEnabled) BOOL headTrackingEnabled;

/**
 Enable VR mode or not. Default is NO.
 */
@property (nonatomic, assign, getter=isVRModeEnabled) BOOL VRModeEnabled;

/**
 The scopic type of VR view, which could be monoscopic or stereoscopic. Default is TVLVRScopicTypeUnknown.
 */
@property (nonatomic, assign) TVLVRScopicType scopicType;

/**
 Zoom in or out. Should greater than 0. Value grater than 1.0 means zoom in, and less than 1.0 means zoom out. Default is 1.0.
 */
@property (nonatomic, assign) float zoom;

/**
 Block to handle head pose update.
 */
@property (nonatomic, copy) TVLHeadPoseUpdateBlock headPoseUpdateBlock;

/**
 Pitch offset of space in radians. Axis positive direction is right, in right-hand system. Default is 0.
 */
@property (nonatomic, assign) float spaceOrientationPitch;

/**
 Use playerViewScaleMode property or not in VR mode.
 Default is YES, which means playerViewScaleMode property won't take effect in VR mode, and TVLViewScalingModeFill would be applied.
 */
@property (nonatomic, assign) BOOL shouldUseDefaultScaleModeForVR;

/**
 Field of view for longer side in radians, and limited from 10 degrees to 160 degrees. Default is π/2 radians.
 */
@property (nonatomic, assign) CGFloat longerSideFOVInRadians;

/**
 Sensitivity of gyro, higher value means higher sensitivity. Gyro data won't update if it is 0. Default is 0.3.
 */
@property (nonatomic, assign) CGFloat gyroSensitivity;

/**
 Required interface orientation. Detected interface orientation internal will be ignored if this property were set.
 */
@property (nonatomic, assign) UIInterfaceOrientation requiredInterfaceOrientation;

/**
 Angle is in radians measure.
 */
- (void)rotateWithPitch:(CGFloat)pitch andYaw:(CGFloat)yaw andRoll:(CGFloat)roll;

/**
 Reset the space orientation.
 */
- (void)recenter;

/**
 Call this method to update back sticker. Imput a null object will remove current back sticker.
 */
- (void)updateBackStickerWithImage:(nullable UIImage *)image coverAreaDegrees:(CGFloat)coverAreaDegrees;

@end

NS_ASSUME_NONNULL_END
