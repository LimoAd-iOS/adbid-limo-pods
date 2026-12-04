//
//  AdbidCommonSplashAdapterBridge.h
//  AdbidSDK
//
//  开屏适配器把渠道状态回传给聚合层。
//

#import <Foundation/Foundation.h>

@protocol AdbidCommonSplashAdapter;
@class AdbidMaterialModel;

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonSplashAdapterBridge <NSObject>

/// 广告数据成功返回。price 单位分，materialModel 为渠道素材（可能为空）。
- (void)splash_didLoadAdWithAdapter:(id<AdbidCommonSplashAdapter>)adapter
                              price:(NSInteger)price
                           material:(nullable AdbidMaterialModel *)materialModel;

- (void)splash_failedToLoadAdWithAdapter:(id<AdbidCommonSplashAdapter>)adapter error:(NSError *)error;

- (void)splash_didAdExposuredWithAdapter:(id<AdbidCommonSplashAdapter>)adapter;

- (void)splash_failedToShowAdWithAdapter:(id<AdbidCommonSplashAdapter>)adapter error:(NSError *)error;

- (void)splash_didAdClickedWithAdapter:(id<AdbidCommonSplashAdapter>)adapter;

- (void)splash_didAdClosedWithAdapter:(id<AdbidCommonSplashAdapter>)adapter;

@optional
/// 兼容旧适配器：不带素材的加载成功回调。
- (void)splash_didLoadAdWithAdapter:(id<AdbidCommonSplashAdapter>)adapter price:(NSInteger)price
    __attribute__((deprecated("请使用 splash_didLoadAdWithAdapter:price:material:")));

@end

NS_ASSUME_NONNULL_END
