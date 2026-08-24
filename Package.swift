// swift-tools-version: 6.0
// The swift-tools-version declares the minimum version of Swift required to build this package.

import PackageDescription

let package = Package(
    name: "TTSDK",
    platforms: [ .iOS(.v12)],
    products: [
        // Products define the executables and libraries a package produces, making them visible to other packages.
        .library(
            name: "TTSDK_LivePull",
            targets: [
                "TTSDKCore", "TTSDKLiveBase", "TTSDKPlayerCore", "TTSDKLivePull",
                "TTSDKTools", "TTSDKSSL", "TTSDKCrypto", "TTSDKTTFFmpeg", "TTFFmpeg",
                "TTSDKVolcLog", "TTSDKBMF", "TTSDKVolcBaseLog", "TTPlayerMetalLib",
                "TTBMFResources", "TTLiveBaseResources"
                     ]
        ),
        .library(
            name: "TTSDK_LivePull-RTS",
            targets: [
                "TTSDKCore", "TTSDKLiveBase", "TTSDKPlayerCore", "TTSDKLivePull",
                "TTSDKTools", "TTSDKSSL", "TTSDKCrypto", "TTSDKTTFFmpeg", "TTFFmpeg",
                "TTSDKVolcLog", "TTSDKBMF", "TTSDKVolcBaseLog", "TTPlayerMetalLib",
                "TTBMFResources", "TTLiveBaseResources", "TTSDKLivePullRTS", "TTSDKByteRtsEngineKit"
                     ]
        ),
        .library(
            name: "TTSDK_LivePush",
            targets: [
                "TTSDKCore", "TTSDKLiveBase", "TTSDKVolcLog", "TTSDKVolcBaseLog", "TTSDKLivePush",
                "TTSDKByteAudio", "TTSDKRTCFFmpeg", "TTSDKRealXBase"
                     ]
        ),
        .library(
            name: "TTSDK_ScreenCapture",
            targets: [
                "TTSDKScreenCapture", "TTSDKReplayKitExtension"
                     ]
        ),
        .library(
            name: "TTSDK_Player",
            targets: [
                "TTSDKCore", "TTSDKPlayerCore", "TTSDKTools", "TTSDKSSL", "TTSDKCrypto", "TTSDKTTFFmpeg", "TTFFmpeg",
                "TTSDKVolcLog", "TTSDKVolcBaseLog", "TTPlayerMetalLib",
                "TTSDKPlayer", "TTSDKVCN", "TTSDKLibVCN"
                     ]
        ),
        .library(
            name: "TTSDK_Player_SR",
            targets: [
                "TTSDKCore", "TTSDKPlayerCore", "TTSDKTools", "TTSDKSSL", "TTSDKCrypto", "TTSDKTTFFmpeg", "TTFFmpeg",
                "TTSDKVolcLog", "TTSDKVolcBaseLog", "TTPlayerMetalLib",
                "TTBMFResources", "TTSDKPlayer", "TTSDKVCN", "TTSDKLibVCN", "TTSDKBMF"
                     ]
        ),
        .library(
            name: "TTSDK_Player_H266",
            targets: [
                "TTSDKCore", "TTSDKPlayerCoreH266", "TTSDKTools", "TTSDKSSL", "TTSDKCrypto", "TTSDKTTFFmpeg", "TTFFmpeg",
                "TTSDKVolcLog", "TTSDKVolcBaseLog", "TTPlayerMetalLib",
                "TTBMFResources", "TTSDKPlayerH266", "TTSDKVCN", "TTSDKLibVCN", "TTSDKBMF"
                     ]
        ),
        .library(
            name: "TTSDK_Uploader",
            targets: [
                "TTSDKCore", "TTSDKTools", "TTSDKSSL", "TTSDKCrypto", "TTSDKVCN", "TTSDKLibVCN", "TTSDKUploader", "TTSDKNetworkManager"
                     ]
        )
    ],
    
    targets: [
        // Targets are the basic building blocks of a package, defining a module or a test suite.
        // Targets can depend on other targets in this package and products from dependencies.
        .binaryTarget(
            name: "TTSDKCore",
            path: "./TTSDKFramework/TTSDKCore/TTSDKCore.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKBMF",
            path: "./TTSDKFramework/TTSDKBMF/TTSDKBMF.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKByteAudio",
            path: "./TTSDKFramework/TTSDKByteAudio/byteaudio.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKLiveBase",
            path: "./TTSDKFramework/TTSDKLiveBaseFramework/TTSDKLiveBaseFramework.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKLivePull",
            path: "./TTSDKFramework/TTSDKLivePull/TTSDKLivePull.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKLivePush",
            path: "./TTSDKFramework/TTSDKLivePush/TTSDKLivePush.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKLivePushRTMPS",
            path: "./TTSDKFramework/TTSDKLivePushRTMPS/TTSDKLivePushRTMPS.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKPlayer",
            path: "./TTSDKFramework/TTSDKPlayer/TTSDKPlayer.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKPlayerH266",
            path: "./TTSDKFramework/TTSDKPlayerH266/TTSDKPlayerH266.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKPlayerCore",
            path: "./TTSDKFramework/TTSDKPlayerCore/TTSDKPlayerCore.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKPlayerCoreH266",
            path: "./TTSDKFramework/TTSDKPlayerCoreH266/TTSDKPlayerCoreH266.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKPlayerQuic",
            path: "./TTSDKFramework/TTSDKPlayerQuic/TTSDKPlayerQuic.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKLivePullRTS",
            path: "./TTSDKFramework/TTSDKLivePullRTS/TTSDKLivePullRTS.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKByteRtsEngineKit",
            path: "./TTSDKFramework/TTSDKLivePullRTS/ByteRtsEngineKit.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKRealXBase",
            path: "./TTSDKFramework/TTSDKByteAudio/RealXBase.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKRTCFFmpeg",
            path: "./TTSDKFramework/TTSDKByteAudio/RTCFFmpeg.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKScreenCapture",
            path: "./TTSDKFramework/TTSDKScreenCapture/TTSDKScreenCapture.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKReplayKitExtension",
            path: "./TTSDKFramework/TTSDKScreenCapture/VeLiveReplayKitExtension.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKSSL",
            path: "./TTSDKFramework/TTSDKSSL/ttboringssl.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKCrypto",
            path: "./TTSDKFramework/TTSDKSSL/ttcrypto.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKTools",
            path: "./TTSDKFramework/TTSDKTools/TTSDKTools.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKTTFFmpeg",
            path: "./TTSDKFramework/TTSDKTTFFmpeg/TTSDKTTFFmpeg.xcframework"
        ),
        .binaryTarget(
            name: "TTFFmpeg",
            path: "./TTSDKFramework/TTSDKTTFFmpeg/TTFFmpeg.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKVCN",
            path: "./TTSDKFramework/TTSDKVCN/TTSDKVCN.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKLibVCN",
            path: "./TTSDKFramework/TTSDKVCN/libvcn.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKVolcLog",
            path: "./TTSDKFramework/TTSDKVolcLog/TTSDKVolcLog.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKVolcBaseLog",
            path: "./TTSDKFramework/TTSDKVolcLog/VolcBaseLog.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKUploader",
            path: "./TTSDKFramework/TTSDKUploader/TTSDKUploader.xcframework"
        ),
        .binaryTarget(
            name: "TTSDKNetworkManager",
            path: "./TTSDKFramework/TTSDKTTNet/TTNetworkManager.xcframework"
        ),
        .target(
            name: "TTPlayerMetalLib",
            path: "./TTSDKFramework/TTSDKPlayerCore",
            resources: [
                .process("Resources/ttplayer.metallib"),
                .process("Resources/ttplayer_sim.metallib"),
                .process("Resources/processor.metallib")
            ],
            publicHeadersPath: ""
        ),
        .target(
            name: "TTBMFResources",
            path: "./TTSDKFramework/TTSDKBMF",
            resources: [
                .process("Resources/hydra.metallib")
            ],
            publicHeadersPath: ""
        ),
        .target(
            name: "TTLiveBaseResources",
            path: "./TTSDKFramework/TTSDKLiveBaseFramework",
            resources: [
                .copy("Resources/VeLive.bundle/PrivacyInfo.xcprivacy")
            ],
            publicHeadersPath: ""
        ),
        .testTarget(
            name: "TTSDKTests",
            dependencies: []
        ),
    ]
)
