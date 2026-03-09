//
//  BDExternFileReader.h
//  BDFileUploader
//
//  Created by 申明明1 on 2020/9/14.
//  Copyright © 2020 申明明1. All rights reserved.
//

#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, BDExternFileReaderKey){
    BDExternFileReaderKeyFileSize,
    BDExternFileReaderKeyHeaderSize,
    BDExternFileReaderKeyFileOffset,
};

typedef NS_ENUM(NSInteger, BDExternFileReaderErrorCode){
    BDExternFileReaderErrorCodeCancel = -2,
    BDExternFileReaderErrorCodeError = -1,
};

NS_ASSUME_NONNULL_BEGIN

@protocol BDExternFileReaderInterface <NSObject>

/// 打开要读取的文件
- (int)open;

/// 关闭要读取的文件
- (void)close;

/// 获取所需要的文件信息
/// @param key 所需要的文件信息的key
- (int64_t)getValueByKey:(BDExternFileReaderKey)key;

/// 从文件中读取数据
/// @param minSize 期望读取到的最小数据大小
/// @param maxSize 期望读取到的最大数据大小
/// @param error 如果合成或者读取数据出错，则返回code为BDExternFileReaderErrorCodeError，如果用户取消上传则code为BDExternFileReaderErrorCodeCancel
/// 返回值：读取到的数据。返回的数据大小不能够超过maxSize
/// 注意：如果合成出错，则返回null,如果读取到文件末尾了，则返回的NSData的长度置为0.那么SDK将会开始读取文件头。
-(nullable NSData *)readOffset:(int64_t)offset minSize:(int)minSize maxSize:(int)maxSize error:(NSError **)error;

/// 打开要读取的文件
@optional
- (int)open:(int)index;

/// 关闭要读取的文件
@optional
- (void)close:(int)index;

/// 获取所需要的文件信息
/// @param key 所需要的文件信息的key
/// @param index 批量视频的索引
@optional
- (int64_t)getValueByKey:(BDExternFileReaderKey)key index:(int)index;

/// 从文件中读取数据
/// @param minSize 期望读取到的最小数据大小
/// @param maxSize 期望读取到的最大数据大小
/// @param error 如果合成或者读取数据出错，则返回code为BDExternFileReaderErrorCodeError，如果用户取消上传则code为BDExternFileReaderErrorCodeCancel
/// @param index 批量视频的索引
/// 返回值：读取到的数据。返回的数据大小不能够超过maxSize
/// 注意：如果合成出错，则返回null,如果读取到文件末尾了，则返回的NSData的长度置为0.那么SDK将会开始读取文件头。
@optional
-(nullable NSData *)readOffset:(int64_t)offset minSize:(int)minSize maxSize:(int)maxSize error:(NSError **)error index:(int)index;
@end

NS_ASSUME_NONNULL_END
