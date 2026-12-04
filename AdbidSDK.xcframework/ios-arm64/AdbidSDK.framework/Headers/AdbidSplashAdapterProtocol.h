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
@property (nonatomic, copy, readonly) NSString* currentRequestId;

/// 初始化方法
- (instancetype)initWithSlotId:(NSString *)slotId;

/// 加载广告
- (void)loadAd;

/// 展示广告（主线程调用）
- (void)showAd:(UIViewController *)viewController;

- (void)showAdToWindow:(UIWindow *)window;

- (void)showAdToWindow:(UIWindow *)window bottomView:(nullable UIView *)bottomView;

/// 竞胜上报
- (void)winNotice:(NSInteger)price;

/// 竞败上报
- (void)lossNotice:(AdbidBidLossInfo *)info;

//是否可以显示
- (BOOL)isReady;

@optional
/// 通过 bidding token 加载。旧版 adapter 可不实现，聚合层会回落到 loadAd。
- (void)loadAdWithToken:(NSString *)token;

@end

NS_ASSUME_NONNULL_END
