//
//  AdbidCommonRewardVideoAdapter.h
//  AdbidSDK
//

#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidCommonAdapter.h>
#import <AdbidSDK/AdbidCommonRewardVideoAdapterBridge.h>

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonRewardVideoAdapter <AdbidCommonAdapter>

/// 注册回调桥。聚合在 adapter_loadAdWithPlacementId:config: 之前调用一次。
/// bridge 由聚合层持有，适配器用 weak 引用，不要强持有；加载、开始播放、播放完成、
/// 曝光、点击、关闭、发奖校验都必须通过它回传，不要直接回调宿主 delegate。
- (void)adapter_setRewardVideoBridge:(id<AdbidCommonRewardVideoAdapterBridge>)bridge;

/// 展示激励视频。聚合保证主线程调用，rootViewController 非空，用于模态弹出与落地页跳转。
- (void)adapter_showAdFromRootViewController:(UIViewController *)rootViewController;

@end

NS_ASSUME_NONNULL_END
