/*
 * Copyright 2020 @bytedance
 *  Created on: Seq 05, 2020
 */

#pragma once

#include "lite_rts_play_engine_define.h"
#include "lite_rts_play_meta.h"

namespace byterts {

class IRTSPlayEngineObserver {
 public:
    virtual void OnEventNotify(RTSPlayEngineEvent event, void* biz_data) = 0;

    virtual void OnErrorNotify(RTSPlayEngineError error, void* biz_data) = 0;

    virtual void OnAudioFrame(const RTSAudioFrame& aframe) = 0;

    virtual void OnVideoFrame(const RTSVideoFrame& vframe) = 0;

    virtual void OnRtpPacket(const RTSRtpPacket& rtp_packet) = 0;

    virtual void OnRtcpAppMsg(const uint8_t* data, int len, uint8_t type, uint16_t report_id) = 0;

    virtual void OnLogPrint(RTSPlayEngineLogLevel level, const char* content, void* biz_data) = 0;

    virtual void OnTracePrint(
            RTSPlayEngineTraceLevel level, const char* trace_tag, const char* content, void* biz_data) = 0;

    virtual ~IRTSPlayEngineObserver() = default;
};

class IRTSAudioDecoderController {
public:
    // sync with audio jitter buffer node
    virtual uint32_t getSyncBufferSize() = 0;
    virtual uint32_t getSyncBufferEndTimestamp() = 0;
    virtual uint32_t getLastStretchSamples() = 0;
    virtual uint32_t getLastDecodeLength() = 0;
    virtual uint32_t getGenerateNoiseSamples() = 0;
    virtual uint32_t getJbMaxDelay() = 0;
public:
    // implemented in player decoder
    virtual void onStreamData(std::vector<RTSAudioFrame>& aframes, uint32_t rtpTimestamp, RTSAudioDecodeOperations op) = 0;
};

class IRTSVideoDecoderController {
public:
    virtual bool shouldDecoderFrame(int currentDecoderCacheFrames) = 0;
    virtual void getAverageDecodeDelay(int& cache_frames, int& average_decoder_delay) = 0;
    virtual void onStreamData(uint8_t* data, size_t data_len, RTSVideoStreamMeta* metaInfo) = 0;
    virtual ~IRTSVideoDecoderController() = default;
};

class IRTSPlayAudioEngine {
public:
    virtual int32_t Init(const int fs, const int num_channels) = 0;

    virtual int32_t UnInit() = 0;
    // each decoded audio frame should put samples into history, in case of PLC
    virtual int32_t AddPcmBufferToHistory(const int16_t* input, const int32_t input_length) = 0;
    // obtain PLC samples according to history on your own need
    virtual int32_t GetConcealmentSamples(int16_t* output, const int32_t required_length) = 0;
    // set apa max shrink scale
    virtual int32_t SetMaxShrinkChangeScale(const int32_t scale) = 0;
    // set apa max expand scale
    virtual int32_t SetMaxExpandChangeScale(const int32_t scale) = 0;
    // adaptive playback for audio algorithm (audio stretch)
    virtual int32_t StretchProcess(const int16_t* in, const int32_t in_samples, RTSAudioDecodeOperations opertion,
                                   int16_t* out, int32_t* out_samples, int32_t* last_changed_samples) = 0;
};

BYTE_RTS_EXPORT IRTSPlayAudioEngine* CreateRtsPlayAudioEngine();

BYTE_RTS_EXPORT void DestroyRtsPlayAudioEngine(IRTSPlayAudioEngine* engine);

class IRTSPlayEngine {
 public:

     virtual int32_t Init(IRTSPlayEngineObserver* observer, RTSPlayEngineConfigure config) = 0;

     virtual int32_t UnInit() = 0;

     virtual int32_t Prepare() = 0;

     virtual int32_t Start() = 0;

     virtual int32_t Stop(RTSStopReason reason) = 0;

     virtual bool IsPlaying() = 0;

     virtual const char* GetSdkVersion() const = 0;

     virtual int32_t SetParameter(const char* params) = 0;

     virtual bool SetConnectRetryCount(int count, int interval) = 0;

     virtual int32_t GetStatsReport(RTSPlayEngineStats* rts_stats) = 0;

     virtual int32_t GetTracePrint(RTSTraceType trace_type, RTSPlayEngineTrace* rts_trace) = 0;

     virtual int32_t GetPlayingBufferCacheInfo(RTSPlayEngineStats* jitter_buffer_stats) = 0;
    
    virtual int32_t GetStartPlayStats(RTSStartPlayRtpRecvStats *out_stats) = 0;

     virtual bool SetAudioVolume(int32_t volume) = 0;

     virtual void SetAudioDecodeController(IRTSAudioDecoderController* controller) = 0;

     virtual void SetVideoDecodeContoller(IRTSVideoDecoderController* controller) = 0;

     virtual int RTMSendCustomAppRtcp(uint8_t* msg, const uint16_t msg_len, const uint8_t msg_type, const uint16_t id) = 0;

     virtual void SetAudioMute(bool mute) = 0;

     virtual ~IRTSPlayEngine() = default;
};

BYTE_RTS_EXPORT IRTSPlayEngine* CreateRtsPlayEngine(const char* app_id);
BYTE_RTS_EXPORT void DestroyRtsPlayEngine(IRTSPlayEngine* engine);
} /* namespace byterts */
