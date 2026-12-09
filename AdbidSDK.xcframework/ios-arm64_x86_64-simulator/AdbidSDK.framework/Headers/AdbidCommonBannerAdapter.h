//
//  AdbidCommonBannerAdapter.h
//  AdbidSDK
//

#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidCommonAdapter.h>
#import <AdbidSDK/AdbidCommonBannerAdapterBridge.h>

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonBannerAdapter <AdbidCommonAdapter>

/// 注册回调桥。聚合在 adapter_loadAdWithPlacementId:config: 之前调用一次。
/// bridge 由聚合层持有，适配器用 weak 引用，不要强持有；加载、曝光、点击、关闭
/// 都必须通过它回传，不要直接回调宿主 delegate。
- (void)adapter_setBannerBridge:(id<AdbidCommonBannerAdapterBridge>)bridge;

/// 返回渠道横幅视图，由聚合统一挂到宿主容器，适配器不负责布局。
/// 广告未准备好时返回 nil。
- (nullable UIView *)adapter_bannerView;

@end

NS_ASSUME_NONNULL_END
