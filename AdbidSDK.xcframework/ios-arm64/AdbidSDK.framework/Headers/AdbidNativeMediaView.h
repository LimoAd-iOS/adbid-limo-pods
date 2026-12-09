//
//  adbidNativeMediaView.h
//  LeadmoadAdSDK
//
//  Created by youzhadoubao on 2025/9/25.
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@class AdbidNativeMediaView;
@protocol AdbidNativeMediaViewDelegate <NSObject>

@optional
/**
 准备播放
 */
- (void)nativeMediaViewReadyToPlay:(AdbidNativeMediaView *)mediaView;

/**
 播放完成回调

 @param mediaView 播放器实例
 */
- (void)nativeMediaViewDidPlayFinished:(AdbidNativeMediaView *)mediaView;
/**
 播放失败回调
 */
- (void)nativeMediaView:(AdbidNativeMediaView *)mediaView didPlayFailWithError:(NSError *_Nullable)error;

@end

@interface AdbidNativeMediaView : UIView

/**
 MoskenNativeMediaView 回调对象
 */
@property (nonatomic, weak) id<AdbidNativeMediaViewDelegate> delegate;

/**
 在容器视图树里找媒体壳。

 适配器注册视图时用它取媒体容器：页面把 AdbidNativeMediaView 放进广告容器后，
 适配器只需把渠道播放器嵌进这个壳，不再通过 registerContainer 的额外参数接收。
 容器自身就是媒体壳时返回自己；深度优先返回第一个命中项，找不到返回 nil。
 */
+ (nullable AdbidNativeMediaView *)adbid_mediaViewInContainer:(nullable UIView *)containerView;

/**
 播放视频
 */
- (void)play __attribute__((deprecated("Do nothing now, it will work in a future version")));

/**
 暂停视频，调用 pause 后，需要被暂停的视频广告对象，不会再自动播放，需要调用 play 才能恢复播放。
 */
- (void)pause __attribute__((deprecated("Do nothing now, it will work in a future version")));

/**
 停止播放，并展示第一帧
 */
- (void)stop __attribute__((deprecated("Do nothing now, it will work in a future version")));

@end

NS_ASSUME_NONNULL_END
