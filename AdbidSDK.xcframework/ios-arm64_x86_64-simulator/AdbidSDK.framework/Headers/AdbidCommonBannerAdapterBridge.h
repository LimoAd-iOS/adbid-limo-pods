//
//  AdbidCommonBannerAdapterBridge.h
//  AdbidSDK
//

#import <Foundation/Foundation.h>

@protocol AdbidCommonBannerAdapter;
@class AdbidMaterialModel;

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonBannerAdapterBridge <NSObject>

/// 广告数据成功返回。price 单位分，materialModel 为渠道素材，defaultMuted 为渠道默认静音（都可能为空）。
- (void)banner_didLoadAdWithAdapter:(id<AdbidCommonBannerAdapter>)adapter
                              price:(NSInteger)price
                           material:(nullable AdbidMaterialModel *)materialModel
                       defaultMuted:(nullable NSNumber *)defaultMuted;

- (void)banner_failedToLoadAdWithAdapter:(id<AdbidCommonBannerAdapter>)adapter error:(NSError *)error;

- (void)banner_didAdExposuredWithAdapter:(id<AdbidCommonBannerAdapter>)adapter;

- (void)banner_failedToShowAdWithAdapter:(id<AdbidCommonBannerAdapter>)adapter error:(NSError *)error;

- (void)banner_didAdClickedWithAdapter:(id<AdbidCommonBannerAdapter>)adapter;

- (void)banner_didAdClosedWithAdapter:(id<AdbidCommonBannerAdapter>)adapter;

@optional
/// 兼容旧适配器：不带素材的加载成功回调。
- (void)banner_didLoadAdWithAdapter:(id<AdbidCommonBannerAdapter>)adapter price:(NSInteger)price
    __attribute__((deprecated("请使用 banner_didLoadAdWithAdapter:price:material:defaultMuted:")));

@end

NS_ASSUME_NONNULL_END
