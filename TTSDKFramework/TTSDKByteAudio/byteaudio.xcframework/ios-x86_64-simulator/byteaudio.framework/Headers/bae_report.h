/**
 * @brief information defines for audio report
 * @file  bae_report.h
 */
#pragma once

#ifdef WIN32
#define BYTEAUDIO_API __declspec(dllexport)
#else
#define BYTEAUDIO_API __attribute__((__visibility__("default")))
#endif

#include <stdint.h>
namespace bae {
const unsigned int MAX_REPORT_STRING_SIZE = 128;
/**
 * @brief audio engine capture metrics <br>
 *        including capture device, pre process
 */
struct ByteAudioEngineInputReport {
    //
    
    //

    /**
     * @brief current capture device layer. ex kAndroidJavaAudio
     */
    char audio_layer[MAX_REPORT_STRING_SIZE] = {0};

    /**
     * @brief current capture device hardware sample rate
     */
    uint32_t record_sample_rate = 0;

    /**
     * @brief current capture device hardware channels
     */
    uint32_t record_channels = 0;

    /**
     * @brief raw capture data left channel db level <br>
     *        range: [0, 127]
     */
    double record_level = 127.0;

    /**
     * @brief raw capture data right channel db level <br>
     *        range: [0, 127]
     */
    double record_level_right = 127.0;

    /**
     * @brief raw capture data linear level <br>
     *        range: [0, 32767]
     */
    double record_level_full_range = 0.0;

    /**
     * @brief raw capture data energy
     */
    double record_total_energy = 0.0;

    /**
     * @brief raw capture data duration
     */
    double record_total_duration = 0.0;

    /**
     * @brief capture device hardware volume <br>
     *        range: [0, 100] <br>
     * @note  affected on mac 、windows and linux, -1 means invalid
     */
    int mic_volume = -1;

    /**
     * @brief capture device hardware mute <br>
     * @note  affected on mac and windows
     */
    bool mic_mute = false;

    /**
     * @brief raw capture data smooth db level <br>
     *        range: [0, 127]
     */
    int32_t record_smooth_audio_level = 0;

    /**
     * @brief current device mode <br>
     *        ex. Android: AudioManager mode; iOS:AVAudioSesssion mode; Win: whether is DMO; Mac: null
     */
    char audio_device_mode[MAX_REPORT_STRING_SIZE] = {0};

    /**
     * @brief current audio route <br>
     *        ex. kByteAudioRoutingHeadset
     * @note  affected on iOS and Android
     */
    char audio_router[MAX_REPORT_STRING_SIZE] = {0};

    /**
     * @brief record frame rate (per second)
     */
    double record_frame_rate = 0.0;

    /**
     * @brief record pts in ms
     */
    int64_t record_pts_ms = 0;

    /**
     * @brief record digital gain <br>
     *        range: [0, 4]
     */
    float record_volume = 0.f;

    /**
     * @brief capture device is working
     * @note  internal source means real device state, external source means push state
     */
    bool is_record_started = false;

    /**
     * @brief ear monitor delay in millis seconds
     */
    int64_t earmonitor_delay_ms = -1;

    /**
     * @brief hw ear monitor is enabled
     */
    bool hw_ear_monitor_enable = false;

    //
    
    //

    /**
     * @brief aec scene <br>
     *        0 - single aec default <br>
     *        1 - music + speech double aec <br>
     *        2 - hook + playout double aec
     */
    int prep_aec_scene = 0;
    bool prep_front_aec_enable = false;

    /**
     * @brief front aec mode <br>
     *        0 - kRXAudioAecModeAec <br>
     *        1 - kRXAudioAecModeAecm <br>
     *        2 - kRXAudioAecModeAecS <br>
     *        3 - kRXAudioAecModeAecX <br>
     *        4 - kRXAudioAecModeAecH <br>
     *        5 - kBVAudioAecModeAecPro <br>
     *        6 - kBVAecTypeByteAec <br>
     *        7 - kBVAecTypeByteAecRes <br>
     *        8 - kRXAudioAecModeAecLive
     */
    int prep_front_aec_mode = 2;

    /**
     * @brief  front aec level <br>
     *         0 - kRXAudioAecLevelLow <br>
     *         1 - kRXAudioAecLevelModerate <br>
     *         2 - kRXAudioAecLevelHigh <br>
     *         3 - kRXAudioAecLevelVeryHigh <br>
     *         4 - kRXAudioAecLevelHighest
     *        10 - kRAudioAecLevelNnres
     *        11 - kRAudioAecLevelNnresHigh
     */
    int prep_front_aec_level = 0;
    int prep_front_aec_delay_ms = 0;
    bool prep_aec_enable = false;

    /**
     * @brief aec mode <br>
     *        0 - kRXAudioAecModeAec <br>
     *        1 - kRXAudioAecModeAecm <br>
     *        2 - kRXAudioAecModeAecS <br>
     *        3 - kRXAudioAecModeAecX <br>
     *        4 - kRXAudioAecModeAecH <br>
     *        5 - kBVAudioAecModeAecPro <br>
     *        6 - kBVAecTypeByteAec <br>
     *        7 - kBVAecTypeByteAecRes <br>
     *        8 - kRXAudioAecModeAecLive
     */
    uint32_t prep_aec_mode = 2;

    /**
     * @brief  aec level <br>
     *         0 - kRXAudioAecLevelLow <br>
     *         1 - kRXAudioAecLevelModerate <br>
     *         2 - kRXAudioAecLevelHigh <br>
     *         3 - kRXAudioAecLevelVeryHigh <br>
     *         4 - kRXAudioAecLevelHighest
     *        10 - kRAudioAecLevelNnres
     *        11 - kRAudioAecLevelNnresHigh
     */
    uint32_t prep_aec_level = 0;
    bool prep_ans_enable = false;

    /**
     * @brief ans mode <br>
     *        0 - kRXAudioAnsModeWebrtc <br>
     *        1 - kRXAudioAnsModeRnn <br>
     *        2 - kRXAudioAnsModeNSX <br>
     *        3 - kRXAudioAnsModeAnsLive
     */
    uint32_t prep_ans_mode = 2;

    /**
     * @brief  ans level <br>
     *         0 - kRXAudioAnsLevelLow <br>
     *         1 - kRXAudioAnsLevelModerate <br>
     *         2 - kRXAudioAnsLevelHigh <br>
     *         3 - kRXAudioAnsLevelVeryHigh
     */
    uint32_t prep_ans_level = 0;
    float prep_denoise_db = 0;
    bool prep_agc_enable = false;

    /**
     * @brief agc mode <br>
     *        0 - kRXAudioAgcModeAGCX <br>
     *        1 - kRXAudioAgcModeWebrtc <br>
     *        2 - kRXAudioAgcModeAgcLive
     */
    uint32_t prep_agc_mode = 0;
    float prep_agc_gain_db = 0;
    bool loudnorm_enable = false;
    double prep_echo_return_loss = 0.0;
    double prep_echo_return_loss_enhancement = 0.0;
    int32_t prep_echo_delay_ms = 0;
    int32_t prep_echo_delay_median_ms = 0;
    int32_t prep_echo_delay_standard_deviation_ms = 0;
    float prep_residual_echo_likelihood = 0;
    float prep_residual_echo_likelihood_max = 0;
    double prep_nonlinear_process_suppression = 0.0;

    //
    
    //
    int32_t prep_sample_rate = 0;
    int32_t prep_channel_number = 0;

    //
    
    //
    bool prep_vad_enable = false;
    bool prep_vad_enable_process = false;
    int prep_vad_level = 0;
    double prep_vad_process_rate = 0;
    double prep_vad_process_power_rate = 0;

    //
    
    //
    double prep_front_filter_rtf = 0.0;
    double prep_aec_rtf = 0.0;
    double prep_ans_rtf = 0.0;
    double prep_agc_rtf = 0.0;
    double prep_vad_rtf = 0.0;
    double vocal_loudnorm_rtf = 0.0;
    double prep_back_filter_rtf = 0.0;

    
    double prep_audio_scene_rtf = 0.0;
    bool music_scene_switched = false;
    int audio_music_scene = -1;
    
    int audio_embedding_model_state = 0;
    int audio_music_model_state = 0;

    //
    
    //
    int sami_ns_model_state = 0;

    //
    
    //
    int nnres_model_state = 0;
    float nnres_gain_mean = 1.5;


    //
    
    //
    int select_mic = -1;
    int select_mic_input_level = 0;
    int select_mic_output_level = 0;
    int aec_channel_mode = 1;

    //
    
    //
    int prep_front_filter_input_level = 0;
    int prep_front_filter_output_level = 0;
    int prep_aec_input_level = 0;
    int prep_aec_output_level = 0;
    double prep_aec_output_full_range = .0f;
    int prep_ans_output_level = 0;
    int prep_agc_output_level = 0;
    int vocal_loudnorm_input_level = 0;
    int vocal_loudnorm_output_level = 0;
    int prep_back_filter_input_level = 0;
    int prep_back_filter_output_level = 0;
    int prep_mic_noise_level = 0;
    int prep_mic_noise_level_ns = 0;
    int prep_mic_speech_level = 0;
    int prep_mic_snr = 0;

    //
    
    //
    uint32_t prep_aagc_volume = 0;
    uint32_t prep_rnnoise_level = 0;
    uint32_t prep_mic_ns_gradde = false;
    int32_t prep_declipper_count = 0;
    int32_t prep_declipper_time = 0;
    bool prep_echo_check_enable = false;
    bool prep_mic_anr_enable = false;
    uint32_t prep_mic_ainr_type = 0;
    uint32_t prep_mic_ainr_status = 0;

    bool pitch_vad = false;
    int32_t prep_playback_level = 127;
    double prep_total_energy = 0.0;
    double prep_total_duration = 0.0;
    double prep_smooth_audio_level = 0.0;

    bool howl_detect_switch = false;
    uint32_t howl_detect_nums = 0;
    bool howl_suppress_switch = false;
    uint32_t howl_suppress_nums = 0;
    uint32_t howl_suppress_num_thres = 0;
    uint32_t mic_dagc_type = 0;
    uint32_t mic_aagc_type = 0;
    int32_t diagnose_delay = 0;
    int32_t aec_delay_change = 0;
    int32_t diagnose_delay_change = 0;
    int32_t delay_diff = 0;
    double nlp_db = 0;
	int32_t echo_delay_used = 0;
    int32_t ref_duration = 0;
    int32_t ref_miss_num = 0;
    int32_t aec_delay_estimate = 0;
    bool prep_aec_type_switch_enable = false;
    bool prep_aec_type_switched = false;
    bool virtual_boost_detected = false;
    int32_t virtual_boost_misjudge_num = 0;

    float prep_quality_score = 0;

    //
    
    //
    double sceen_input_volume = 0.0;
    double sceen_input_level_full_range = 0.0;
    double sceen_input_level = 0.0;
    double sceen_input_total_energy = 0.0;
    double sceen_input_total_duration = 0.0;
    bool is_screen_started = false;
    double screen_frame_rate = 0.0f;

    int prep_channel_select = -1;

    /**
     * @brief spectrum indication, array with size 257 (related to fft size in process)
     */
    float* capture_spectrum_indication = nullptr;

    /**
     * @brief vad indication <br>
     *        -1 - default <br>
     *        0 -  passive  <br>
     *        1 - active
     */
    int capture_vad_indication = -1;

    double divergent_filter_fraction = 0.0;
    
    float ear_monitor_filter_input_level = 0.0;
    float ear_monitor_filter_output_level = 0.0;
    float ear_monitor_filter_rtf = 0.0;
};

/**
 * @brief audio engine render metrics <br>
 *        including render device, post process
 */
struct ByteAudioEngineOutputReport {
    //
    
    //

    /**
     * @brief current render device layer. ex kAndroidJavaAudio
     */
    char audio_layer[MAX_REPORT_STRING_SIZE] = {0};

    /**
     * @brief current render device hardware sample rate
     */
    uint32_t play_sample_rate = 0;

    /**
     * @brief current render device hardware channels
     */
    uint32_t play_channels = 0;

    /**
     * @brief render digital gain <br>
     *        range: [0, 4]
     */
    float playback_volume = 0.0;

    /**
     * @brief aux data db level <br>
     *        range: [0, 127]
     */
    int aux_level = 0;

    /**
     * @brief aux data duration
     */

    double aux_duration = 0.0f;

    /**
     * @brief render data linear level <br>
     *        range: [0, 32767]
     */
    double play_level_full_range = 0.0;

    /**
     * @brief render left channel data db level <br>
     *        range: [0, 127]
     */
    double play_level = 127.0;

    /**
     * @brief render right channel data db level <br>
     *        range: [0, 127]
     */
    double play_level_right = 127.0;

    /**
     * @brief render data energy
     */
    double play_total_energy = 0.0;

    /**
     * @brief render data duration
     */
    double play_total_duration = 0.0;

    /**
     * @brief render device hardware volume <br>
     *        range: [0, 255] <br>
     * @note  affected on mac and windows, -1 means invalid
     */
    int speaker_sys_volume = -1;

    /**
     * @brief render device application volume <br>
     *        range: [0, 255] <br>
     * @note  affected on windows only, -1 means invalid
     */
    int speaker_app_volume = -1;

    /**
     * @brief render device hardware mute <br>
     * @note  affected on mac and windows
     */
    bool speaker_mute = false;

    /**
     * @brief render device is working
     * @note  internal source means real device state, external source means pull state
     */
    bool is_play_started = false;

    /**
     * @brief whether play device is system default device
     */
    bool is_system_default_play_device = true;

    /**
     * @brief playback frame rate (per second)
     */
    double play_frame_rate = 0.0;

    /**
     * @brief ear monitor delay in millis seconds
     */
    int64_t earmonitor_delay_ms = -1;

    //
    
    //
    bool post_enable_eq = false;
    bool post_enable_drc = false;
    uint32_t post_sample_rate = 0;
    uint32_t post_channel_num = 0;
    int post_play_gain = 100;

    double post_filter_rtf = 0.0;
    int post_filter_input_level = 0;
    int post_filter_output_level = 0;
    double premix_filter_rtf = 0;
    double premix_filter_input_level = 0;
    double premix_filter_output_level = 0;
    int headset_monitor_volume = 0;

    //
    
    //
    double ducking_rtf = 0.0;
    int ducking_aux_input_level = 0;
    int ducking_aux_output_level = 0;
    int ducking_speech_input_level = 0;
    int ducking_speech_output_level = 0;

    //
    
    //
    bool playback_post_enable = false;
    bool playback_downmix_enable = false;
    int playback_post_input_level = 0;
    int playback_post_output_level = 0;

    bool spatial_audio_external_model_available = true;
};

/**
 * @brief audio engine input stream encoding metrics
 */
struct ByteAudioInputStreamReport {
    //
    
    //
    char stream_name[MAX_REPORT_STRING_SIZE] = {0};
    uint32_t stream_id = 0;
    char stream_addr[MAX_REPORT_STRING_SIZE] = {0};
    int stream_state = 0;
    bool impact_device = true;

    //
    
    //
    char input_sink_addr[MAX_REPORT_STRING_SIZE] = {0};
    double input_sink_rtf = 0.0;
    double input_sink_frame_rate = 0.0;
    
    int64_t input_sink_pts_ms = 0;
    //
    
    //
    uint32_t mix_source = 0;
    uint32_t mix_out_sample_rate = 0;
    uint32_t mix_out_channels = 0;
    int mix_out_level = 0;

    //
    
    //
    bool smart_mix_enable = false;
    bool loudnorm_enable = false;

    //
    
    //
    bool local_capture_enabled = true;
    bool enc_input_mute = false;
    int enc_input_gain = 0;
    double enc_input_audio_level_full_range = 0.0;
    double enc_input_audio_level = 0;
    double enc_input_duration = 0;
    double enc_input_energy = 0.0;

    uint32_t enc_input_sample_rate = 0;
    uint32_t enc_input_channel_num = 0;

    char enc_codec_type[MAX_REPORT_STRING_SIZE] = {0};
    uint32_t enc_sample_rate = 0;
    uint32_t enc_channel_num = 0;
    uint32_t enc_frame_length = 0;
    uint32_t enc_target_bitrate = 0;
    uint32_t enc_dtx_count = 0;
    uint32_t enc_bitrate = 0;
    uint32_t enc_fec_offset = 0;
    uint32_t enc_aac_aot = 0;
    uint32_t enc_aac_transtype = 0;
    bool enc_aac_hw = false;

    double enc_rtf = 0.0;
    double enc_inband_fec_rate = 0.0;
    int enc_inband_fec_lossrate = 0;

    /**
     * @brief spectrum indication, array with size 257 (related to fft size in process)
     */
    float* encode_spectrum_indication = nullptr;

    /**
     * @brief vad indication <br> 
     *        -1 - default <br> 
     *        0 -  passive  <br>
     *        1 - active
     */
    int encode_vad_indication = -1;
};

/**
 * @brief audio engine output stream decoding metrics
 */
struct ByteAudioOutputStreamReport {
    //
    
    //
    char stream_name[MAX_REPORT_STRING_SIZE] = {0};
    uint32_t stream_id = 0;
    char stream_addr[MAX_REPORT_STRING_SIZE] = {0};
    int stream_state = 0;

    //
    
    //
    char output_sink_addr[MAX_REPORT_STRING_SIZE] = {0};
    double output_sink_rtf = 0.0;
    double output_sink_frame_rate = 0.0;

    //
    
    //
    uint32_t dec_muted = 0;
    bool dec_output_mute = false;
    double dec_output_gain = 0.0;
    double recv_audio_level_full_range = 0.0;
    double recv_audio_level = 0;
    double recv_audio_total_energy = 0.0f;
    double recv_audio_total_duration = 0.0f;
    int32_t recv_smooth_audio_level = 0;

    char dec_codec_type[MAX_REPORT_STRING_SIZE] = {0};
    uint32_t dec_sample_rate = 0;
    uint32_t dec_channels = 0;
    uint32_t dec_frame_length = 0;
    double dec_duration = 0;
    double decode_frame_rate = 0.0;
    uint32_t dec_samples_out = 0;

    float current_packet_loss_rate = 0.0f;

    float accelerate_rate = 0.0f;
    float preemptive_expand_rate = 0.0f;
    float expand_rate = 0.0f;
    float speech_expand_rate = 0.0f;

    uint64_t lated_packet_samples = 0;
    int32_t decoding_normal_count = 0;
    int32_t decoding_plc_count = 0;
    int32_t decoding_cng_count = 0;
    int32_t decoding_plc_cng_count = 0;
    int32_t decoding_inbandfec_count = 0;

    uint64_t concealed_samples = 0;
    uint64_t concealment_event = 0;
    uint64_t accelerate_samples = 0;
    uint64_t preemptive_samples = 0;
    
    uint32_t dec_dtx_count = 0;
    uint64_t stall_count_vc = 0;
    uint64_t stall_time_ms_vc = 0;
    uint64_t active_time_ms_vc = 0;
    uint64_t dtx_time_ms_vc = 0;
    int64_t e2e_delay_ms = 0;
    int32_t post_delay = 0;

    double decoding_rtf = 0.0;

    uint32_t nico_dec_1stream_cnt = 0;
    uint32_t nico_dec_2stream_cnt = 0;

    uint32_t dec_aac_aot = 0;
    uint32_t dec_aac_transtype = 0;
    bool dec_aac_hw = false;

    /**
     * @brief spectrum indication, array with size 257 (related to fft size in process)
     */
    float* receive_spectrum_indication = nullptr;

    /**
     * @brief vad indication <br>
     *        -1 - default <br>
     *        0 -  passive  <br>
     *        1 - active
     */
    int receive_vad_indication = -1;
};

/**
 * @brief audio engine aux stream metrics
 */
struct ByteAudioAuxStreamReport {
    //
    
    //
    char stream_name[MAX_REPORT_STRING_SIZE] = {0};
    uint32_t stream_id = 0;
    char stream_addr[MAX_REPORT_STRING_SIZE] = {0};
    int stream_status = -1;
    int stream_type = -1;

    //
    
    //
    bool stream_muted = false;
    int stream_gain = 0;
    bool mix_to_input = false;
    int mix_to_input_gain = 0;
    bool mix_to_output = false;
    int mix_to_output_gain = 0;

    double publish_level = 0.0;
    double publish_total_energy = 0.0;
    double publish_total_duration = 0.0;
    double playout_level = 0.0;
    double playout_total_energy = 0.0;
    double playout_total_duration = 0.0;

    //
    
    //
    float integrated_loudness = 1.0f;

    //
    
    //
    int publish_to_playout_delay_ms = 0;

    //
    
    //
    int file_position = 0;
    int file_duration = 0;
    int file_loop_count = 0;
    int file_audio_track = 0;

    //
    
    //
    char aux_sink_addr[MAX_REPORT_STRING_SIZE] = {0};
    double aux_sink_rtf = 0.0;
    double aux_sink_frame_rate = 0.0;

    //
    
    //
    uint32_t publish_drop_count = 0;
    uint32_t playout_drop_count = 0;
};
}  
