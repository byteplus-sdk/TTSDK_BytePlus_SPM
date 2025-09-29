/*
 * Copyright 2020 @bytedance
 */

#ifndef BYTERTS_LITE_RTS_PLAY_META_H
#define BYTERTS_LITE_RTS_PLAY_META_H
#include <list>
#include <vector>
#include <stdint.h>
#include <memory>
namespace byterts {

enum class RTSAudioCodecStandard : uint8_t {
    kOPUS = 0,
    kAAC = 1,
    kUnknown = 5,
};

//enum class RTSAudioAACAot : int8_t {
//    kAOT_NONE = -1,
//    kAOT_AAC_LC = 2,    // Low Complexity object
//    kAOT_SBR = 5,
//    kAOT_PS = 29,       // PS, Parametric Stereo (includes SBR)
//};

//enum class RTSAudioAACTransType : int8_t {
//    kAudioTTRAW = 0,          // raw type
//    kAudioTTADTS = 1,         // adts type
//    kAudioTTADIF = 2,         // adif type
//    kAudioTTLATM_MCP1 = 3,    // latm_mcp1 type
//    kAudioTTLATM_MCP0 = 4,    // latm_mcp0 type
//    kAudioTTInvalid           // invalid type
//};

enum class RTSAudioDecodeOperations : int8_t {
    kNormal = 0,
    kExpand,
    kAccelerate,
    kPreemptiveExpand,
    kCodecInternalCng,
    kUndefined = -1
};

//struct RTSAudioStreamMeta {
//    uint32_t rtp_timestamp;
//    int64_t pts;
//    int32_t channels;
//    int32_t samples_per_sec;
//    RTSAudioAACTransType aac_trans_type;
//    RTSAudioAACAot aac_aot; //aac codec specific (kRXAOT_NONE/kRXAOT_AAC_LC/)
//    RTSAudioCodecStandard codec_standard; // aac by default
//};

enum class RTSVideoCodecStandard : uint8_t {
    kH264 = 0,
    kBYTEVC1 = 1,
    kBYTEVC2 = 2,
    kUnknown = 3,
    kVP8 = 4,
    kVP9 = 5,
    kBYTEVC1SCC = 6,
};

enum class RTSPictureType {
    kUnknow = 0,
    kIntra = 1,
    kPredicted = 2,
    kBiPredicted = 3,
    kEmpty = 4,
    kLtrRecovery = 5,  // a frame that reference a long-term-reference-frame
};

struct RTSVideoSeiData {
    std::list<std::pair<int, std::shared_ptr<std::vector<uint8_t>>>> sei_data_list;
    std::shared_ptr<std::vector<uint8_t>> internal_sei_data;
    std::list<std::shared_ptr<std::vector<uint8_t>>> external_sei_data;
};

enum class RTSColorSpace : uint32_t {
    // unknown color space, it may be assumed as kYCbCrBT601LimitedRange if the color space cannot be
    // retrived
    // from the managed memory.
    kUnknown = 0,

    // BT.601 with limited range[16-235], available only if the frame is YUV format
    kYCbCrBT601LimitedRange,

    // BT.601 with full range[0-255], available only if the frame is YUV format
    kYCbCrBT601FullRange,

    // BT.709 with limited range[16-235], available only if the frame is YUV format
    kYCbCrBT709LimitedRange,

    // BT.709 with full range[0-255], available only if the frame is YUV format
    kYCbCrBT709FullRange,
};

enum RTSVideoRotation : uint32_t {
    kRXVideoRotation_0 = 0,
    kRXVideoRotation_90 = 90,
    kRXVideoRotation_180 = 180,
    kRXVideoRotation_270 = 270
};

enum RTSStreamType : uint8_t {
    RTSStreamTypeAnnexb = 0,
    RTSStreamTypeAVCC = 1,
};

struct RTSVideoStreamMeta {
    int width;
    int height;
    int64_t pts = -1;
    int64_t dts = -1;
    RTSVideoCodecStandard codec_standard;
    RTSVideoSeiData sei_info;
    RTSPictureType picture_type;
    RTSVideoRotation rotation;
    RTSColorSpace color_space;
    RTSStreamType stream_type;
};

struct RTSMediaFormatMeta {
     struct RTSAudioFormatMeta {
         RTSAudioCodecStandard codec_standard;
         int32_t channels;
         int32_t samples_per_sec;
     };
     struct RTSVideoFormatMeta {
         RTSVideoCodecStandard codec_standard;
         int width;
         int height;
         char extradata[512]; // vps+sps+pps
         int extradata_len;
     };
     std::vector<std::shared_ptr<RTSAudioFormatMeta>> audio_fmt_meta_list;
     std::vector<std::shared_ptr<RTSVideoFormatMeta>> video_fmt_meta_list;
};

}
#endif //BYTERTS_LITE_RTS_PLAY_META_H
