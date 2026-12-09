//
//  AdbidCommonNativeAdapter.h
//  AdbidSDK
//

#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidCommonAdapter.h>
#import <AdbidSDK/AdbidCommonNativeAdapterBridge.h>

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonNativeAdapter <AdbidCommonAdapter>

/// 注册回调桥。聚合在 adapter_loadAdWithPlacementId:config: 之前调用一次。
/// bridge 由聚合层持有，适配器用 weak 引用，不要强持有；加载、曝光、点击、关闭、
/// 渲染失败都必须通过它回传，不要直接回调宿主 delegate。
- (void)adapter_setNativeBridge:(id<AdbidCommonNativeAdapterBridge>)bridge;

@end

NS_ASSUME_NONNULL_END
