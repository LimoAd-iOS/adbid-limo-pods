//
//  Header.h
//  AdbidSDK
//
//  Created by chaizhiyong on 2026/1/21.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidBidLossInfo.h>

NS_ASSUME_NONNULL_BEGIN

/// 开屏广告适配层代理（回调给AdbidSplashAd）
@protocol AdbidSplashAdapterDelegate <NSObject>
@optional
/// 素材加载成功 extra 扩展数据
- (void)adapterDidLoadSplashAd:(id)adapter extra:(NSDictionary*)extra;
/// 加载失败
- (void)adapter:(id)adapter didFailToLoadSplashAdWithError:(NSError *)error;
/// 展示成功
- (void)adapterDidShowSplashAd:(id)adapter;
/// 展示失败
- (void)adapter:(id)adapter didFailToShowSplashAdWithError:(NSError *)error;
/// 广告点击
- (void)adapterDidClickSplashAd:(id)adapter;
/// 广告关闭
- (void)adapterDidCloseSplashAd:(id)adapter;
/// 广告完成转化(关闭落地页)
- (void)adapterSplashAdDidFinishConversion:(id)adapter interactionType:(int)interactionType;

@end

/// 开屏广告适配层抽象协议
@protocol AdbidSplashAdapterProtocol <NSObject>

@property (nonatomic, copy, readonly) NSString *slotId;

/// 初始化方法
- (instancetype)initWithSlotId:(NSString *)slotId;

/// 展示广告（主线程调用）。
/// 已废弃：聚合只调用 adapter_showAdInWindow:（见 AdbidCommonSplashAdapter）。
/// 仅老适配器兼容用，新适配器不要再实现这三个方法。
@optional
- (void)showAd:(UIViewController *)viewController;

- (void)showAdToWindow:(UIWindow *)window;

- (void)showAdToWindow:(UIWindow *)window bottomView:(nullable UIView *)bottomView;

@end

NS_ASSUME_NONNULL_END
