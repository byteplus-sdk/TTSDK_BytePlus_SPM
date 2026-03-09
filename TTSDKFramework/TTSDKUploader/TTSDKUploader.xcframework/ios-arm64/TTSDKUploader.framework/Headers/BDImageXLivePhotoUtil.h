//
//  BDImageXLivePhotoUtil.h
//  BDFileUploader
//
//  Created by sjc on 31.1.23.
//  Copyright © 2023 VolcEngine. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <Photos/Photos.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, BDUploadImageXLivePhotoError) {
    BDUploadImageXLivePhotoErrorInvalidSource = -99,
    BDUploadImageXLivePhotoErrorCopyFailed,
    BDUploadImageXLivePhotoErrorPackageFailed,
};

/// - error: nonnull if error occured.
/// - path: The output archived file
/// - isCopyCompleted: When the outputfile has been full copied, please set <code>*isCopyCompleted = YES</code>
typedef void(^BDImageXLivePhotoArchiveCompletionHandler)(NSError * _Nullable error, NSString * _Nullable path, BOOL * isCopyCompleted);

@interface BDImageXLivePhotoUtil : NSObject

/// Should fetch data from iCloud or not, default value is YES
@property (nonatomic, assign, getter=isNetworkAccessAllowed) BOOL networkAccessAllowed;

// default value is 5.0
@property (nonatomic, assign) NSTimeInterval deleteAfterSeconds;

/// Default value is .livp
@property  (nonatomic, copy) NSString *suffix;

/// Archive a PHLivePhoto object into .livp file.
/// - Parameters:
///   - livp: The livephoto object.
///   - tile: The image file title
///   - completion: completion callback.
/// @Note: You must copy the result file to your path, the result file will be deleted after completion invoked.
- (void)archiveLivePhoto:(PHLivePhoto *)livp
                   title:(NSString *)title
              completion:(BDImageXLivePhotoArchiveCompletionHandler)completion API_AVAILABLE(ios(9.1));

/// Archive one image file and one video file into .livp file.
/// - Parameters:
///   - imageUrl: The image file path
///   - videoUrl: The video file path
///   - tile: The image file title
///   - completion: completion callback
/// @Note: You must copy the result file to your path, the result file will be deleted after completion invoked.
- (void)archiveImage:(NSString *)image
               video:(NSString *)video
           fileTitle:(NSString *_Nullable)title
          completion:(BDImageXLivePhotoArchiveCompletionHandler)completion;

@end



NS_ASSUME_NONNULL_END
