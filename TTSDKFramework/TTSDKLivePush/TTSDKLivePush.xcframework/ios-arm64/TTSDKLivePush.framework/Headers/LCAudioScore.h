//
//  LCAudioScore.h
//  AFgzipRequestSerializer
//
//  Created by bytedance on 2020/5/22.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface LCAudioScoreMidiDrawingData : NSObject

@property(nonatomic, assign) int pitch;
@property(nonatomic, assign) int32_t start;
@property(nonatomic, assign) int32_t duration;

@end

@interface LCAudioScoreRealtimeInfo : NSObject

@property(nonatomic, assign) double sentenceScore;   // Score of the last sentence (0~100)
@property(nonatomic, assign) double songScore;       // Score till the current song position (0~100)
@property(nonatomic, assign) double userPitch;       // MIDI pitch value of the detected Vocal (-1, 0.0~127.0)
@property(nonatomic, assign) int userNote;           // MIDI Note value of the detected Vocal (-1, 0~127)
@property(nonatomic, assign) int userCent;           // MIDI Note Cent of the detected Vocal (-50~+50)
@property(nonatomic, assign) int userOctave;         // Octave offset of the detected Vocal (-9, +9)
@property(nonatomic, assign) double userFrequency;   // Frequency of the detected Vocal (-1, 0.0~127.0)
@property(nonatomic, assign) double refPitch;        // MIDI pitch value of the Reference MIDI (-1, 0.0~127.0)
@property(nonatomic, assign) int refNote;            // MIDI Note value of the Reference MIDI (-1, 0~127)
@property(nonatomic, assign) int refCent;            // MIDI Note Cent of the Reference MIDI (-50~+50)
@property(nonatomic, assign) double refFrequency;    // Frequency of the Reference MIDI (-1, 0.0~127.0)
@property(nonatomic, assign) int sentenceIndex;      // 0-Based Sentence-Index to identify the sentenceScore referring to.
@property(nonatomic, assign) double timeMilliseconds; // timestamp of current userPitch, from the beginning of the song.

@end

@interface LCAudioScore : NSObject

- (instancetype)initWithMidiFileName:(const char *)midiFileName lyricFileName:(const char *)lyricFileName;

- (void)startScore;

- (void)stopScore;

- (NSArray<LCAudioScoreMidiDrawingData*> *)getMidiDrawingData;

- (void)setTranspose:(int)transpose;

- (void)setSongScore:(double)score;

- (void)seek:(double)newPosInSec;

- (LCAudioScoreRealtimeInfo *)getRealtimeInfo;

@end

NS_ASSUME_NONNULL_END
