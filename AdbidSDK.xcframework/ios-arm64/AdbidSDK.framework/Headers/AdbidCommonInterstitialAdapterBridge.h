//
//  AdbidCommonInterstitialAdapterBridge.h
//  AdbidSDK
//

#import <Foundation/Foundation.h>

@protocol AdbidCommonInterstitialAdapter;
@class AdbidMaterialModel;

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonInterstitialAdapterBridge <NSObject>

/// 广告数据成功返回。price 单位分，materialModel 为渠道素材（可能为空）。
- (void)interstitial_didLoadAdWithAdapter:(id<AdbidCommonInterstitialAdapter>)adapter
                                    price:(NSInteger)price
                                 material:(nullable AdbidMaterialModel *)materialModel;

- (void)interstitial_failedToLoadAdWithAdapter:(id<AdbidCommonInterstitialAdapter>)adapter error:(NSError *)error;

- (void)interstitial_didAdExposuredWithAdapter:(id<AdbidCommonInterstitialAdapter>)adapter;

- (void)interstitial_failedToShowAdWithAdapter:(id<AdbidCommonInterstitialAdapter>)adapter error:(NSError *)error;

- (void)interstitial_didAdClickedWithAdapter:(id<AdbidCommonInterstitialAdapter>)adapter;

- (void)interstitial_didAdClosedWithAdapter:(id<AdbidCommonInterstitialAdapter>)adapter;

@optional
/// 兼容旧适配器：不带素材的加载成功回调。
- (void)interstitial_didLoadAdWithAdapter:(id<AdbidCommonInterstitialAdapter>)adapter price:(NSInteger)price
    __attribute__((deprecated("请使用 interstitial_didLoadAdWithAdapter:price:material:")));

@end

NS_ASSUME_NONNULL_END
