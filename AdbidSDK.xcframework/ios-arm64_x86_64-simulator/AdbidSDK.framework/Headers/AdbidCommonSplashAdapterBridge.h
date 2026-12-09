//
//  AdbidCommonSplashAdapterBridge.h
//  AdbidSDK
//
//  开屏适配器把渠道状态回传给聚合层。
//

#import <Foundation/Foundation.h>
#import <AdbidSDK/AdbidPublicDefine.h>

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

/// 广告完成转化（用户关闭落地页）。interactionType 为公共落地页类型。
/// 与关闭不同：关闭是开屏结束，转化是落地页交互结束，两者时序不固定，
/// 转化可能在关闭之后才回调。
- (void)splash_didFinishConversionWithAdapter:(id<AdbidCommonSplashAdapter>)adapter
                              interactionType:(AdbidAdRedirectionType)interactionType;

@optional
/// 兼容旧适配器：不带素材的加载成功回调。
- (void)splash_didLoadAdWithAdapter:(id<AdbidCommonSplashAdapter>)adapter price:(NSInteger)price
    __attribute__((deprecated("请使用 splash_didLoadAdWithAdapter:price:material:")));

@end

NS_ASSUME_NONNULL_END
