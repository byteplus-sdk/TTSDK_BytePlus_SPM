This repository provides the official Swift Package Manager (SPM) distribution for TTSDK. For detailed features of TTSDK, please refer to the official product pages: [MediaLive](https://www.byteplus.com/en/product/medialive) | [VOD](https://www.byteplus.com/en/product/vod)  

### **Integration method**

1. In your Xcode project, click the **+** button under the **Package Dependencies** tab.  
![img](./images/add_spm.png)
1. In the dialog box that appears, enter `git@github.com:byteplus-sdk/TTSDK_BytePlus_SPM.git` in the upper-right corner, enter the version of the SDK you want to integrate, and click **Add Package** to add the TTSDK dependency.  
![img](./images/add_ttsdk_spm.png)	> 	We recommend that you select **Exact Version** as the **Dependency Rule**.  


1. Select the components you need and click **Add Package** to add them to your targets.  
![img](./images/add_target.png)	
- `TTSDK_LivePull`: Pull live streams using FLV, HLS, or RTMP protocol.  
- `TTSDK_LivePull-RTS`: Pull live streams using FLV, HLS, RTMP, or RTM protocol.  
- `TTSDK_LivePush`: Push live streams using RTMP protocol.  
- `TTSDK_ScreenCapture`: Screen recording and streaming.  
- `TTSDK_Player`: VOD player.  
- `TTSDK_Player_SR`: VOD player with Super Resolution feature.  
- `TTSDK_Player_H266`: VOD player with H.266 (VVC) decoding support.  

### ``Documentation``

For detailed integration guides and API references, please see the official documentation:  

- [BytePlus MediaLive SDK](https://docs.byteplus.com/en/docs/byteplus-media-live/docs-introduction)  
- [BytePlus VOD Player SDK](https://docs.byteplus.com/en/docs/byteplus-vod/docs-what-is-byteplus-vod)  

## Security and privacy
This project takes security seriously. 
For vulnerability reporting and supported versions, see [SECURITY.md](SECURITY.md)