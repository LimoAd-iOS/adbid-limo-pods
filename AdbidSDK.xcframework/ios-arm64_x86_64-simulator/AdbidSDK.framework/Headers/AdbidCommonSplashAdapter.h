//
//  AdbidCommonSplashAdapter.h
//  AdbidSDK
//

#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidCommonAdapter.h>
#import <AdbidSDK/AdbidCommonSplashAdapterBridge.h>

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonSplashAdapter <AdbidCommonAdapter>

/// 注册回调桥。聚合在 adapter_loadAdWithPlacementId:config: 之前调用一次。
/// bridge 由聚合层持有，适配器用 weak 引用，不要强持有；随后加载成功、展示、曝光、
/// 点击、关闭、展示失败都必须通过它回传，不要直接回调宿主 delegate。
- (void)adapter_setSplashBridge:(id<AdbidCommonSplashAdapterBridge>)bridge;

/// 展示开屏。聚合保证主线程调用，window 非空。
/// 品牌条通过 config 的 kAdbidSplashBottomViewKey 下发，由适配器自行拼接。
- (void)adapter_showAdInWindow:(UIWindow *)window;

@end

NS_ASSUME_NONNULL_END
