//
//  TTVideoEngineFpsDownloadTask.h
//  TTSDK
//
//  Created by THK on 8/27/25.
//

#import <Foundation/Foundation.h>
#import "TTVideoEngine.h"
#import "TTVideoEngineDownloader.h"

@class TTVideoEngineFpsDownloadTask;

@protocol TTVideoEngineFpsDownloadTaskDelegate <NSObject>

// 0.0 ~ 1.0
- (void)videoEngineFpsDownloadTask:(nullable TTVideoEngineFpsDownloadTask *)FpsDownloadTask
				  downloadProgress:(double)downloadProgress;

- (void)videoEngineFpsDownloadTask:(nullable TTVideoEngineFpsDownloadTask *)FpsDownloadTask
						 didFinish:(nullable NSURL *)localURL error:(nullable NSError *)error;

@end


@interface TTVideoEngineFpsDownloadTask : NSObject

@property (nonatomic, readonly, nullable) NSString *videoId;
@property (nonatomic, readonly, nullable) NSString *resolutionString;

@property(nonatomic, nullable, weak) id<TTVideoEngineFpsDownloadTaskDelegate> delegate;
@property(nonatomic, assign) TTVideoEngineDownloadState state;

- (nonnull instancetype)initWithVideoId:(nonnull NSString *)videoId
						  playAuthToken:(nonnull NSString *)playAuthToken
						fpsLicenseToken:(nonnull NSString *)fpsLicenseToken
					 fpsCertificateData:(nonnull NSData *)fpsCertificateData
							 resolution:(TTVideoEngineResolutionType)resolution;

- (void)resume;
- (void)pause;
- (void)cancel;

@end
